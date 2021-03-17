#include "bdrawmanager.h"
#include "bgraphicsitem.h"
#include "bgraphicslineitem.h"
#include "bdrawview.h"

BDrawManager::BDrawManager(DrawScene* scene)
{
    m_scene = scene;
    mA661Manager = A661::Managers::A661Manager::getInstance();
}

GraphicsItem* BDrawManager::drawGraphicItem(WidgetDefinition* widget, bool fromFile)
{
    GraphicsItem* graphicsItem{nullptr};
    if(!widget)return nullptr;

    auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(widget->getType());
    bool ok;
    int parsedValue = dataTypes->getHexId().toInt(&ok, 16);
    if (ok)
    {
        widget->setTypeId(parsedValue);
    }

    auto cat = dataTypes->getCat();
    if(cat == A661_Container_TEXT)
        widget->setIsContainer(true);

    auto typeId     = widget->getTypeId();

    if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_LINE))
    {
        graphicsItem = new BGraphicsLineItem();
        if(graphicsItem)
        {
            graphicsItem->setWidget(m_scene, widget);
            graphicsItem->setIsRotatable(false);
            auto m_Color        = widget->getPropertyValueByName( A661_ColorIndex_TEXT);
            auto l_Color = colorToArincIndex.value(m_Color);
            dynamic_cast<BGraphicsLineItem*>(graphicsItem)->setColor(l_Color);
        }
    }
    else
    {
        graphicsItem = new BGraphicsItem();
        if(graphicsItem)
        {
            graphicsItem->setWidget(m_scene, widget);
            graphicsItem->setIsRotatable(false);
        }
    }

    if(graphicsItem)
    {
        m_scene->addItem(graphicsItem);

        if(dynamic_cast<DrawView*>(m_scene->view())->isServer())
        {
            graphicsItem->setProxyZValue(graphicsItem->zValue() + .1);
        }
        else
        {
            graphicsItem->setProxyZValue(graphicsItem->zValue() - .1);
        }

        if(!fromFile)
            setItemGeometryFromProperty(graphicsItem, typeId);
        else
            setItemGeometryFromFile(graphicsItem, typeId);

        setItemWidgetProperties(graphicsItem, typeId);
        setUserWidgetValues(graphicsItem);

        graphicsItem->updateCoordinate();
    }
    return graphicsItem;
}

void BDrawManager::getContainerXY(WidgetDefinition* widget, int & containerX, int & containerY
                                  , int & containerRX, int & containerRY)
{
    auto parent = widget->getParent();
    if(parent)
    {
        containerX += parent->getPropertyValueByName(A661_PosX_TEXT).toDouble();
        containerY += parent->getPropertyValueByName(A661_PosY_TEXT).toDouble();
        containerRX += parent->getPropertyValueByName(A661_SizeX_TEXT).toDouble();
        containerRY += parent->getPropertyValueByName(A661_SizeY_TEXT).toDouble();
        getContainerXY(parent, containerX, containerY, containerRX, containerRY);
    }
}

void BDrawManager::setItemGeometryFromFile(GraphicsItem *graphicsItem, int typeId)
{
    auto widget = graphicsItem->getWidget();
    if(!widget)return;

    auto rx             = widget->getPropertyValueByName(A661_SizeX_TEXT).toDouble();
    auto ry             = widget->getPropertyValueByName(A661_SizeY_TEXT).toDouble();
    auto x              = widget->getPropertyValueByName(A661_PosX_TEXT).toDouble();
    auto y              = widget->getPropertyValueByName(A661_PosY_TEXT).toDouble();
    auto containerRX    = 0;
    auto containerRY    = 0;
    int containerX      = 0;
    int containerY      = 0;

    getContainerXY(widget, containerX, containerY, containerRX, containerRY);

    if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_ARC_CIRCLE))
    {
        auto radius_ = widget->getPropertyValueByName( A661_Radius_TEXT).toFloat();
        graphicsItem->setSize(QSize(static_cast<int>(2*radius_), static_cast<int>(2*radius_)));
        graphicsItem->setPos(static_cast<qreal>(x) + containerX, static_cast<qreal>(y) + containerY);
    }
    else if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_LINE))
    {
        auto lItem =  dynamic_cast<BGraphicsLineItem*>(graphicsItem);
        if(lItem == nullptr)
            return;

        lItem->clearPoints();

        auto posXStart = widget->getPropertyValueByName( A661_PosXStart_TEXT).toDouble();
        auto posYStart = widget->getPropertyValueByName( A661_PosYStart_TEXT).toDouble();
        auto posXEnd   = widget->getPropertyValueByName( A661_PosXEnd_TEXT).toDouble();
        auto posYEnd   = widget->getPropertyValueByName( A661_PosYEnd_TEXT).toDouble();

        posXStart = static_cast<int>(posXStart  + containerX);
        posYStart = static_cast<int>(posYStart  + containerY);
        posXEnd = static_cast<int>(posXEnd      + containerX);
        posYEnd = static_cast<int>(posYEnd      + containerY);

        auto c_down = QPointF(static_cast<qreal>(posXStart),  static_cast<qreal>(posYStart) );
        auto c_last = QPointF(static_cast<qreal>(posXEnd) , static_cast<qreal>(posYEnd));

        lItem->setPos(c_down);
        lItem->addPoint(c_down + QPoint(1,0));
        lItem->addPoint(c_last + QPoint(1,0));
        lItem->controlProperty(1, c_last);
        lItem->updateCoordinate();
    }
    else if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_TRIANGLE))
    {
        auto posX2 = widget->getPropertyValueByName(A661_PosX2_TEXT).toDouble();
        auto posY2 = widget->getPropertyValueByName(A661_PosY2_TEXT).toDouble();
        auto posX3 = widget->getPropertyValueByName(A661_PosX3_TEXT).toDouble();
        auto posY3 = widget->getPropertyValueByName(A661_PosY3_TEXT).toDouble();

        QVector<QPoint> points;
        points.append(QPoint(static_cast<int>(x), static_cast<int>(y)));
        points.append(QPoint(static_cast<int>(posX2), static_cast<int>(posY2)));
        points.append(QPoint(static_cast<int>(posX3), static_cast<int>(posY3)));

        int sizeX = static_cast<int>(posX3 - posX2);
        int sizeY = static_cast<int>(y - posY2);

        graphicsItem->setPos(static_cast<int>(points.at(1).x() + static_cast<int>(sizeX/2) + containerX),
                             static_cast<int>(points.at(1).y() + static_cast<int>(sizeY/2) + containerY));
        graphicsItem->setSize(QSize(sizeX, sizeY));
    }
    else
    {
        auto pos_x = floor(static_cast<qreal>(x) + static_cast<qreal>(rx / 2) + containerX);
        auto pos_y = floor(static_cast<qreal>(y) + static_cast<qreal>(ry / 2) + containerY);

        graphicsItem->setSize(QSize(static_cast<int>(rx), static_cast<int>(ry)));
        graphicsItem->setPos(pos_x, pos_y);
    }

    graphicsItem->updateCoordinate();
}


void BDrawManager::setItemGeometryFromProperty(GraphicsItem *graphicsItem, int typeId)
{
    auto widget = graphicsItem->getWidget();
    if(!widget)return;

    auto rx             = widget->getPropertyValueByName(A661_SizeX_TEXT).toDouble();
    auto ry             = widget->getPropertyValueByName(A661_SizeY_TEXT).toDouble();
    auto x              = widget->getPropertyValueByName(A661_PosX_TEXT).toDouble();
    auto y              = widget->getPropertyValueByName(A661_PosY_TEXT).toDouble();
    auto containerRX    = 0;
    auto containerRY    = 0;
    int containerX      = 0;
    int containerY      = 0;

    auto parent = widget->getParent();
    if(parent)
    {
        containerX += parent->getPropertyValueByName(A661_PosX_TEXT).toDouble();
        containerY += parent->getPropertyValueByName(A661_PosY_TEXT).toDouble();
        containerRX += parent->getPropertyValueByName(A661_SizeX_TEXT).toDouble();
        containerRY += parent->getPropertyValueByName(A661_SizeY_TEXT).toDouble();
    }

    if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_ARC_CIRCLE))
    {
        auto radius_ = widget->getPropertyValueByName( A661_Radius_TEXT).toFloat();
        graphicsItem->setSize(QSize(static_cast<int>(2*radius_), static_cast<int>(2*radius_)));
        graphicsItem->setPos(static_cast<qreal>(x) - static_cast<qreal>(containerRX / 2), static_cast<qreal>(y) - static_cast<qreal>(containerRY / 2));
    }
    else if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_LINE))
    {
        auto lItem =  dynamic_cast<BGraphicsLineItem*>(graphicsItem);
        if(lItem == nullptr)
            return;

        lItem->clearPoints();

        auto posXStart = widget->getPropertyValueByName( A661_PosXStart_TEXT).toDouble();
        auto posYStart = widget->getPropertyValueByName( A661_PosYStart_TEXT).toDouble();
        auto posXEnd   = widget->getPropertyValueByName( A661_PosXEnd_TEXT).toDouble();
        auto posYEnd   = widget->getPropertyValueByName( A661_PosYEnd_TEXT).toDouble();

        posXStart = static_cast<int>(posXStart + containerX);
        posYStart = static_cast<int>(posYStart + containerY);
        posXEnd = static_cast<int>(posXEnd + containerX);
        posYEnd = static_cast<int>(posYEnd + containerY);

        auto c_down = QPointF(static_cast<qreal>(posXStart),  static_cast<qreal>(posYStart) );
        auto c_last = QPointF(static_cast<qreal>(posXEnd) , static_cast<qreal>(posYEnd));

        lItem->setPos(c_down);
        lItem->addPoint(c_down + QPoint(1,0));
        lItem->addPoint(c_last + QPoint(1,0));
        lItem->controlProperty(1, c_last);
        lItem->updateCoordinate();
    }
    else if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_TRIANGLE))
    {
        auto posX2 = widget->getPropertyValueByName(A661_PosX2_TEXT).toDouble();
        auto posY2 = widget->getPropertyValueByName(A661_PosY2_TEXT).toDouble();
        auto posX3 = widget->getPropertyValueByName(A661_PosX3_TEXT).toDouble();
        auto posY3 = widget->getPropertyValueByName(A661_PosY3_TEXT).toDouble();

        QVector<QPoint> points;
        points.append(QPoint(static_cast<int>(x), static_cast<int>(y)));
        points.append(QPoint(static_cast<int>(posX2), static_cast<int>(posY2)));
        points.append(QPoint(static_cast<int>(posX3), static_cast<int>(posY3)));

        int sizeX = static_cast<int>(posX3 - posX2);
        int sizeY = static_cast<int>(y - posY2);

        graphicsItem->setPos(static_cast<int>(points.at(1).x() + static_cast<int>(sizeX/2) - static_cast<qreal>(containerRX / 2)),
                             static_cast<int>(points.at(1).y() + static_cast<int>(sizeY/2) - static_cast<qreal>(containerRY / 2)));
        graphicsItem->setSize(QSize(sizeX, sizeY));
    }
    else
    {
        auto pos_x = floor(static_cast<qreal>(x) + static_cast<qreal>(rx / 2) - static_cast<qreal>(containerRX/2));
        auto pos_y = floor(static_cast<qreal>(y) + static_cast<qreal>(ry / 2) - static_cast<qreal>(containerRY/2));

        graphicsItem->setSize(QSize(static_cast<int>(rx), static_cast<int>(ry)));
        graphicsItem->setPos(pos_x, pos_y);
    }

    graphicsItem->updateCoordinate();
}

void BDrawManager::setItemWidgetProperties(GraphicsItem *graphicsItem, int typeId)
{
    auto widget = graphicsItem->getWidget();
    if(!widget)return;

    auto m_Color        = widget->getPropertyValueByName( A661_ColorIndex_TEXT);
    auto m_FillColor    = widget->getPropertyValueByName( A661_FillIndex_TEXT);
    auto m_Filled       = widget->getPropertyValueByName( A661_Filled_TEXT);
    auto m_Checked      = widget->getPropertyValueByName( A661_CheckButtonState_TEXT);
    auto m_Enabled      = widget->getPropertyValueByName( A661_Enable_TEXT);
    auto m_Visible      = widget->getPropertyValueByName( A661_Visible_TEXT);
    auto text           = widget->getPropertyValueByName( A661_LabelString_TEXT);
    if(text.isEmpty())
        text            = widget->getPropertyValueByName( A661_String_TEXT);
    auto rotation       = widget->getPropertyValueByName(A661_RotationAngle_TEXT).toFloat();


    auto widget_ = dynamic_cast<BWidgetArinc*>(graphicsItem->getGraphicWidget());
    if(widget_)
    {
        auto w_Color = colorToArincIndex.value(colorToColorIndex.value(m_Color));
        auto w_FillColor = colorToArincIndex.value(colorToColorIndex.value(m_FillColor));
        auto mArrayList = widget->getMapArrayProperty();

        widget_->setColor(w_Color);
        widget_->setFillColor(w_FillColor);
        widget_->setFilled(m_Filled == A661_TRUE_TEXT ? 1 : 0);
        widget_->setText(text);
        widget_->setEnabled(m_Enabled == A661_TRUE_TEXT ? 1 : 0);
        widget_->setVisible(m_Visible == A661_TRUE_TEXT ? 1 : 0);
        graphicsItem->setRotation(static_cast<qreal>(rotation));

        if(typeId == static_cast<int>(A661Constant16Bit::A661_CHECK_BUTTON))
        {
            auto checkBox = dynamic_cast<QCheckBox*>(widget_->currentWidget_);
            if(checkBox)
            {
                auto checked = QString::number(m_Checked == A661_SELECTED_TEXT ? 1 : 0);
                widget_->setCheckButtonState(checked);
            }
        }
        else if(typeId == static_cast<int>(A661Constant16Bit::A661_GP_ARC_CIRCLE))
        {
            auto arc = dynamic_cast<BWidgetArc*>(widget_->currentWidget_);
            if(arc)
            {
                auto m_startAngle = widget->getPropertyValueByName(A661_StartAngle_TEXT).toFloat();
                auto m_spanAngle  = widget->getPropertyValueByName(A661_EndAngle_TEXT).toFloat();

                arc->setStartAngle(m_startAngle);
                arc->setSpanAngle(m_spanAngle);
            }
        }
        else if(typeId == static_cast<int>(A661Constant16Bit::A661_COMBO_BOX))
        {
            auto combo = dynamic_cast<QComboBox*>(widget_->currentWidget_);
            if(combo)
            {
                if(mArrayList.size() > 0)
                {
                    QStringList list;

                    for(auto &arrayItem: mArrayList)
                    {
                        list.append(arrayItem.second);
                    }

                    combo->clear();
                    combo->addItems(list);
                    auto selectedEntry = widget->getPropertyValueByName(A661_SelectedEntry_TEXT).toDouble();
                    if(selectedEntry <= 0)selectedEntry = 1;
                    combo->setCurrentIndex(selectedEntry - 1);
                }
            }
        }
        else if(typeId == static_cast<int>(A661Constant16Bit::A661_SCROLL_LIST))
        {
            auto listWidget = dynamic_cast<QListWidget*>(widget_->currentWidget_);
            if(listWidget)
            {
                if(mArrayList.size() > 0)
                {
                    QStringList list;

                    for(auto &arrayItem: mArrayList)
                    {
                        list.append(arrayItem.second);
                    }

                    listWidget->clear();
                    listWidget->addItems(list);
                    auto selectedEntry = widget->getPropertyValueByName(A661_SelectedEntry_TEXT).toDouble();
                    if(selectedEntry <= 0)selectedEntry = 1;
                    listWidget->setCurrentRow(selectedEntry - 1);
                }
            }
        }
    }
}

void BDrawManager::setUserWidgetValues(GraphicsItem *graphicsItem)
{
    auto widget = graphicsItem->getWidget();
    if(!widget)return;

    auto type = static_cast<A661Constant16Bit>(widget->getTypeId());
    auto gWidget= graphicsItem->getGraphicWidget();

    switch (type)
    {
    case  A661Constant16Bit::A661_USER_WIDGET_PFD:
    {
        auto widgetPfd = dynamic_cast<BWidgetPfd*>(gWidget->currentWidget_);
        if(widgetPfd)
        {
            auto roll = widget->getPropertyValueByName(A661_Roll_TEXT).toFloat();
            gWidget->setRoll(roll, false);

            auto pitch = widget->getPropertyValueByName(A661_Pitch_TEXT).toFloat();
            gWidget->setPitch(pitch, false);

            auto slipSkid = widget->getPropertyValueByName(A661_SlipSkid_TEXT).toFloat();
            gWidget->setSlipSkid(slipSkid, false);

            auto turnRate = widget->getPropertyValueByName(A661_TurnRate_TEXT).toFloat();
            gWidget->setTurnRate(turnRate, false);

            auto devH = widget->getPropertyValueByName(A661_DevH_TEXT).toFloat();
            gWidget->setDevH(devH, false);

            auto devV = widget->getPropertyValueByName(A661_DevV_TEXT).toFloat();
            gWidget->setDevV(devV, false);

            auto heading = widget->getPropertyValueByName(A661_Heading_TEXT).toFloat();
            gWidget->setHeading(heading, false);

            auto airSpeed = widget->getPropertyValueByName(A661_AirSpeed_TEXT).toFloat();
            gWidget->setAirspeed(airSpeed, false);

            auto machNo  = widget->getPropertyValueByName(A661_MachNo_TEXT).toFloat();
            gWidget->setMachNo(machNo, false);

            auto altitude = widget->getPropertyValueByName(A661_Altitude_TEXT).toFloat();
            gWidget->setAltitude(altitude, false);

            auto pressure  = widget->getPropertyValueByName(A661_Pressure_TEXT).toFloat();
            gWidget->setPressure(pressure, false);

            auto climbRate  = widget->getPropertyValueByName(A661_ClimbRate_TEXT).toFloat();
            gWidget->setClimbRate(climbRate, false);

            widgetPfd->update();
        }
        break;
    }
    case  A661Constant16Bit::A661_USER_WIDGET_NAV:
    {
        auto widgetNav = dynamic_cast<BWidgetNav*>(gWidget->currentWidget_);
        if(widgetNav)
        {
            auto roll = widget->getPropertyValueByName(A661_Heading_TEXT).toFloat();
            gWidget->setHeading(roll, false);

            auto pitch = widget->getPropertyValueByName(A661_HeadingBug_TEXT).toFloat();
            gWidget->setHeadingBug(pitch, false);

            auto slipSkid = widget->getPropertyValueByName(A661_Course_TEXT).toFloat();
            gWidget->setCourse(slipSkid, false);

            auto turnRate = widget->getPropertyValueByName(A661_Bearing_TEXT).toFloat();
            gWidget->setBearing(turnRate, false);

            auto devH = widget->getPropertyValueByName(A661_DevH_TEXT).toFloat();
            gWidget->setDevH(devH, false);

            auto devV = widget->getPropertyValueByName(A661_Distance_TEXT).toFloat();
            gWidget->setDistance(devV, false);

            widgetNav->update();
        }
        break;
    }
    case  A661Constant16Bit::A661_USER_WIDGET_ADI:
    {
        auto widgetAdi = dynamic_cast<BWidgetAdi*>(gWidget->currentWidget_);
        if(widgetAdi)
        {
            auto roll = widget->getPropertyValueByName(A661_Roll_TEXT).toFloat();
            gWidget->setRoll(roll, false);

            auto pitch = widget->getPropertyValueByName(A661_Pitch_TEXT).toFloat();
            gWidget->setPitch(pitch, false);

            widgetAdi->update();
        }
        break;
    }
    case  A661Constant16Bit::A661_USER_WIDGET_ALT:
    {
        auto widgetAlt = dynamic_cast<BWidgetAlt*>(gWidget->currentWidget_);
        if(widgetAlt)
        {
            auto alt = widget->getPropertyValueByName(A661_Altitude_TEXT).toFloat();
            gWidget->setAltitude(alt, false);

            auto pressure = widget->getPropertyValueByName(A661_Pressure_TEXT).toFloat();
            gWidget->setPressure(pressure, false);

            widgetAlt->update();
        }
        break;
    }
    case  A661Constant16Bit::A661_USER_WIDGET_ASI:
    {
        auto widgetAsi = dynamic_cast<BWidgetAsi*>(gWidget->currentWidget_);
        if(widgetAsi)
        {
            auto aSpeed = widget->getPropertyValueByName(A661_AirSpeed_TEXT).toFloat();
            gWidget->setAirspeed(aSpeed, false);

            widgetAsi->update();
        }
        break;
    }
    case  A661Constant16Bit::A661_USER_WIDGET_HSI:
    {
        auto widgetHsi = dynamic_cast<BWidgetHsi*>(gWidget->currentWidget_);
        if(widgetHsi)
        {
            auto heading = widget->getPropertyValueByName(A661_Heading_TEXT).toFloat();
            gWidget->setHeading(heading, false);

            widgetHsi->update();
        }

        break;
    }
    case  A661Constant16Bit::A661_USER_WIDGET_TC:
    {
        auto widgetTc = dynamic_cast<BWidgetTc*>(gWidget->currentWidget_);
        if(widgetTc)
        {
            auto turnRate = widget->getPropertyValueByName(A661_TurnRate_TEXT).toFloat();
            gWidget->setTurnRate(turnRate, false);

            auto slipSkid = widget->getPropertyValueByName(A661_SlipSkid_TEXT).toFloat();
            gWidget->setSlipSkid(slipSkid, false);

            widgetTc->update();
        }
        break;
    }
    case  A661Constant16Bit::A661_USER_WIDGET_VSI:
    {
        auto widgetVsi = dynamic_cast<BWidgetVsi*>(gWidget->currentWidget_);
        if(widgetVsi)
        {
            auto climbRate = widget->getPropertyValueByName(A661_ClimbRate_TEXT).toFloat();
            gWidget->setClimbRate(climbRate, false);

            widgetVsi->update();
        }
        break;
    }
    case  A661Constant16Bit::A661_MAPHORZ:
    {
        auto lat = widget->getPropertyValueByName(A661_AircraftLatitude_TEXT).toFloat();
        auto lon = widget->getPropertyValueByName(A661_AircraftLongitude_TEXT).toFloat();
        auto heading = widget->getPropertyValueByName(A661_AircraftOrientation_TEXT).toFloat();
        gWidget->setMapCoordinates(lat, lon);
        gWidget->setMapRotation(heading);
        break;
    }

    default:
        break;
    }
}

