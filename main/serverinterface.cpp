#include "serverinterface.h"
#include "ui_serverinterface.h"
#include "a661_editor/widgets/bwidgetarinc.h"
#include "a661_editor/bpropertycontroller.h"

union ConversionDouble
{
    uint8_t bytes[sizeof(float)];
    float val;
};

using m_ConversionDouble = ConversionDouble;

ServerInterface *ServerInterface::theInstance_= nullptr;
ServerInterface* ServerInterface::getInstance()
{   
    return theInstance_;
}

ServerInterface::ServerInterface(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ServerInterface)
{
    ui->setupUi(this);
    this->setWindowTitle("Cockpit Display System");
    theInstance_ = this;

    serverport_ = 8080;
    clientport_ = 8081;

    mA661Manager = A661::Managers::A661Manager::getInstance();
    m_treeModel =  BTreeServerModel::getInstance();

    QRect screenSize = QGuiApplication::primaryScreen()->availableGeometry();

    m_view = createView();
    setCentralWidget(m_view);

    if(!m_scene)
        return;

    m_drawManager = new BDrawManager(dynamic_cast< DrawScene*>(m_scene));

    QPoint center = screenSize.center();
    move(static_cast<int>(center.x()-width()*0.5), static_cast<int>(center.y()-height()*0.5));
    //this->setWindowState(this->windowState() ^ Qt::WindowMaximized);

    auto fileName = QFileDialog::getOpenFileName(this,  tr("Choose Defination File"), QDir::currentPath() , tr("Xml File (*.xml)"));
    if (!fileName.isEmpty()) {
        loadXmlFile(fileName);
        initUDP(serverport_);
    }
    else
        this->close();

    auto graphicsItemList = m_scene->items();
    for(auto &pGraphicsItem: graphicsItemList)
    {
        auto item = qgraphicsitem_cast<GraphicsItem*>(pGraphicsItem);
        if(item)
        {
            auto widget_ = static_cast<BWidgetArinc*>(item->getGraphicWidget());
            if(widget_)
            {
                connect(widget_, &BWidgetArinc::emitWgPressed,this, &ServerInterface::eventChanged);
                connect(widget_, &BWidgetArinc::emitWgValueChanged, this, &ServerInterface::valueChanged);
                connect(widget_, &BWidgetArinc::emitWgIndexChanged, this, &ServerInterface::indexChanged);
            }
        }
    }
}

ServerInterface::~ServerInterface()
{
    delete ui;
}


void ServerInterface::closeEvent (QCloseEvent *event)
{
    deInitUDP();

    emit on_close_server();

    event->accept();
}

DrawView *ServerInterface::createView()
{
    m_scene = new DrawScene(this);

    auto rc = QRectF(0 , 0 , m_Width, m_Height);
    m_scene->setSceneRect(rc);
    m_scene->setBackgroundBrush(Qt::black);

    auto view = new DrawView(m_scene, true);
    m_scene->setView(view);
    view->setBackgroundBrush(Qt::black);
    view->installEventFilter(this);

    return view;
}

bool ServerInterface::loadXmlFile(const QString &fileName)
{
    if(!m_scene)
        return false;

    if(!mA661Manager)
        mA661Manager = A661::Managers::A661Manager::getInstance();
    if(!m_treeModel)
        m_treeModel =  BTreeServerModel::getInstance();

    mA661Manager->setDefinition(nullptr);

    BDrawManager *drawManager = new BDrawManager(m_scene);
    if(!drawManager)return false;

    const bool succeeded = mA661Manager->readDfFile(fileName);
    if(succeeded)
    {
        m_treeModel->reset();

        auto defination = mA661Manager->getDefinition();
        if(!defination)return false;

        m_treeModel->setDefinition(defination);

        QStringList headers;
        headers << defination->getName();
        m_treeModel->setHorizontalHeaderLabels(headers);

        if(m_treeModel && !m_treeModel->hasChildren())
        {
            m_treeModel->insertRootItem(defination->getLayerByIndex(0)->getName());
        }

        auto lSize =  defination->getLayerSize();
        for (int i = 0; i< lSize; ++i)
        {
            auto layer = defination->getLayerByIndex(i);
            if(layer)
            {
               m_Width  =  layer->getPropertyValueByName("Width").toInt();
               m_Height =  layer->getPropertyValueByName("Height").toInt();
               m_view->setFixedSize(m_Width, m_Height);
            }                    
            drawLayerItems(drawManager, layer);
        }

        m_scene->updateRelations();
    }
    return succeeded;
}

void ServerInterface::drawLayerItems(BDrawManager *drawManager, Layer* layer)
{
    auto wSize =  layer->getWidgetSize();

    for (int i = 0; i< wSize; i++)
    {
        auto widget = layer->getWidgetByIndex(i);
        drawWidgetItems(drawManager, widget);
    }
}

void ServerInterface::drawWidgetItems(BDrawManager *drawManager, WidgetDefinition* widget)
{
    if(!widget)return;

    drawManager->drawGraphicItem(widget, true);

    auto cwSize =  widget->getChildrenSize();
    for (int i = 0; i< cwSize; i++)
    {
        auto cWidget = widget->getChildByIndex(i);
        cWidget->setParent(widget);
        drawWidgetItems(drawManager, cWidget);
    }
}


BTreeServerModel *ServerInterface::treeModel() const
{
    return m_treeModel;
}

QString ServerInterface::getIpAddress()
{
    return QString();
}

void ServerInterface::initUDP(int port)
{
    connect(&m_Socket, &QUdpSocket::readyRead,this,&ServerInterface::readData , Qt::UniqueConnection);

    if(m_Socket.state() != QUdpSocket::BoundState)
    {
        m_Socket.bind(QHostAddress::LocalHost,static_cast<quint16>(port));

        if(m_Socket.state() == QUdpSocket::BoundState)
            qDebug() << "Server Udp connected on port: " << port;
    }
}

void ServerInterface::deInitUDP()
{
    if(m_Socket.state() == QUdpSocket::BoundState)
    {
        m_Socket.close();
        qDebug() << "Server Udp disconnected ";
    }
}

void ServerInterface::setEnableOutSource(bool enable)
{
    enableOutSource = enable;
}

DrawScene *ServerInterface::getScene() const
{
    return m_scene;
}

void ServerInterface::updateOutsource(QByteArray datagram)
{
    QString s_data = QString::fromLatin1(datagram.data());

    QString tLine = s_data.trimmed();
    QStringList list = tLine.split(",");

    for (int i = 0; i < list.size(); ++i)
    {
        QString value = list.value(i);
        if(!value.isEmpty())
        {
            switch(i) {
            case 0:
                altitude = value.toFloat();
                break;
            case 1 :
                airspeed = value.toFloat();
                break;
            case 2 :
                machNo = value.toFloat();
                break;
            case 3 :
                climbRate = value.toFloat();
                break;
            case 4 :
                roll = value.toFloat();
                break;
            case 5 :
                pitch = value.toFloat();
                break;
            case 6 :
                yav = value.toFloat();
                break;
            case 7 :
                heading = value.toFloat();
                break;
            case 8 :
                heading_bug = value.toFloat();
                break;
            case 9 :
                alpha = value.toFloat();
                break;
            case 10 :
                slipSkid = -1*value.toFloat();
                break;
            case 11 :
                pressure = value.toFloat();
                break;
            case 12 :
                adf = value.toFloat();
                break;
            case 13 :
                turnRate = value.toFloat();
                break;
            case 14 :
                dme = value.toFloat();
                break;
            case 15 :
                course = value.toFloat();
                break;
            case 16 :
                devH = value.toFloat() / 360.0f;
                break;
            case 17 :
                devV = value.toFloat() / 360.0f;
                break;
            case 18 :
                latitude = value.toFloat();
                break;
            case 19 :
                longitude = value.toFloat();
                break;

            default :
                break;
            }
        }
    }

    updateInstruments();
}

void ServerInterface::updateInstruments()
{
    auto graphicsItemList = m_scene->items();

    for(auto &pGraphicsItem: graphicsItemList)
    {
        auto item = qgraphicsitem_cast<GraphicsItem*>(pGraphicsItem);
        if(item)
        {
            auto widget_ = dynamic_cast<BWidgetArinc*>(item->getGraphicWidget());
            if(widget_)
            {
                auto type = static_cast<A661Constant16Bit>(widget_->getType());

                switch (type)
                {
                case  A661Constant16Bit::A661_USER_WIDGET_PFD:
                {

                    auto widgetPfd = dynamic_cast<BWidgetPfd*>(widget_->currentWidget_);
                    if(widgetPfd)
                    {
                        widgetPfd->setRoll(roll);
                        widgetPfd->setPitch(pitch);
                        widgetPfd->setSlipSkid(slipSkid);
                        widgetPfd->setTurnRate(turnRate);
                        widgetPfd->setDevH(devH);
                        widgetPfd->setDevV(devV);
                        widgetPfd->setHeading(heading);
                        widgetPfd->setAirspeed(airspeed);
                        widgetPfd->setMachNo(machNo);
                        widgetPfd->setAltitude(altitude);
                        widgetPfd->setPressure(pressure);
                        widgetPfd->setClimbRate(climbRate / 1000.0f);
                        widgetPfd->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_USER_WIDGET_NAV:
                {
                    auto widgetNav = dynamic_cast<BWidgetNav*>(widget_->currentWidget_);
                    if(widgetNav)
                    {
                        widgetNav->setHeading(heading);
                        widgetNav->setHeadingBug(heading_bug);
                        widgetNav->setCourse(course);
                        widgetNav->setBearing(adf);
                        widgetNav->setDeviation(devH);
                        widgetNav->setDistance(dme);
                        widgetNav->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_USER_WIDGET_ADI:
                {
                    auto widgetAdi = dynamic_cast<BWidgetAdi*>(widget_->currentWidget_);
                    if(widgetAdi)
                    {
                        widgetAdi->setRoll(roll);
                        widgetAdi->setPitch(pitch);
                        widgetAdi->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_USER_WIDGET_ALT:
                {
                    auto widgetAlt = dynamic_cast<BWidgetAlt*>(widget_->currentWidget_);
                    if(widgetAlt)
                    {
                        widgetAlt->setAltitude(altitude);
                        widgetAlt->setPressure(pressure);
                        widgetAlt->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_USER_WIDGET_ASI:
                {
                    auto widgetAsi = dynamic_cast<BWidgetAsi*>(widget_->currentWidget_);
                    if(widgetAsi)
                    {
                        widgetAsi->setAirspeed(airspeed);
                        widgetAsi->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_USER_WIDGET_HSI:
                {
                    auto widgetHsi = dynamic_cast<BWidgetHsi*>(widget_->currentWidget_);
                    if(widgetHsi)
                    {
                        widgetHsi->setHeading(heading);
                        widgetHsi->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_USER_WIDGET_TC:
                {
                    auto widgetTc = dynamic_cast<BWidgetTc*>(widget_->currentWidget_);
                    if(widgetTc)
                    {
                        widgetTc->setSlipSkid(slipSkid);
                        widgetTc->setTurnRate(turnRate);
                        widgetTc->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_USER_WIDGET_VSI:
                {
                    auto widgetVsi = dynamic_cast<BWidgetVsi*>(widget_->currentWidget_);
                    if(widgetVsi)
                    {
                        widgetVsi->setClimbRate(climbRate / 1000.0f);
                        widgetVsi->update();
                    }
                    break;
                }
                case  A661Constant16Bit::A661_MAPHORZ:
                {
                    widget_->setMapCoordinates(latitude, longitude);
                    widget_->setMapRotation(heading);
                    break;
                }
                default:
                    break;
                }
            }
        }
    }
}

void ServerInterface::updateWidgets(QByteArray datagram)
{
    int layerIdent;
    int contextId;
    int commandId;
    int widgetId;
    A661Constant16Bit parameterId;
    QByteArray data;
    QString valueData ;

    auto layer = mA661Manager->getDefinition()->getLayerByIndex(0);
    if(!layer)return;

    arincMessage->getParameters(datagram, layerIdent, contextId, commandId, widgetId, parameterId);    

    auto widget = layer->getWidgetByIdent(QString::number(widgetId));
    if(!widget)return;

    QString parameterHexId =QString("0x") +  QString::number( static_cast<int>(parameterId), 16 ).toUpper();
    auto attrId = mA661Manager->getAttrArincIdByHexId(parameterHexId);
    auto attrType = mA661Manager->getAttrTypeByArincId(attrId);
    auto parameterSize = static_cast<int>(mA661Manager->getAttrBaseSize(attrType).toInt() / 8);
    auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(widget->getType());
    auto propertyName = dataTypes->getWidgetAttributeByArincId(attrId)->getName();

    arincMessage->parseLayerBlock(datagram, parameterSize, data);

    if(parameterId == A661Constant16Bit::A661_STRING
            || parameterId == A661Constant16Bit::A661_EVT_STRING_CONFIRMED
            || parameterId == A661Constant16Bit::A661_EVT_SEL_ENTRY_CHANGE)
    {
        valueData = QString::fromUtf8(data);
    }
    else
    {
        QDataStream dataStream(data);
        auto length = data.size();
        switch (length)
        {
        case 1:
        {
            quint8 val;
            dataStream >> val;
            valueData = QString::number(val);
        }
            break;
        case 2:
        {
            quint16 val;
            dataStream >> val;
            valueData = QString::number(val);
        }
            break;
        case 4:
        {
            m_ConversionDouble converter;
            dataStream >> converter.bytes[0];
            dataStream >> converter.bytes[1];
            dataStream >> converter.bytes[2];
            dataStream >> converter.bytes[3];
            valueData = QString::number(static_cast<qreal>(converter.val));
        }
            break;
        default: break;
        }
    }

    updateItem(widget);
}

void ServerInterface::readData()
{       
    QHostAddress sender;
    quint16 senderPort;

    // listener for datagrams heard...
    while (m_Socket.hasPendingDatagrams())
    {
        QByteArray datagram;
        datagram.resize(static_cast<int>(m_Socket.pendingDatagramSize()));
        m_Socket.readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);

        if(datagram.data() != nullptr)
        {
            if(enableOutSource)
                updateOutsource(datagram);
            else
                updateWidgets(datagram);
        }
    }
}

void ServerInterface::sendData(QByteArray &arrayData)
{
    m_cSocket.writeDatagram(arrayData, QHostAddress::LocalHost, clientport_);    
    arrayData.clear();
}

void ServerInterface::eventChanged(bool pressed)
{
    auto widgetSender = QObject::sender();
    m_sendData.clear();

    auto wg = qobject_cast<BWidgetArinc*>(widgetSender);
    if(wg)
    {
        QString value;
        value = pressed ? "1":"0";

        auto gItem = wg->getParent();
        if(!gItem)return;

        auto widget = gItem->getWidget();
        if(!widget)return;

        int parameterSize = sizeof (quint8);        

        sendEvent(widget, value, parameterSize);
    }
}

void ServerInterface::valueChanged(const QString &value)
{
    auto widgetSender = QObject::sender();
    m_sendData.clear();

    auto wg = qobject_cast<BWidgetArinc*>(widgetSender);
    if(wg)
    {
        auto gItem = wg->getParent();
        if(!gItem)return;

        auto widget = gItem->getWidget();
        if(!widget)return;

        int parameterSize = sizeof (quint32);    

        sendEvent(widget, value, parameterSize);
    }
}

void ServerInterface::indexChanged(int index)
{
    auto widgetSender = QObject::sender();
    m_sendData.clear();

    auto wg = qobject_cast<BWidgetArinc*>(widgetSender);
    if(wg)
    {
        QString value;
        value = QString::number(index + 1);

        auto gItem = wg->getParent();
        if(!gItem)return;

        auto widget = gItem->getWidget();
        if(!widget)return;

        int parameterSize = sizeof (quint16);

        sendEvent(widget, value, parameterSize);
    }
}

void ServerInterface::sendEvent(WidgetDefinition* widget, const QString &value, int parameterSize)
{
    auto commandId_ = static_cast<int> (A661Constant16Bit::A661_NOTIFY_WIDGET_EVENT);
    auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(widget->getType());

    auto eventSize = dataTypes->getEventSize();
    for(int i=0; i< eventSize; i++)
    {
        auto eventArincId = dataTypes->getWidgetEventByIndex(i)->getArincID();
        auto eventHexId = mA661Manager->getEventHexId(eventArincId);

        bool ok;
        auto eventId = eventHexId.toInt(&ok,16);

        if(!ok)return;

        arincMessageParameter.layerId_ = mA661Manager->getDefinition()->getLayerByIndex(0)->getLayerId().toInt();
        arincMessageParameter.contextId_ = mA661Manager->getDefinition()->getLayerByIndex(0)->getContextId().toInt();
        arincMessageParameter.widgetId_ = widget->getIdent().toInt();
        arincMessageParameter.commandId_ = commandId_;
        arincMessageParameter.parameterId = eventId;
        arincMessageParameter.parameterSize = parameterSize;
        arincMessageParameter.value = value;
        arincMessageParameter.property = eventArincId;

        arincMessage->create_message(m_sendData, arincMessageParameter);

        if(m_sendData.size() >0)
        {
            sendData(m_sendData);                
        }
    }
}

void ServerInterface::updateItem(WidgetDefinition* widget)
{
    if(m_drawManager)
    {
        auto gItem = m_treeModel->getGraphicItem(widget->getName());
        if(!gItem)return;

        m_drawManager->setItemGeometryFromProperty(gItem, widget->getTypeId());
        m_drawManager->setItemWidgetProperties(gItem, widget->getTypeId());
        m_drawManager->setUserWidgetValues(gItem);
    }
}
