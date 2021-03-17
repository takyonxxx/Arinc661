#include "a661_editor/widgets/bwidgetarinc.h"
#include "a661_editor/bgraphicsitem.h"
#include "a661_editor/bpropertycontroller.h"
#include "a661_editor/btreemodel.h"

BWidgetArinc *BWidgetArinc::theInstance_= nullptr;

BWidgetArinc::BWidgetArinc(QWidget *parent)
    :QWidget(parent)
{
    //transparent background
    setStyleSheet("background-color: rgba(0,0,0,0)");

    currentWidget_ = this;
    parent_ = nullptr;
    m_propertyController = BPropertyController::getInstance();
    m_treeModel = BTreeModel::getInstance();

    filled_ = false;
    color_ = A661_ColorDEFAULT_INDEX;
    fillcolor_ = A661_ColorDEFAULT_INDEX;
}

BWidgetArinc* BWidgetArinc::getInstance()
{
    if (theInstance_ == nullptr)
    {
        theInstance_ = new BWidgetArinc();
    }
    return theInstance_;
}

BGraphicsItem *BWidgetArinc::getParent() const
{
    return parent_;
}

void BWidgetArinc::setParent(BGraphicsItem *parent)
{
    parent_ = parent;
}

QSize BWidgetArinc::getSize() const
{
    return size_;
}

void BWidgetArinc::setSize(const QSize &size)
{
    size_ = size;
    if(currentWidget_ != nullptr)
    {
        currentWidget_->setFixedSize(size_);
        this->setFixedSize(size_);
        currentWidget_->repaint();
    }
}

int BWidgetArinc::getType() const
{
    return type_;
}

void BWidgetArinc::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
}

void BWidgetArinc::setText(const QString &LabelText)
{
    m_labelText = LabelText;
    if(type_ == static_cast<int>(A661Constant16Bit::A661_PUSH_BUTTON))
    {
        auto button = dynamic_cast<QPushButton*>(currentWidget_);
        if(button)button->setText(m_labelText);
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_TOGGLE_BUTTON))
    {
        auto button = dynamic_cast<QPushButton*>(currentWidget_);
        if(button)button->setText(m_labelText);
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_LABEL))
    {
        auto label = dynamic_cast<QLabel*>(currentWidget_);
        if(label)label->setText(m_labelText);
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_EDIT_BOX_TEXT))
    {
        auto edit = dynamic_cast<QLineEdit*>(currentWidget_);
        if(edit)edit->setText(m_labelText);
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_CHECK_BUTTON))
    {
        auto check = dynamic_cast<QCheckBox*>(currentWidget_);
        if(check)check->setText(m_labelText);
    }

    setStyle();
}

void BWidgetArinc::setFillColor(const QString &color)
{    
    if(color.isEmpty())return;

    auto m_color = arincToColorIndex.value(color);
    fillcolor_ = m_color;
    setStyle();
}

void BWidgetArinc::setColor(const QString &color)
{
    if(color.isEmpty())return;   

    auto m_color = arincToColorIndex.value(color);
    color_ = m_color;
    setStyle();
}

void BWidgetArinc::setFilled(const bool& Filled)
{
    filled_ = Filled;
    setStyle();
}

void BWidgetArinc::setSelectedEntry(const QString &EntryText)
{
    m_entryText = EntryText;

    if(type_ == static_cast<int>(A661Constant16Bit::A661_COMBO_BOX))
    {
        auto combo = dynamic_cast<QComboBox*>(currentWidget_);
        if(!combo)return;
        combo->setCurrentIndex(static_cast<int>(m_entryText.toFloat()));
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_SCROLL_LIST))
    {
        auto scroll = dynamic_cast<QListWidget*>(currentWidget_);
        if(!scroll)return;
        scroll->setCurrentRow(static_cast<int>(m_entryText.toFloat()));
    }
}


void BWidgetArinc::setCheckButtonState(const QString &state)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_CHECK_BUTTON))
    {
        auto check = dynamic_cast<QCheckBox*>(currentWidget_);
        if(!check)return;
        if(state == A661_CHECK_BUTTON_STATE_SELECTED_INDEX)
        {
            check->setChecked(true);
        }
        else if(state == A661_CHECK_BUTTON_STATE_UNSELECTED_INDEX)
        {
            check->setChecked(false);
        }
    }
}

void BWidgetArinc::setPos(const QPoint &pos)
{
    currentWidget_->move(pos);
}

void BWidgetArinc::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event)

    if(currentWidget_ != nullptr)
    {
        currentWidget_->setFixedSize(size_);
        setStyle();
    }
}

void BWidgetArinc::wgPressed()
{  
    if(type_ == static_cast<int>(A661Constant16Bit::A661_TOGGLE_BUTTON))
    {
        auto button = dynamic_cast<QPushButton*>(currentWidget_);
        if(button->text() == A661_UNSELECTED_DEFAULT_TEXT)
        {
            button->setText(A661_SELECTED_DEAFULT_TEXT);
            emit emitWgPressed(true);
        }
        else if(button->text() == A661_SELECTED_DEAFULT_TEXT)
        {
            button->setText(A661_UNSELECTED_DEFAULT_TEXT);
            emit emitWgPressed(false);
        }
    }
    else
        emit emitWgPressed(true);
}

void BWidgetArinc::wgToggled(bool checked)
{
    emit emitWgPressed(checked);
}

void BWidgetArinc::wgValueChanged(const QString & value)
{
    emit emitWgValueChanged(value);
}

void BWidgetArinc::wgIndexChanged(int index)
{
    emit emitWgIndexChanged(index);
}

void BWidgetArinc::wgReleased()
{   
    emit emitWgPressed(true);
}

void BWidgetArinc::setFlightPathMarker(const float &alpha, const float &beta, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setFlightPathMarker(alpha, beta);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setRoll(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setRoll(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ADI))
    {
        auto widget = dynamic_cast<BWidgetAdi*>(currentWidget_);
        if(!widget)return;
        widget->setRoll(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setPitch(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setPitch(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ADI))
    {
        auto widget = dynamic_cast<BWidgetAdi*>(currentWidget_);
        if(!widget)return;
        widget->setPitch(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setSlipSkid(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setSlipSkid(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_TC))
    {
        auto widget = dynamic_cast<BWidgetTc*>(currentWidget_);
        if(!widget)return;
        widget->setSlipSkid(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setTurnRate(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setTurnRate(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_TC))
    {
        auto widget = dynamic_cast<BWidgetTc*>(currentWidget_);
        if(!widget)return;
        widget->setTurnRate(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setDevH(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setDevH(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV))
    {
        auto widget = dynamic_cast<BWidgetNav*>(currentWidget_);
        if(!widget)return;
        widget->setDeviation(value, true);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setDevV(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setDevV(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setHeading(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setHeading(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV))
    {
        auto widget = dynamic_cast<BWidgetNav*>(currentWidget_);
        if(!widget)return;
        widget->setHeading(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_HSI))
    {
        auto widget = dynamic_cast<BWidgetHsi*>(currentWidget_);
        if(!widget)return;
        widget->setHeading(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setAirspeed(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setAirspeed(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ASI))
    {
        auto widget = dynamic_cast<BWidgetAsi*>(currentWidget_);
        if(!widget)return;
        widget->setAirspeed(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setMachNo(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setMachNo(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setAltitude(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setAltitude(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ALT))
    {
        auto widget = dynamic_cast<BWidgetAlt*>(currentWidget_);
        if(!widget)return;
        widget->setAltitude(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setPressure(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setPressure(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ALT))
    {
        auto widget = dynamic_cast<BWidgetAlt*>(currentWidget_);
        if(!widget)return;
        widget->setPressure(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setClimbRate(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = dynamic_cast<BWidgetPfd*>(currentWidget_);
        if(!widget)return;
        widget->setClimbRate(value);
        if(update)
            widget->update();
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_VSI))
    {
        auto widget = dynamic_cast<BWidgetVsi*>(currentWidget_);
        if(!widget)return;
        widget->setClimbRate(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setHeadingBug(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV))
    {
        auto widget = dynamic_cast<BWidgetNav*>(currentWidget_);
        if(!widget)return;
        widget->setHeadingBug(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setCourse(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV))
    {
        auto widget = dynamic_cast<BWidgetNav*>(currentWidget_);
        if(!widget)return;
        widget->setCourse(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setBearing(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV))
    {
        auto widget = dynamic_cast<BWidgetNav*>(currentWidget_);
        if(!widget)return;
        widget->setBearing(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::setDistance(const float &value, bool update)
{
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV))
    {
        auto widget = dynamic_cast<BWidgetNav*>(currentWidget_);
        if(!widget)return;
        widget->setDistance(value);
        if(update)
            widget->update();
    }
}

void BWidgetArinc::deleteWidget()
{   
    currentWidget_->deleteLater();
}

void BWidgetArinc::setWidget(int type, const QString & text)
{
    if(!parent_)return;

    m_labelText = text;
    type_ = type;

    if(type_ == static_cast<int>(A661Constant16Bit::A661_PUSH_BUTTON))
    {
        auto button = new QPushButton(text, this);

        //connect( button, &QPushButton::pressed, this, &BWidgetArinc::wgPressed);
        connect( button, &QPushButton::released, this, &BWidgetArinc::wgReleased);

        currentWidget_ = button;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_TOGGLE_BUTTON))
    {
        auto button = new QPushButton(A661_UNSELECTED_DEFAULT_TEXT, this);
        button->setCheckable(true);
        connect(button, &QPushButton::pressed, this, &BWidgetArinc::wgPressed);
        currentWidget_ = button;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_LABEL))
    {
        auto label = new QLabel(text, this);
        label->setAlignment(Qt::AlignCenter);
        currentWidget_ = label;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_EDIT_BOX_TEXT))
    {
        auto edit = new QLineEdit(text, this);
        edit->setPlaceholderText("Enter Text");
        edit->setAlignment(Qt::AlignCenter);
        connect(edit, &QLineEdit::textChanged, this, &BWidgetArinc::wgValueChanged);
        currentWidget_ = edit;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_COMBO_BOX))
    {
        auto combo = new QComboBox(this);
        connect(combo,  SIGNAL(currentIndexChanged(int)), this, SLOT(wgIndexChanged(int)));
        currentWidget_ = combo;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_SCROLL_LIST))
    {
        auto listWidget = new QListWidget(this);
        connect(listWidget, &QListWidget::currentRowChanged, this, &BWidgetArinc::wgIndexChanged);
        currentWidget_ = listWidget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_CHECK_BUTTON))
    {
        auto checkBox = new QCheckBox(text, this);
        connect(checkBox, &QCheckBox::toggled, this, &BWidgetArinc::wgToggled);
        currentWidget_ = checkBox;
    }
    else if (type_ == static_cast<int>(A661Constant16Bit::A661_GP_ARC_CIRCLE))
    {
        auto widget = new BWidgetArc(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_GP_RECTANGLE))
    {
        auto widget = new BWidgetRectangle(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_GP_TRIANGLE))
    {
        auto widget = new BWidgetTriangle(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD))
    {
        auto widget = new BWidgetPfd(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV))
    {
        auto widget = new BWidgetNav(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ADI))
    {
        auto widget = new BWidgetAdi(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ALT))
    {
        auto widget = new BWidgetAlt(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ASI))
    {
        auto widget = new BWidgetAsi(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_HSI))
    {
        auto widget = new BWidgetHsi(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_TC))
    {
        auto widget = new BWidgetTc(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_VSI))
    {
        auto widget = new BWidgetVsi(this);
        currentWidget_ = widget;
    }
    else if(type_ == static_cast<int>(A661Constant16Bit::A661_MAPHORZ))
    {
        auto engine = new QQmlEngine(this);
        auto view = new QQuickWidget(engine, this);
        view->setSource(QUrl("qrc:/qml/MapView.qml"));
        view->setResizeMode(QQuickWidget::SizeRootObjectToView);
        currentWidget_ = view;
    }
    else
    {
        auto widget = new BWidgetTemp(this);
        widget->setStyleSheet("margin-left:50%; margin-right:50%;");
        currentWidget_ = widget;
    }
}

void BWidgetArinc::setStyle()
{
    QString currentColor = QStringLiteral(A661_DEFAULT_COLOR);
    QString currentFillColor = QStringLiteral(A661_DEFAULT_FILL_COLOR);

    currentColor = colorIndexToColor.value(color_);

    if(filled_)
    {
        currentFillColor = colorIndexToColor.value(fillcolor_);
    }

    if(type_ == static_cast<int>(A661Constant16Bit::A661_NULL)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_PFD)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_NAV)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ADI)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ALT)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_ASI)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_HSI)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_TC)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_USER_WIDGET_VSI)) currentFillColor= "rgba(0,0,0,0)";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_EDIT_BOX_TEXT)) currentFillColor= "white";
    if(type_ == static_cast<int>(A661Constant16Bit::A661_LABEL))currentFillColor= "rgba(0,0,0,0)";

    QString wStyle = QString("background-color : %0; color : %1; Text-align:center; border-width: 0px; border-style: solid")
            .arg(currentFillColor, currentColor);

    if(currentWidget_)
    {
        if(type_ == static_cast<int>(A661Constant16Bit::A661_GP_TRIANGLE))
        {
            auto widget = dynamic_cast<BWidgetTriangle*>(currentWidget_);
            if(widget)
            {
                widget->setFilled(filled_);
                widget->setColor(color_);
                widget->setFillColor(fillcolor_);
            }
        }
        else if(type_ == static_cast<int>(A661Constant16Bit::A661_GP_RECTANGLE))
        {
            auto widget = dynamic_cast<BWidgetRectangle*>(currentWidget_);
            if(widget)
            {
                widget->setFilled(filled_);
                widget->setColor(color_);
                widget->setFillColor(fillcolor_);
            }
        }
        else if(type_ == static_cast<int>(A661Constant16Bit::A661_GP_ARC_CIRCLE))
        {
            auto widget = dynamic_cast<BWidgetArc*>(currentWidget_);
            if(widget)
            {
                widget->setFilled(filled_);
                widget->setColor(color_);
                widget->setFillColor(fillcolor_);
            }
        }
        else if(type_ == static_cast<int>(A661Constant16Bit::A661_CHECK_BUTTON))
        {
            currentWidget_->setStyleSheet("margin-left:20%; margin-right:0%;");
        }
        else
        {
            currentWidget_->setStyleSheet(wStyle);
        }

        auto font = currentWidget_->font();
        qreal fontSize = getWidgetMaximumFontSize(currentWidget_, m_labelText);

        auto combo = dynamic_cast<QComboBox*>(currentWidget_);
        auto scroll = dynamic_cast<QListWidget*>(currentWidget_);
        if(combo || scroll)
        {
            fontSize = getWidgetMaximumFontSize(currentWidget_, "ONEONE");
        }

        font.setPointSize(static_cast<int>(fontSize));
        currentWidget_->setFont(font);
        currentWidget_->repaint();
    }
}

void BWidgetArinc::setMapRotation(float angle)
{
    auto widget = dynamic_cast<QQuickWidget*>(currentWidget_);
    if(widget)
    {
        QObject *object = widget->rootObject();
        QVariant rotation = QVariant(angle);
        if(object != nullptr)
        {
            QMetaObject::invokeMethod(object, "setrotation",
                                      Q_ARG(QVariant, rotation));
        }
    }
}

void BWidgetArinc::setMapCoordinates(float lat, float lng)
{
    auto widget = dynamic_cast<QQuickWidget*>(currentWidget_);
    if(widget)
    {
        QObject *object = widget->rootObject();
        QVariant posx = QVariant(lat);
        QVariant posy = QVariant(lng);

        if(object != nullptr)
        {
            QMetaObject::invokeMethod(object, "recenter",
                                      Q_ARG(QVariant, posx),
                                      Q_ARG(QVariant, posy));
        }
    }
}

qreal BWidgetArinc::getWidgetMaximumFontSize(QWidget *widget, const QString &text)
{
    auto font = widget->font();

    auto widgetRect = widget->contentsRect();
    auto widgetWidth = widgetRect.width();
    auto widgetHeight = widgetRect.height();

    QRectF newFontSizeRect;
    auto currentSize = font.pointSizeF();

    auto step = currentSize/2.0;

    /* If too small, increase step */
    if (step<=FONT_PRECISION)
    {
        step = FONT_PRECISION * 4.0;
    }

    auto lastTestedSize = currentSize;

    qreal currentHeight = 0;
    qreal currentWidth = 0;
    if (text=="")
    {
        return currentSize;
    }

    /* Only stop when step is small enough and new size is smaller than QWidget */
    while(step>FONT_PRECISION || (currentHeight > widgetHeight) || (currentWidth > widgetWidth)){
        /* Keep last tested value */
        lastTestedSize = currentSize;

        /* Test label with its font */
        font.setPointSizeF(currentSize);
        /* Use font metrics to test */
        QFontMetricsF fm(font);
        newFontSizeRect = fm.boundingRect(widgetRect,  0, text);

        currentHeight = newFontSizeRect.height();
        currentWidth = newFontSizeRect.width();

        /* If new font size is too big, decrease it */
        if ((currentHeight > widgetHeight) || (currentWidth > widgetWidth)){
            //qDebug() << "-- contentsRect()" << label->contentsRect() << "rect"<< label->rect() << " newFontSizeRect" << newFontSizeRect << "Tight" << text << currentSize;
            currentSize -=step;
            /* if step is small enough, keep it constant, so it converge to biggest font size */
            if (step>FONT_PRECISION)
            {
                step/= 2.0;
            }
            /* Do not allow negative size */
            if (currentSize<=0)
            {
                break;
            }
        }
        /* If new font size is smaller than maximum possible size, increase it */
        else
        {
            currentSize +=step;
        }
    }

    return lastTestedSize - 8.0;
}
