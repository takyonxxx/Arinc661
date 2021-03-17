#include "clientinterface.h"
#include "ui_clientinterface.h"

ClientInterface::ClientInterface(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ClientInterface)
{
    ui->setupUi(this);
    this->setWindowTitle("User Application");
    this->resize(800, 600);

    serverport_ = 8080;
    clientport_ = 8081;

    serverInterface = ServerInterface::getInstance();
    if(!serverInterface)
        this->close();

    mA661Manager = A661::Managers::A661Manager::getInstance();
    BTreeServerModel::getInstance()->setUpdateFinished(false);

    createWidgets();
    createTreeView();

    auto line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);

    ui->verticalLayout->addWidget(m_LabelMessages);
    ui->verticalLayout->addWidget(m_ListMessages);
    ui->verticalLayout->addWidget(line);
    ui->verticalLayout->addWidget(m_LabelMessageHeader);

    createPropertyController();

    ui->verticalLayout->addWidget(m_PushSend);
    ui->verticalLayout->addWidget(m_PushSimulator);
    ui->verticalLayout->addWidget(m_CheckOutSource);
    ui->verticalLayout->addWidget(line);
    ui->verticalLayout->addWidget(m_TextLog);
    ui->verticalLayout->addWidget(m_Clear);
    ui->verticalLayout->addWidget(line);
    ui->verticalLayout->addWidget(m_LabelPort);
    ui->verticalLayout->addWidget(m_PushConnect);

    QRect desktopRect = QApplication::desktop()->availableGeometry(this);
    QPoint center = desktopRect.center();

    move(static_cast<int>(center.x()-width()*0.5), static_cast<int>(center.y()-height()*0.5));
}

ClientInterface::~ClientInterface()
{    
    delete ui;
}

void ClientInterface::closeEvent (QCloseEvent *event)
{
    stopSim();

    deInitUDP();

    if(serverInterface)
        serverInterface->close();

    if(m_propertyController)
        delete m_propertyController;

    emit on_close_client();

    event->accept();
}

void ClientInterface::createWidgets()
{
    m_ListMessages = new QListView;
    m_TextLog = new QTextBrowser;
    m_LabelMessages = new QLabel("Available Messages");
    m_LabelMessageHeader = new QLabel("Message A661_ParameterStructure");
    m_LabelPort = new QLabel("Server disconnected / Client disconnected");
    m_PushConnect = new QPushButton("Connect");
    m_PushSend = new QPushButton("Send Parameter");
    m_PushSend->setEnabled(false);
    m_PushSimulator = new QPushButton("Start Simulation");
    m_PushSimulator->setEnabled(false);
    m_Clear = new QPushButton("Clear");
    m_CheckOutSource = new QCheckBox(this);
    m_CheckOutSource->setText("Enable External Source");
    m_CheckOutSource->setEnabled(false);

    auto line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);

    m_PushConnect->setStyleSheet("font:bold; font-size: 12px;");
    m_PushSend->setStyleSheet("font:bold; font-size: 12px;");
    m_PushSimulator->setStyleSheet("font:bold; font-size: 12px;");
    m_Clear->setStyleSheet("font:bold; font-size: 12px;");
    m_PushSend->setMinimumHeight(40);
    m_PushConnect->setMinimumHeight(40);
    m_PushSimulator->setMinimumHeight(40);
    m_Clear->setMinimumHeight(40);
    m_ListMessages->setMinimumHeight(200);
    m_TextLog->setMinimumHeight(90);
    m_TextLog->setMaximumHeight(90);

    m_LabelMessages->setStyleSheet("font:bold; font-size: 12px;qproperty-alignment: AlignCenter;");
    m_LabelMessageHeader->setStyleSheet("font:bold; font-size: 12px;qproperty-alignment: AlignLeft;");
    m_LabelPort->setStyleSheet("font:bold; font-size: 12px;qproperty-alignment: AlignCenter;color: red;");

    m_TextLog->setStyleSheet("font: 12px; color: white; background-color: #34495E;");
    m_ListMessages->setStyleSheet("font: 13px; color: white; background-color: #34495E;");

    connect(m_PushConnect, &QPushButton::clicked, this, &ClientInterface::pushConnectClick);
    connect(m_PushSend, &QPushButton::clicked,this, &ClientInterface::pushSendClick);
    connect(m_PushSimulator, &QPushButton::clicked,this, &ClientInterface::pushSimulatorClick);
    connect(m_CheckOutSource, &QPushButton::clicked, this, &ClientInterface::checkEnableOutsource);
    connect(m_Clear, &QPushButton::clicked, this, &ClientInterface::clearText);
}

void ClientInterface::createTreeView()
{
    m_treeModel  = serverInterface->treeModel();
    if(!m_treeModel)this->close();
    m_treeModel->setScene(serverInterface->getScene());
    m_treeView = new BTreeServerView();
    if(!m_treeView)this->close();
    m_treeView->setModel(m_treeModel);

    connect(m_treeView->selectionModel(), SIGNAL(selectionChanged(QItemSelection, QItemSelection)),
            this, SLOT(selectionTreeChanged(QItemSelection)));

    dockTreeView = new QDockWidget("Property Browser",this);
    dockTreeView->setFeatures(QDockWidget::DockWidgetMovable);

    addDockWidget(Qt::LeftDockWidgetArea, dockTreeView);

    dockTreeView->setWidget(m_treeView);
    expandTree(m_treeModel->index(0,0), true);
}

void ClientInterface::createPropertyController()
{
    m_propertyController = new BPropertyController();
    if(!m_propertyController)this->close();

    QtVariantPropertyManager *m_Manager = m_propertyController->getManager();
    if(m_Manager)
        connect(m_Manager, &QtVariantPropertyManager::valueChanged, this, &ClientInterface::propertyValueChanged);

    m_propertyController->setMinimumHeight(100);
    m_propertyController->setMaximumHeight(100);
    ui->verticalLayout->addWidget(m_propertyController);
}

void ClientInterface::initUDP(int port)
{
    if(m_Socket.state() != QUdpSocket::BoundState)
        m_Socket.bind(QHostAddress::LocalHost,static_cast<quint16>(port));

    connect(&m_Socket,SIGNAL(readyRead()),this,SLOT(readData()), Qt::UniqueConnection);
}

void ClientInterface::deInitUDP()
{
    if(m_Socket.state() == QUdpSocket::BoundState)
        m_Socket.close();
}

void ClientInterface::make_connect()
{
    initUDP(clientport_);
    //serverInterface->initUDP(serverport_);

    enableItems();

    m_CheckOutSource->setEnabled(true);

    m_PushConnect->setText(QStringLiteral("Disconnect"));
    m_LabelPort->setText("Server connected on " + QString::number(serverport_) + " / Client connected on " + QString::number(clientport_));
}

void ClientInterface::make_disconnect()
{
    deInitUDP();
    //serverInterface->deInitUDP();

    disableItems();

    m_CheckOutSource->setChecked(false);
    m_CheckOutSource->setEnabled(false);

    m_PushConnect->setText(QStringLiteral("Connect"));
    m_LabelPort->setText("Server disconnected / Client disconnected");
}

void ClientInterface::propertyValueChanged(QtProperty *property, const QVariant &value)
{
    Q_UNUSED(value)

    if(!m_Widget)
        return;

    if (!m_propertyController->m_propertyToIndex.contains(property))
        return;

    if( property->propertyName() == A661_WidgetIdent_TEXT)
        return;

    mA661Manager->updateProperty(m_Widget, property->propertyName(), property->valueText());

    auto widgetId = m_Widget->getIdent();
    auto layerId = mA661Manager->getDefinition()->getLayerByIndex(0)->getLayerId();
    auto contextId =  mA661Manager->getDefinition()->getLayerByIndex(0)->getContextId();
    auto commandId = static_cast<int>(A661Constant16Bit::A661_CMD_SET_PARAMETER);
    auto message = m_ListMessages->currentIndex().data(0).toString();
    auto pId = mA661Manager->getAttrHexIdByArincId(message);

    bool ok;
    auto parameterId = pId.toInt(&ok,16);

    if(!ok)return;

    auto attrType = mA661Manager->getAttrTypeByArincId(message);
    auto parameterSize = static_cast<int>(mA661Manager->getAttrBaseSize(attrType).toInt() / 8);

    arincMessageParameter.layerId_      = layerId.toInt();
    arincMessageParameter.contextId_    = contextId.toInt();
    arincMessageParameter.widgetId_     = widgetId.toInt();
    arincMessageParameter.commandId_    = commandId;
    arincMessageParameter.parameterId   = parameterId;
    arincMessageParameter.parameterSize = parameterSize;
    arincMessageParameter.property      = property->propertyName();
    arincMessageParameter.value         = value.toString();

    if(arincMessageParameter.parameterId == static_cast<int>(A661Constant16Bit::A661_COLOR_INDEX)
            || arincMessageParameter.parameterId == static_cast<int>(A661Constant16Bit::A661_FILL_INDEX))
    {
        auto m_color = colorToArincIndex.value(value.toString());
        arincMessageParameter.value = m_color;
    }

    QString pParameterInfo;
    if(parameterId == static_cast<int>(A661Constant16Bit::A661_STRING))
    {
        pParameterInfo = QString("String");
    }
    else
    {
        pParameterInfo = QString::number(parameterSize) +"Bytes";
    }

    m_LabelMessageHeader->setText(QString("Message A661_ParameterStructure_") + pParameterInfo);
}

void ClientInterface::selectionTreeChanged(const QItemSelection& selection)
{
    if (selection.indexes().isEmpty()) return;

    for (auto &index : selection.indexes())
    {
        auto itemName = m_treeModel->data(index).toString();
        auto gItem = m_treeModel->getGraphicItem(itemName);
        if(!gItem)return;

        auto widget = gItem->getWidget();
        if(!widget)return;

        m_Widget = widget;
        if(!m_Widget)return;

        auto widgetId_ = m_Widget->getIdent();
        auto layerId = mA661Manager->getDefinition()->getLayerByIndex(0)->getLayerId();
        auto contextId =  mA661Manager->getDefinition()->getLayerByIndex(0)->getContextId();
        auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(m_Widget->getType());
        auto msgSize = dataTypes->getMessageSize();

        QList<QString> messages;

        for(int i = 0; i < msgSize; i++)
        {
            auto msg = dataTypes->getWidgetMessageByIndex(i)->getArincId();
            if(!msg.isEmpty())
                messages.append(msg);
        }
        auto model = new QStringListModel(this);
        model->setStringList(messages);

        m_ListMessages->setModel(model);
        m_ListMessages->setEditTriggers(QAbstractItemView::NoEditTriggers);

        connect(m_ListMessages->selectionModel(), &QItemSelectionModel::selectionChanged,
                this, &ClientInterface::messageChanged);

        m_propertyController->clearProperty();
        m_LabelMessageHeader->setText("Message A661_ParameterStructure");
    }
}

void ClientInterface::messageChanged(const QItemSelection &selected, const QItemSelection &deselected)
{
    Q_UNUSED(selected);
    Q_UNUSED(deselected);

    if(m_Widget && m_ListMessages)
    {
        auto message = m_ListMessages->currentIndex().data(0).toString();
        auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(m_Widget->getType());
        m_messageName = dataTypes->getWidgetAttributeByArincId(message)->getName();
        m_propertyController->setPropertyByName(m_Widget, message);
    }
}

void ClientInterface::pushConnectClick()
{
    if(m_PushConnect->text() == QStringLiteral("Connect"))
    {
        make_connect();
    }
    else if(m_PushConnect->text() == QStringLiteral("Disconnect"))
    {
        make_disconnect();
    }
}

void ClientInterface::pushSendClick()
{
    if(arincMessageParameter.layerId_ == -1)return;

    m_TextLog->clear();
    arincMessage->create_message(m_sendData, arincMessageParameter);

    m_stringInfo = QString("Data send to port ( " + QString::number(serverport_) + " )\n" + m_sendData.toHex().toUpper() + "\n"
                           + m_Widget->getName()
                           + "   Property: " + arincMessageParameter.property
                           + "   Value: " + arincMessageParameter.value);
    m_TextLog->setText(m_stringInfo);

    sendData(m_sendData);  
}

void ClientInterface::pushSimulatorClick()
{
    m_propertyController->clearProperty();
    m_TextLog->clear();

    if(m_PushSimulator->text() == QStringLiteral("Start Simulation"))
    {
        startSim();
    }
    else if(m_PushSimulator->text() == QStringLiteral("Stop Simulation"))
    {
        stopSim();
    }
}

void ClientInterface::checkEnableOutsource(bool checked)
{
    if(checked)
    {
        disableItems();
    }
    else
    {
        enableItems();
    }

    if(serverInterface)
        serverInterface->setEnableOutSource(checked);
}

void ClientInterface::disableItems()
{
    if(m_PushSimulator->text() == QStringLiteral("Stop Simulation"))
    {
        stopSim();
    }

    m_treeView->clearSelection();
    m_ListMessages->clearSelection();
    m_ListMessages->model()->deleteLater();

    m_PushSend->setEnabled(false);
    m_PushSimulator->setEnabled(false);
    m_treeView->setEnabled(false);
    m_sendData.clear();
    m_propertyController->clearProperty();
    m_TextLog->clear();
}

void ClientInterface::clearText()
{
    m_TextLog->clear();
}

void ClientInterface::enableItems()
{
    m_PushSend->setEnabled(true);
    m_PushSimulator->setEnabled(true);
    m_treeView->setEnabled(true);
}

void ClientInterface::expandTree(const QModelIndex &parentIndex, bool expand)
{
    m_treeView->setExpanded(parentIndex, expand);
    for (qint32 rowNum = 0; rowNum < m_treeModel->rowCount(parentIndex); ++rowNum)
    {
        QModelIndex childIndex = m_treeModel->index(rowNum, 0, parentIndex);
        m_treeView->setExpanded(childIndex, expand);
        expandTree(childIndex, true);
    }
}

void ClientInterface::sendData(QByteArray &arrayData)
{  
    m_sendSocket.writeDatagram(arrayData, QHostAddress::LocalHost, serverport_);
    arrayData.clear();
}

void ClientInterface::sendPropertyValue(const QString &propertyName, const QString &value)
{
    if(!m_Widget)
        return;

    auto widgetId = m_Widget->getIdent();
    auto layerId = mA661Manager->getDefinition()->getLayerByIndex(0)->getLayerId();
    auto contextId =  mA661Manager->getDefinition()->getLayerByIndex(0)->getContextId();
    auto commandId = static_cast<int>(A661Constant16Bit::A661_CMD_SET_PARAMETER);   
    auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(m_Widget->getType());
    auto message = dataTypes->getWidgetAttributeByName(propertyName)->getArincId();
    auto pId = mA661Manager->getAttrHexIdByArincId(message);

    bool ok;
    auto parameterId = pId.toInt(&ok,16);

    if(!ok)return;

    auto attrType = mA661Manager->getAttrTypeByArincId(message);
    auto parameterSize = static_cast<int>(mA661Manager->getAttrBaseSize(attrType).toInt() / 8);

    arincMessageParameter.layerId_      = layerId.toInt();
    arincMessageParameter.contextId_    = contextId.toInt();
    arincMessageParameter.widgetId_     = widgetId.toInt();
    arincMessageParameter.commandId_    = commandId;
    arincMessageParameter.parameterId   = parameterId;
    arincMessageParameter.parameterSize = parameterSize;
    arincMessageParameter.property      = propertyName;
    arincMessageParameter.value         = value;

    if(arincMessageParameter.parameterId == static_cast<int>(A661Constant16Bit::A661_COLOR_INDEX)
            || arincMessageParameter.parameterId == static_cast<int>(A661Constant16Bit::A661_FILL_INDEX))
    {
        auto m_color = colorToArincIndex.value(value);
        arincMessageParameter.value = m_color;
    }

    QString pParameterInfo;
    if(parameterId == static_cast<int>(A661Constant16Bit::A661_STRING))
    {
        pParameterInfo = QString("String");
    }
    else
    {
        pParameterInfo = QString::number(parameterSize) +"Bytes";
    }

    m_LabelMessageHeader->setText(QString("Message A661_ParameterStructure_") + pParameterInfo);

    m_TextLog->clear();
    arincMessage->create_message(m_sendData, arincMessageParameter);

    mA661Manager->updateProperty(m_Widget, propertyName, value);   

    m_stringInfo = QString("Data send to port ( " + QString::number(serverport_) + " )\n" + m_sendData.toHex().toUpper() + "\n"
                           + m_Widget->getName()
                           + "   Property: " + arincMessageParameter.property
                           + "   Value: " + arincMessageParameter.value);


    m_TextLog->setText(m_stringInfo);

    sendData(m_sendData);
}

void ClientInterface::startSim()
{
    m_realTime = 0;
    m_timerId  = startTimer(0);
    m_time.start();
    m_PushSend->setEnabled(false);
    m_PushSimulator->setText(QStringLiteral("Stop Simulation"));
    m_TextLog->setText("Please select item for simulation.");
}

void ClientInterface::stopSim()
{
    if ( m_timerId ) killTimer( m_timerId );
    m_PushSend->setEnabled(true);
    m_PushSimulator->setText(QStringLiteral("Start Simulation"));
}

void ClientInterface::sendWidgetData()
{
    if(m_Widget)
    {
        auto type = static_cast<A661Constant16Bit>(m_Widget->getTypeId());
        auto gItem = m_treeModel->getGraphicItem(m_Widget->getName());
        if(!gItem)return;

        auto widget_= gItem->getGraphicWidget();
        m_TextLog->clear();

        switch (type)
        {
        case  A661Constant16Bit::A661_USER_WIDGET_PFD:
        {
            auto widgetPfd = dynamic_cast<BWidgetPfd*>(widget_->currentWidget_);
            if(widgetPfd)
            {                
                sendPropertyValue(A661_Roll_TEXT, QString::number(static_cast<qreal>(roll)));           
                sendPropertyValue(A661_Pitch_TEXT, QString::number(static_cast<qreal>(pitch)));              
                sendPropertyValue(A661_AirSpeed_TEXT, QString::number(static_cast<qreal>(airspeed)));            
                sendPropertyValue(A661_Altitude_TEXT, QString::number(static_cast<qreal>(altitude)));               
                sendPropertyValue(A661_SlipSkid_TEXT, QString::number(static_cast<qreal>(slipSkid)));               
                sendPropertyValue(A661_TurnRate_TEXT, QString::number(static_cast<qreal>(turnRate / 6.0f)));                
                sendPropertyValue(A661_DevH_TEXT, QString::number(static_cast<qreal>(devH)));               
                sendPropertyValue(A661_DevV_TEXT, QString::number(static_cast<qreal>(devV)));               
                sendPropertyValue(A661_Heading_TEXT, QString::number(static_cast<qreal>(heading)));               
                sendPropertyValue(A661_MachNo_TEXT, QString::number(static_cast<qreal>(machNo)));                
                sendPropertyValue(A661_Pressure_TEXT, QString::number(static_cast<qreal>(pressure)));                
                sendPropertyValue(A661_ClimbRate_TEXT, QString::number(static_cast<qreal>(climbRate / 100.0f)));
            }
            break;
        }
        case  A661Constant16Bit::A661_USER_WIDGET_NAV:
        {
            auto widgetNav = dynamic_cast<BWidgetNav*>(widget_->currentWidget_);
            if(widgetNav)
            {                
                sendPropertyValue(A661_Heading_TEXT, QString::number(static_cast<qreal>(heading)));
                sendPropertyValue(A661_HeadingBug_TEXT, QString::number(static_cast<qreal>(0.0f)));
                sendPropertyValue(A661_Course_TEXT, QString::number(static_cast<qreal>(0.0f)));
                sendPropertyValue(A661_Bearing_TEXT, QString::number(static_cast<qreal>(adf)));
                sendPropertyValue(A661_DevH_TEXT, QString::number(static_cast<qreal>(devH)));
                sendPropertyValue(A661_Distance_TEXT, QString::number(static_cast<qreal>(dme)));
            }
            break;
        }
        case  A661Constant16Bit::A661_USER_WIDGET_ADI:
        {
            auto widgetAdi = dynamic_cast<BWidgetAdi*>(widget_->currentWidget_);
            if(widgetAdi)
            {
                sendPropertyValue(A661_Roll_TEXT, QString::number(static_cast<qreal>(roll)));
                sendPropertyValue(A661_Pitch_TEXT, QString::number(static_cast<qreal>(pitch)));
            }
            break;
        }
        case  A661Constant16Bit::A661_USER_WIDGET_ALT:
        {
            auto widgetAlt = dynamic_cast<BWidgetAlt*>(widget_->currentWidget_);
            if(widgetAlt)
            {               
                sendPropertyValue(A661_Altitude_TEXT, QString::number(static_cast<qreal>(altitude)));
                sendPropertyValue(A661_Pressure_TEXT, QString::number(static_cast<qreal>(pressure)));
            }
            break;
        }
        case  A661Constant16Bit::A661_USER_WIDGET_ASI:
        {
            auto widgetAsi = dynamic_cast<BWidgetAsi*>(widget_->currentWidget_);
            if(widgetAsi)
            {
                sendPropertyValue(A661_AirSpeed_TEXT, QString::number(static_cast<qreal>(airspeed)));
            }
            break;
        }
        case  A661Constant16Bit::A661_USER_WIDGET_HSI:
        {
            auto widgetHsi = dynamic_cast<BWidgetHsi*>(widget_->currentWidget_);
            if(widgetHsi)
            {
                sendPropertyValue(A661_Heading_TEXT, QString::number(static_cast<qreal>(heading)));
            }
            break;
        }
        case  A661Constant16Bit::A661_USER_WIDGET_TC:
        {
            auto widgetTc = dynamic_cast<BWidgetTc*>(widget_->currentWidget_);
            if(widgetTc)
            {
                sendPropertyValue(A661_SlipSkid_TEXT, QString::number(static_cast<qreal>(slipSkid)));              
                sendPropertyValue(A661_TurnRate_TEXT, QString::number(static_cast<qreal>(turnRate / 6.0f)));
            }
            break;
        }
        case  A661Constant16Bit::A661_USER_WIDGET_VSI:
        {
            auto widgetVsi = dynamic_cast<BWidgetVsi*>(widget_->currentWidget_);
            if(widgetVsi)
            {
                sendPropertyValue(A661_ClimbRate_TEXT, QString::number(static_cast<qreal>(climbRate / 100.0f)));
            }
            break;
        }
        case  A661Constant16Bit::A661_MAPHORZ:
        {
            sendPropertyValue(A661_AircraftLatitude_TEXT, QString::number(static_cast<qreal>(latitude)));            
            sendPropertyValue(A661_AircraftLongitude_TEXT, QString::number(static_cast<qreal>(longitude)));
            sendPropertyValue(A661_AircraftOrientation_TEXT, QString::number(static_cast<qreal>(heading)));
            break;
        }

        default:
            return;
        }

        auto simWidget = dynamic_cast<GraphicsView*>(widget_->currentWidget_);
        if(simWidget)
            simWidget->update();
    }
}

void ClientInterface::timerEvent( QTimerEvent *event )
{
    Q_UNUSED(event)

    auto timeStep = m_time.restart();
    m_realTime = m_realTime + timeStep / 1000.0f;

    alpha     =   20.0f * std::sin( m_realTime /  10.0f );
    beta      =   15.0f * std::sin( m_realTime /  10.0f );
    roll      =  180.0f * std::sin( m_realTime /  10.0f );
    pitch     =   90.0f * std::sin( m_realTime /  20.0f );
    heading   =  360.0f * std::sin( m_realTime /  10.0f );
    slipSkid  =    1.0f * std::sin( m_realTime /  10.0f );
    turnRate  =    7.0f * std::sin( m_realTime /  10.0f );
    devH      =    1.0f * std::sin( m_realTime /  20.0f );
    devV      =    1.0f * std::sin( m_realTime /  20.0f );
    airspeed  =  100.0f * std::sin( m_realTime /  5.0f ) +  100.0f;
    altitude  = 9000.0f * std::sin( m_realTime /  40.0f ) + 9000.0f;
    pressure  =    2.0f * std::sin( m_realTime /  20.0f ) +   30.0f;
    climbRate =  650.0f * std::sin( m_realTime /  1.0f );
    machNo    = airspeed / 650.0f;
    adf       = -360.0f * std::sin( m_realTime /  50.0f );
    dme       =   99.0f * std::sin( m_realTime / 100.0f );
    latitude  =   static_cast<float>(39.925533);
    longitude =   static_cast<float>(32.866287);

    sendWidgetData();
}

void ClientInterface::readData()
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
            int layerIdent;
            int contextId;
            int commandId;
            int widgetId;
            A661Constant16Bit parameterId;
            QByteArray data;
            QString valData ;

            auto layer = mA661Manager->getDefinition()->getLayerByIndex(0);
            if(!layer)return;

            arincMessage->getParameters(datagram, layerIdent, contextId, commandId, widgetId, parameterId);

            auto widget = layer->getWidgetByIdent(QString::number(widgetId));
            if(!widget)return;

            QString parameterHexId =QString("0x") +  QString::number( static_cast<int>(parameterId), 16 ).toUpper();
            auto eventArincId = mA661Manager->getEventArincIdByHexId(parameterHexId);

            auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(widget->getType());
            auto eventType = dataTypes->getWidgetEventByIndex(0)->getType();
            auto parameterSize = static_cast<int>(mA661Manager->getAttrBaseSize(eventType).toInt() / 8);
            arincMessage->parseLayerBlock(datagram, parameterSize, data);

            if(static_cast<int> (parameterId) ==  static_cast<int>(A661Constant16Bit::A661_EVT_STRING_CHANGE)
                    || static_cast<int> (parameterId) == static_cast<int>(A661Constant16Bit::A661_EVT_STRING_CHANGE_ABORTED))
                valData = QString::fromUtf8(data);
            else
            {
                QDataStream in(data); //< Attach a read-only stream to it
                if(widget->getTypeId() == static_cast<int> (A661Constant16Bit::A661_COMBO_BOX)
                        || widget->getTypeId() == static_cast<int> (A661Constant16Bit::A661_SCROLL_LIST ))
                    in.setByteOrder(QDataStream::BigEndian); //< Set the proper byte order
                else
                    in.setByteOrder(QDataStream::LittleEndian); //< Set the proper byte order

                quint16 result; //< The result you want
                in >> result; //< Just read it from the stream
                valData = QString::number(result);
            }

            m_TextLog->append("Data received from port ( " + QString::number(clientport_) + " )\n"
                              + datagram.toHex() + "\n" + eventArincId + " -> " + valData);

            /*qDebug() << "Data received from port ( " + QString::number(clientport_) + " )\n"
                        + datagram.toHex() + "\n" + eventArincId + " -> " + valData;*/
        }
    }
}
