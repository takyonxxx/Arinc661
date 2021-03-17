#include "mainwindow.h"

using namespace  std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{   
    triggerScene = false;
    theControlledObject = nullptr;

    setWindowIcon(QIcon(":/icons/bites.png"));
    setWindowTitle(tr("Agata Editor"));
    setUnifiedTitleAndToolBarOnMac(true);

    m_treeModel = BTreeModel::getInstance();
    m_propertyController = BPropertyController::getInstance();
    mA661Manager = A661::Managers::A661Manager::getInstance();

    undoStack = new QUndoStack(this);
    undoView = new QUndoView(undoStack);
    undoView->setWindowTitle(tr("Command List"));
    undoView->setAttribute(Qt::WA_QuitOnClose, false);
    undoView->setStyleSheet(tr("QListView {background-color :#e6e6e6; color : black; font: 8pt}"));

    dockUndo = new QDockWidget("Undo - Redo", this);
    dockUndo->setFeatures(QDockWidget::DockWidgetMovable);
    addDockWidget(Qt::RightDockWidgetArea, dockUndo);
    dockUndo->setWidget(undoView);

    mdiArea = new QMdiArea;
    mdiArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    mdiArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    mdiArea->setWindowIcon(QIcon(":/icons/layers.png"));
    mdiArea->setAttribute(Qt::WA_DeleteOnClose);
    setCentralWidget(mdiArea);
    QObject::connect(mdiArea, &QMdiArea::subWindowActivated, this, &MainWindow::updateMenus);

    windowMapper = new QSignalMapper(this);
    QObject::connect(windowMapper, SIGNAL(mapped(QWidget*)), this, SLOT(setActiveSubWindow(QWidget*)));

    createToolBox();
    createActions();
    createMenus();
    createToolbars();
    createPropertyController();
    createTreeView();
    newFile();

    mdiArea->tileSubWindows();

    QObject::connect(QApplication::clipboard(),SIGNAL(dataChanged()),this,SLOT(dataChanged()));
    QObject::connect(&m_timer,&QTimer::timeout,this, &MainWindow::updateActions);
    m_timer.start(250);

    splitDockWidget(dockUndo, dockProperty, Qt::Vertical);
    splitDockWidget(dockToolBox, dockTreeView, Qt::Vertical);

    dockToolBox->setMinimumHeight(mdiArea->height() / 2);
    dockTreeView->setMinimumHeight(mdiArea->height() / 2);
    dockUndo->setMinimumHeight(mdiArea->height() / 3);
    dockProperty->setMinimumHeight(2*mdiArea->height() / 3);

    dockStatus = new QDockWidget("Status", this);
    dockStatus->setFeatures(QDockWidget::DockWidgetMovable);
    addDockWidget(Qt::BottomDockWidgetArea, dockStatus);
}

MainWindow::~MainWindow()
{
    mA661Manager->deleteLater();
    mA661Manager = nullptr;

    m_propertyController->deleteLater();
    m_propertyController = nullptr;

    m_treeModel->deleteLater();
    m_treeModel = nullptr;

    m_ServerInterface->deleteLater();
    m_ServerInterface = nullptr;

    m_ClientInterface->deleteLater();
    m_ClientInterface = nullptr;
}

void MainWindow::newFile()
{
    if(!mA661Manager)return;
    if(!m_treeModel)return;
    if(!m_propertyController)return;

    if (activeMdiChild()) mdiArea->closeAllSubWindows();
    resetEditor();

    auto child = createMdiChild();
    child->scale(1 / 1.6, 1 / 1.6);
    child->newFile();
    child->show();

    m_treeModel->reset();

    if(mDefinition)
        delete mDefinition;

    mDefinition = new Definition();

    mA661Manager->setDefinition(mDefinition);
    mDefinition->setName("WidgetSet1");
    mDefinition->addProperty(A661_ApplicationId_TEXT, "1");
    mDefinition->setLibraryVersion("0");
    mDefinition->setSuppVersion("6");

    QRect screenSize = QGuiApplication::primaryScreen()->availableGeometry();

    Layer* layer = new Layer();
    layer->setName("Layer_" + QString::number(1));
    layer->addProperty(A661_LayerId_TEXT, QString::number(1));
    layer->addProperty(A661_ContextNumber_TEXT, "0");
    layer->addProperty(A661_Height_TEXT, QString::number(screenSize.height()));
    layer->addProperty(A661_Width_TEXT, QString::number(screenSize.width()));

    mDefinition->addLayer(layer);
    m_treeModel->setDefinition(mDefinition);

    QStringList headers;
    headers << m_treeModel->getDefinition()->getName();
    m_treeModel->setHorizontalHeaderLabels(headers);

    if(m_treeModel && !m_treeModel->hasChildren())
    {
        m_treeModel->insertRootItem(mDefinition->getLayerByIndex(0)->getName());
    }
}

void MainWindow::open()
{
    if(!mA661Manager)return;
    if(!m_treeModel)return;
    if(!m_propertyController)return;

    if (activeMdiChild()) mdiArea->closeAllSubWindows();
    resetEditor();

    auto fileName = QFileDialog::getOpenFileName(this,  tr("Choose Defination File"), QDir::currentPath() , tr("Xml File (*.xml)"));
    if (!fileName.isEmpty()) {
        auto existing = findMdiChild(fileName);
        if (existing) {
            mdiArea->setActiveSubWindow(existing);
            return;
        }

        if (openFile(fileName))
            statusBar()->showMessage(tr("File loaded"), 2000);
    }
}

bool MainWindow::openFile(const QString &fileName)
{

    auto child = createMdiChild();
    child->scale(1 / 1.6, 1 / 1.6);

    const bool succeeded = child->loadXmlFile(fileName);

    if (succeeded)
        child->show();
    else
        child->close();

    /* mDefinition = mA661Manager->getDefinition();

    auto layer = mDefinition->getLayerByIndex(0);
    if(layer)
    {
       auto m_Width  =  layer->getPropertyValueByName("Width").toInt();
       auto m_Height =  layer->getPropertyValueByName("Height").toInt();
       child->setFixedSize(m_Width / 1.6, m_Height / 1.6);
       child->showMaximized();
    }*/

    return succeeded;
}

void MainWindow::saveXml()
{
    if (activeMdiChild() && activeMdiChild()->saveXml())
        statusBar()->showMessage(tr("Xml File saved"), 2000);
}

void MainWindow::saveXmlAs()
{
    if (activeMdiChild() && activeMdiChild()->saveXmlAs())
        statusBar()->showMessage(tr("Xml File saved"), 2000);
}

void MainWindow::createToolBox()
{
    dockToolBox = new QDockWidget("Widget Browser", this);
    dockToolBox->setFeatures(QDockWidget::DockWidgetMovable);

    addDockWidget(Qt::LeftDockWidgetArea, dockToolBox);

    m_listView = new QListWidget();
    m_listView->setViewMode(QListView::ListMode);
    m_listView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_listView->setDragEnabled(false);
    m_listView->viewport()->setAcceptDrops(false);
    m_listView->setDropIndicatorShown(false);

    toolBox = new QToolBox(dockToolBox);
    toolBox->setSizePolicy(QSizePolicy(QSizePolicy::Maximum, QSizePolicy::Ignored));
    toolBox->addItem(m_listView,tr("Arinc661 Widgets"));
    dockToolBox->setWidget(toolBox);

    addArincWidgets();

    QObject::connect(m_listView, &QListWidget::itemSelectionChanged, this, &MainWindow::selectionToolChanged);

}

bool MainWindow::addArincWidgets()
{
    QString fileName = QString(":/template/arincWidgets.xml");

    if(fileName.isEmpty())
        return false;

    QFile file(fileName);
    QDomDocument doc("widgets");
    if (!file.open(QIODevice::ReadOnly))
        return false;
    if (!doc.setContent(&file)) {
        file.close();
        return false;
    }
    file.close();

    m_listView->setStyleSheet(tr("QListView {background-color :#e6e6e6; color : black; font: 8pt}"));

    auto user = new QListWidgetItem();
    auto graphic = new QListWidgetItem();
    auto container = new QListWidgetItem();
    auto interactive = new QListWidgetItem();
    auto map = new QListWidgetItem();
    auto misc = new QListWidgetItem();

    QFont font;
    font.setStyleHint(QFont::Serif);
    font.setPointSize(12);

    user->setText("Available Widgets");
    user->setFlags(container->flags() & ~Qt::ItemIsSelectable);
    user->setFont(font);
    user->setForeground(Qt::darkCyan);
    m_listView->addItem(user);
    addItemToTree(doc, QString("user"));
    addActiveItemsToTree();

    container->setText("Container");
    container->setFlags(container->flags() & ~Qt::ItemIsSelectable);
    container->setFont(font);
    container->setForeground(Qt::darkCyan);
    m_listView->addItem(container);
    addItemToTree(doc, QString("container"));

    graphic->setText("Graphic");
    graphic->setFlags(graphic->flags() & ~Qt::ItemIsSelectable);
    graphic->setFont(font);
    graphic->setForeground(Qt::darkCyan);
    m_listView->addItem(graphic);
    addItemToTree(doc, QString("graphic"));

    interactive->setText("Interactive");
    interactive->setFlags(interactive->flags() & ~Qt::ItemIsSelectable);
    interactive->setFont(font);
    interactive->setForeground(Qt::darkCyan);
    m_listView->addItem(interactive);
    addItemToTree(doc, QString("interactive"));

    map->setText("Map");
    map->setFlags(interactive->flags() & ~Qt::ItemIsSelectable);
    map->setFont(font);
    map->setForeground(Qt::darkCyan);
    m_listView->addItem(map);
    addItemToTree(doc, QString("map"));

    misc->setText("Misc");
    misc->setFlags(interactive->flags() & ~Qt::ItemIsSelectable);
    misc->setFont(font);
    misc->setForeground(Qt::darkCyan);
    m_listView->addItem(misc);
    addItemToTree(doc, QString("misc"));

    QCoreApplication::processEvents();

    return true;
}

void MainWindow::addItemToTree(const QDomDocument &doc, const QString &type)
{
    auto nodes = doc.elementsByTagName("widget");
    for (int i=0; i<nodes.length(); ++i)
    {
        auto element = nodes.at(i).toElement();
        if(element.nodeName() == QString("widget"))
        {
            if(element.attribute("cat") == type)
            {
                auto item = new QListWidgetItem();
                item->setText( element.attribute("arincID"));
                item->setIcon( QIcon(":/icons/arinc.png"));
                item->setFlags(item->flags() & ~Qt::ItemIsDragEnabled);
                m_listView->addItem(item);
            }
        }
    }
}

void MainWindow::addActiveItemsToTree()
{
    QListWidgetItem *item = new QListWidgetItem();
    item->setText( "A661_PANEL");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_PUSH_BUTTON");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_TOGGLE_BUTTON");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_LABEL");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_EDIT_BOX_TEXT");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_COMBO_BOX");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_SCROLL_LIST");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_CHECK_BUTTON");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_GP_ARC_CIRCLE");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_GP_RECTANGLE");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_GP_TRIANGLE");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_GP_LINE");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);

    item = new QListWidgetItem();
    item->setText( "A661_MAPHORZ");
    item->setIcon( QIcon(":/icons/arinc.png"));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    m_listView->addItem(item);
}


QListWidgetItem* MainWindow::current_widget()
{
    QList<QListWidgetItem*> l = m_listView->selectedItems();
    if ( ! l.empty())
    {
        return l.at(0);
    }
    return nullptr;
}

DrawView *MainWindow::activeMdiChild()
{
    if (QMdiSubWindow *activeSubWindow = mdiArea->activeSubWindow())
        return qobject_cast<DrawView *>(activeSubWindow->widget());
    return nullptr;
}

QMdiSubWindow *MainWindow::findMdiChild(const QString &fileName)
{
    auto canonicalFilePath = QFileInfo(fileName).canonicalFilePath();

    for(auto &window: mdiArea->subWindowList())
    {
        auto mdiChild = qobject_cast<DrawView *>(window->widget());
        if (mdiChild->currentFile() == canonicalFilePath)
            return window;
    }
    return nullptr;
}

void MainWindow::createTreeView()
{
    dockTreeView = new QDockWidget("Object Tree",this);
    dockTreeView->setFeatures(QDockWidget::DockWidgetMovable);

    addDockWidget(Qt::LeftDockWidgetArea, dockTreeView);

    m_treeView = BTreeView::getInstance();
    m_treeView->setModel(m_treeModel);

    QObject::connect(m_treeView, &BTreeView::clicked, this, &MainWindow::treeClicked);
    dockTreeView->setWidget(m_treeView);
}

void MainWindow::treeClicked(const QModelIndex &index)
{
    auto item = m_treeModel->itemFromIndex(index);
    auto name = m_treeModel->data(item->index()).toString();
    auto gItem = m_treeModel->getGraphicItem(name);

    if(index == m_treeModel->index(0,0))
    {
        auto layer = mDefinition->getLayerByIndex(0);
        if(layer)
        {
            m_propertyController->setLayerProperty(layer);
        }
        return;
    }

    if(item != nullptr && !triggerScene)
    {
        auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
        if(scene)
            scene->clearSelection();

        if(gItem)
            gItem->setSelected(true);
    }
    triggerScene = false;
}

void MainWindow::createActions()
{
    newAct = new QAction(tr("&New"), this);
    newAct->setShortcuts(QKeySequence::New);
    newAct->setStatusTip(tr("Create a new file"));
    QObject::connect(newAct, &QAction::triggered, this, &MainWindow::newFile);

    openAct = new QAction(tr("&Open..."), this);
    openAct->setShortcuts(QKeySequence::Open);
    openAct->setStatusTip(tr("Open an existing file"));
    QObject::connect(openAct, &QAction::triggered, this, &MainWindow::open);

    saveAct = new QAction(tr("&Save"), this);
    saveAct->setShortcuts(QKeySequence::Save);
    saveAct->setStatusTip(tr("Save the document to disk"));
    QObject::connect(saveAct, &QAction::triggered, this, &MainWindow::saveXml);

    saveAsAct = new QAction(tr("&SaveAs"), this);
    saveAsAct->setShortcuts(QKeySequence::SaveAs);
    saveAsAct->setStatusTip(tr("Save as the document to disk"));
    QObject::connect(saveAsAct, &QAction::triggered, this, &MainWindow::saveXmlAs);

    exitAct = new QAction(tr("E&xit"), this);
    exitAct->setShortcuts(QKeySequence::Quit);
    exitAct->setStatusTip(tr("Exit the application"));
    QObject::connect(exitAct, &QAction::triggered, this, &MainWindow::exitApp);

    closeAct = new QAction(tr("Cl&ose"), this);
    closeAct->setStatusTip(tr("Close the active window"));
    QObject::connect(closeAct, &QAction::triggered, mdiArea, &QMdiArea::closeActiveSubWindow);

    tileAct = new QAction(tr("&Tile"), this);
    tileAct->setStatusTip(tr("Tile the windows"));
    QObject::connect(tileAct, &QAction::triggered, mdiArea, &QMdiArea::tileSubWindows);

    cascadeAct = new QAction(tr("&Cascade"), this);
    cascadeAct->setStatusTip(tr("Cascade the windows"));
    QObject::connect(cascadeAct, &QAction::triggered, mdiArea, &QMdiArea::cascadeSubWindows);

    separatorAct = new QAction(this);
    separatorAct->setSeparator(true);

    aboutQtAct = new QAction(tr("About &Qt"), this);
    aboutQtAct->setStatusTip(tr("Show the Qt library's About box"));
    QObject::connect(aboutQtAct, &QAction::triggered, this, &MainWindow::aboutApp);

    // create align actions
    rightAct   = new QAction(QIcon(":/icons/align_right.png"),tr("right"),this);
    leftAct    = new QAction(QIcon(":/icons/align_left.png"),tr("left"),this);
    vCenterAct = new QAction(QIcon(":/icons/align_vcenter.png"),tr("vcenter"),this);
    hCenterAct = new QAction(QIcon(":/icons/align_hcenter.png"),tr("hcenter"),this);
    upAct      = new QAction(QIcon(":/icons/align_top.png"),tr("top"),this);
    downAct    = new QAction(QIcon(":/icons/align_bottom.png"),tr("bottom"),this);
    horzAct    = new QAction(QIcon(":/icons/align_horzeven.png"),tr("Horizontal"),this);
    vertAct    = new QAction(QIcon(":/icons/align_verteven.png"),tr("vertical"),this);
    heightAct  = new QAction(QIcon(":/icons/align_height.png"),tr("height"),this);
    widthAct   = new QAction(QIcon(":/icons/align_width.png"),tr("width"),this);
    allAct     = new QAction(QIcon(":/icons/align_all.png"),tr("width and height"),this);

    bringToFrontAct = new QAction(QIcon(":/icons/bringtofront.png"),tr("bring to front"),this);
    sendToBackAct   = new QAction(QIcon(":/icons/sendtoback.png"),tr("send to back"),this);
    groupAct        = new QAction(QIcon(":/icons/group.png"),tr("group"),this);
    unGroupAct      = new QAction(QIcon(":/icons/ungroup.png"),tr("ungroup"),this);

    QObject::connect(bringToFrontAct,&QAction::triggered,this, &MainWindow::on_actionBringToFront_triggered);
    QObject::connect(sendToBackAct,&QAction::triggered,this, &MainWindow::on_actionSendToBack_triggered);
    connect(rightAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(leftAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(vCenterAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(hCenterAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(upAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(downAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));

    connect(horzAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(vertAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(heightAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(widthAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));
    connect(allAct,SIGNAL(triggered()),this,SLOT(on_aglin_triggered()));


    QObject::connect(groupAct,&QAction::triggered,this, &MainWindow::on_group_triggered);
    QObject::connect(unGroupAct,&QAction::triggered,this, &MainWindow::on_unGroup_triggered);

    //create draw actions
    selectAct = new QAction(QIcon(":/icons/arrow.png"),tr("select tool"),this);
    selectAct->setCheckable(true);

    rotateAct = new QAction(QIcon(":/icons/rotate.png"),tr("rotate tool"),this);
    rotateAct->setCheckable(true);

    drawActionGroup = new QActionGroup(this);
    drawActionGroup->addAction(selectAct);
    drawActionGroup->addAction(rotateAct);
    selectAct->setChecked(true);

    QObject::connect(selectAct,&QAction::triggered,this,&MainWindow::addShape);
    QObject::connect(rotateAct,&QAction::triggered,this,&MainWindow::addShape);

    deleteAct = new QAction(tr("&Delete"), this);
    deleteAct->setShortcut(QKeySequence::Delete);

    undoAct = undoStack->createUndoAction(this,tr("undo"));
    undoAct->setIcon(QIcon(":/icons/undo.png"));
    undoAct->setShortcuts(QKeySequence::Undo);

    redoAct = undoStack->createRedoAction(this,tr("redo"));
    redoAct->setIcon(QIcon(":/icons/redo.png"));
    redoAct->setShortcuts(QKeySequence::Redo);

    zoomInAct = new QAction(QIcon(":/icons/zoomin.png"),tr("zoomIn"),this);
    zoomOutAct = new QAction(QIcon(":/icons/zoomout.png"),tr("zoomOut"),this);

    copyAct = new QAction(QIcon(":/icons/copy.png"),tr("copy"),this);
    copyAct->setShortcut(QKeySequence::Copy);

    pasteAct = new QAction(QIcon(":/icons/paste.png"),tr("paste"),this);
    pasteAct->setShortcut(QKeySequence::Paste);
    pasteAct->setEnabled(false);

    QObject::connect(copyAct,&QAction::triggered,this, &MainWindow::on_copy);
    QObject::connect(pasteAct,&QAction::triggered,this, &MainWindow::on_paste);

    QObject::connect(zoomInAct , &QAction::triggered,this, &MainWindow::zoomIn);
    QObject::connect(zoomOutAct , &QAction::triggered,this, &MainWindow::zoomOut);
    QObject::connect(deleteAct, &QAction::triggered, this, &MainWindow::itemDeleted);

    openServer = new QAction(tr("&Create Server"),this);
    QObject::connect(openServer,&QAction::triggered,this, &MainWindow::on_open_server_triggered);

    openClient = new QAction(tr("&Open Client"),this);
    QObject::connect(openClient,&QAction::triggered,this, &MainWindow::on_open_client_triggered);
    openClient->setEnabled(false);
}

void MainWindow::createMenus()
{
    auto fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(newAct);
    fileMenu->addAction(openAct);
    fileMenu->addAction(saveAct);
    fileMenu->addAction(saveAsAct);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAct);

    auto editMenu = menuBar()->addMenu(tr("&Edit"));
    editMenu->addAction(undoAct);
    editMenu->addAction(redoAct);
    editMenu->addAction(copyAct);
    editMenu->addAction(pasteAct);
    editMenu->addAction(deleteAct);

    auto viewMenu = menuBar()->addMenu(tr("&View"));
    viewMenu->addAction(zoomInAct);
    viewMenu->addAction(zoomOutAct);

    auto testMenu = menuBar()->addMenu(tr("&Runtime"));
    testMenu->addAction(openServer);
    testMenu->addAction(openClient);

    auto toolMenu = menuBar()->addMenu(tr("&Tools"));
    auto shapeTool = new QMenu("&Shape");
    shapeTool->addAction(selectAct);
    shapeTool->addAction(rotateAct);
    toolMenu->addMenu(shapeTool);

    auto alignMenu = new QMenu("Align");
    alignMenu->addAction(rightAct);
    alignMenu->addAction(leftAct);
    alignMenu->addAction(hCenterAct);
    alignMenu->addAction(vCenterAct);
    alignMenu->addAction(upAct);
    alignMenu->addAction(downAct);
    alignMenu->addAction(horzAct);
    alignMenu->addAction(vertAct);
    alignMenu->addAction(heightAct);
    alignMenu->addAction(widthAct);
    alignMenu->addAction(allAct);
    toolMenu->addMenu(alignMenu);

    windowMenu = menuBar()->addMenu(tr("&Window"));
    updateWindowMenu();
    QObject::connect(windowMenu, &QMenu::aboutToShow, this, &MainWindow::updateWindowMenu);

    menuBar()->addSeparator();

    auto helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(aboutQtAct);

}

void MainWindow::createToolbars()
{
    // create edit toolbar
    editToolBar = addToolBar(tr("edit"));
    editToolBar->setIconSize(QSize(24,24));
    editToolBar->addAction(copyAct);
    editToolBar->addAction(pasteAct);

    editToolBar->addAction(undoAct);
    editToolBar->addAction(redoAct);

    editToolBar->addAction(zoomInAct);
    editToolBar->addAction(zoomOutAct);

    // create draw toolbar
    drawToolBar = addToolBar(tr("drawing"));
    drawToolBar->setIconSize(QSize(24,24));
    drawToolBar->addAction(selectAct);
    drawToolBar->addAction(rotateAct);

    // create align toolbar
    alignToolBar = addToolBar(tr("align"));
    alignToolBar->setIconSize(QSize(24,24));
    alignToolBar->addAction(upAct);
    alignToolBar->addAction(downAct);
    alignToolBar->addAction(rightAct);
    alignToolBar->addAction(leftAct);
    alignToolBar->addAction(vCenterAct);
    alignToolBar->addAction(hCenterAct);

    alignToolBar->addAction(horzAct);
    alignToolBar->addAction(vertAct);
    alignToolBar->addAction(heightAct);
    alignToolBar->addAction(widthAct);
    alignToolBar->addAction(allAct);

    alignToolBar->addAction(bringToFrontAct);
    alignToolBar->addAction(sendToBackAct);
    alignToolBar->addAction(groupAct);
    alignToolBar->addAction(unGroupAct);
}

void MainWindow::createPropertyController()
{
    dockProperty = new QDockWidget("Property Window",this);
    dockProperty->setFeatures(QDockWidget::DockWidgetMovable);
    dockProperty->setStyleSheet(tr("QListView {background-color :#e6e6e6; color : black; font: 8pt}"));
    addDockWidget(Qt::RightDockWidgetArea, dockProperty);

    dockProperty->setWidget(m_propertyController);
}

void MainWindow::updateMenus()
{

    bool hasMdiChild = (activeMdiChild() != nullptr);
    saveAct->setEnabled(hasMdiChild);
    saveAsAct->setEnabled(hasMdiChild);
    closeAct->setEnabled(hasMdiChild);
    tileAct->setEnabled(hasMdiChild);
    cascadeAct->setEnabled(hasMdiChild);
    separatorAct->setVisible(hasMdiChild);

    bool hasSelection = (activeMdiChild() &&
                         activeMdiChild()->scene()->selectedItems().count()>0);

    copyAct->setEnabled(hasSelection);

    for(auto &window: mdiArea->subWindowList())
    {
        auto mdiChild = qobject_cast<DrawView *>(window->widget());
        if (mdiChild)
        {
            auto scene =dynamic_cast<DrawScene*>(activeMdiChild()->scene());
            if(scene)
                scene->updateRelations();
        }
    }

    if (!hasMdiChild){
        resetEditor();
    }
}

void MainWindow::updateWindowMenu()
{
    windowMenu->clear();
    windowMenu->addAction(closeAct);
    windowMenu->addSeparator();
    windowMenu->addAction(tileAct);
    windowMenu->addAction(cascadeAct);
    windowMenu->addSeparator();
    windowMenu->addAction(separatorAct);

    QList<QMdiSubWindow *> windows = mdiArea->subWindowList();
    separatorAct->setVisible(!windows.isEmpty());

    for (int i = 0; i < windows.size(); ++i) {
        auto child = qobject_cast<DrawView *>(windows.at(i)->widget());

        QString text;
        if (i < 9) {
            text = tr("&%1 %2").arg(i + 1)
                    .arg(child->userFriendlyCurrentFile());
        } else {
            text = tr("%1 %2").arg(i + 1)
                    .arg(child->userFriendlyCurrentFile());
        }
        auto action  = windowMenu->addAction(text);
        action->setCheckable(true);
        action ->setChecked(child == activeMdiChild());
        connect(action, SIGNAL(triggered()), windowMapper, SLOT(map()));
        windowMapper->setMapping(action, windows.at(i));
    }
}

void MainWindow::exitApp()
{
    QApplication::closeAllWindows();
}

void MainWindow::aboutApp()
{
    QApplication::aboutQt();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    mdiArea->closeAllSubWindows();
}

DrawView *MainWindow::createMdiChild()
{
    auto scene = new DrawScene(this);

    QRect screenSize = QGuiApplication::primaryScreen()->availableGeometry();

    auto rc = QRectF(0 , 0 , static_cast<int>(screenSize.width()), static_cast<int>(screenSize.height()));

    scene->setSceneRect(rc);

    QObject::connect(scene, &DrawScene::selectionChanged, this, &MainWindow::itemSelected);
    QObject::connect(scene, &DrawScene::itemAdded, this, &MainWindow::itemAdded);
    QObject::connect(scene, &DrawScene::itemMoved, this, &MainWindow::itemMoved);
    QObject::connect(scene, &DrawScene::itemRotate, this, &MainWindow::itemRotate);
    QObject::connect(scene, &DrawScene::itemResize, this, &MainWindow::itemResize);
    QObject::connect(scene, &DrawScene::itemControl, this, &MainWindow::itemControl);
    QObject::connect(scene, &DrawScene::itemUpdated, this, &MainWindow::updateItem);
    QObject::connect(scene, &DrawScene::updateScene, this, &MainWindow::sceneUpdated);

    auto view = new DrawView(scene, false);
    scene->setView(view);
    QObject::connect(view, &DrawView::positionChanged, this, &MainWindow::positionChanged);

    view->installEventFilter(this);
    scene->setBackgroundBrush(Qt::darkGray);

    m_treeModel->setScene(scene);
    mdiArea->addSubWindow(view);
    return view;
}

void MainWindow::addShape()
{
    if ( sender() == selectAct )
        DrawTool::c_drawShape = selection;
    else if (sender() == rotateAct )
        DrawTool::c_drawShape = rotation;

    if ( sender() != selectAct && sender() != rotateAct ){
        activeMdiChild()->scene()->clearSelection();
    }
}

void MainWindow::updateActions()
{    
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());

    if(!scene)return;

    selectAct->setEnabled(scene);
    rotateAct->setEnabled(scene);

    zoomInAct->setEnabled(scene);
    zoomOutAct->setEnabled(scene);

    selectAct->setChecked(DrawTool::c_drawShape == selection);
    rotateAct->setChecked(DrawTool::c_drawShape == rotation);

    undoAct->setEnabled(undoStack->canUndo());
    redoAct->setEnabled(undoStack->canRedo());

    bringToFrontAct->setEnabled(scene && scene->selectedItems().count() > 0);
    sendToBackAct->setEnabled(scene && scene->selectedItems().count() > 0);
    groupAct->setEnabled( scene && scene->selectedItems().count() > 0);

    copyAct->setEnabled(scene && scene->selectedItems().count() > 0);
}

void MainWindow::sceneUpdated()
{
    expandTree(m_treeModel->index(0,0), true);
   // A661::Managers::A661Manager::getInstance()->printDefinationTree();
}

void MainWindow::expandTree(const QModelIndex &parentIndex, bool expand)
{
    m_treeView->setExpanded(parentIndex, expand);
    for (qint32 rowNum = 0; rowNum < m_treeModel->rowCount(parentIndex); ++rowNum)
    {
        QModelIndex childIndex = m_treeModel->index(rowNum, 0, parentIndex);
        m_treeView->setExpanded(childIndex, expand);
        expandTree(childIndex, true);
    }
}

void MainWindow::selectionToolChanged()
{
    if (!activeMdiChild()) return ;

    if ( sender() != selectAct && sender() != rotateAct ){
        activeMdiChild()->scene()->clearSelection();
        DrawTool::c_drawShape = selection;
    }

    if(current_widget() != nullptr)
    {
        DrawTool::c_drawShape = bwidget;
        auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(current_widget()->text());
        bool ok;
        int typeId = dataTypes->getHexId().toInt(&ok, 16);
        if (ok)
        {
            mA661Manager->setCurrentWidget(nullptr);

            WidgetDefinition *currentWidget = new WidgetDefinition();

            currentWidget->setType(dataTypes->getArincId());
            currentWidget->setTypeId(typeId);
            currentWidget->setName(current_widget()->text());
            auto cat = dataTypes->getCat();
            if(cat == A661_Container_TEXT)
                currentWidget->setIsContainer(true);

            mA661Manager->setCurrentWidget(currentWidget);
        }
    }
}

void MainWindow::itemAdded(QGraphicsItem *item)
{   
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());

    m_listView->clearSelection();

    activeMdiChild()->setModified(true);

    auto gItem = dynamic_cast<GraphicsItem*>(item);
    if(gItem)
    {
        auto widget = gItem->getWidget();
        if(widget)
        {
            auto trueVal = A661_TRUE_TEXT;
            mA661Manager->updateProperty(widget, A661_Enable_TEXT, trueVal);
            mA661Manager->updateProperty(widget, A661_Visible_TEXT, trueVal);
        }

        scene->updateRelations();
        updateItem(gItem, false);
    }

    QUndoCommand *addCommand = new AddShapeCommand(item, scene);
    undoStack->push(addCommand);
}

void MainWindow::itemDeleted()
{
    if (!activeMdiChild()) return ;

    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    activeMdiChild()->setModified(true);
    scene->updateRelations();

    QUndoCommand *deleteCommand = new RemoveShapeCommand(scene);
    undoStack->push(deleteCommand);
}

void MainWindow::itemSelected()
{    
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());

    if ( scene->selectedItems().count() > 0
         && scene->selectedItems().first()->isSelected())
    {
        auto gItem = dynamic_cast<GraphicsItem*>(scene->selectedItems().first());
        if(gItem)
        {
            mA661Manager->setCurrentWidget(gItem->getWidget());
            m_propertyController->setCurrentGraphicItem(gItem);
            updateItem(gItem, false);
        }
    }
}

void MainWindow::itemMoved(QGraphicsItem *item, const QPointF &oldPosition, const bool& fromProperty)
{
    Q_UNUSED(oldPosition);

    if (!activeMdiChild()) return ;

    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    activeMdiChild()->setModified(true);

    if(!item)return;
    auto gItem = dynamic_cast<GraphicsItem*>(item);
    if(gItem)
    {
        scene->updateRelations();
        updateItem(gItem, fromProperty);
    }

    if (item )
    {
        QUndoCommand *moveCommand = new MoveShapeCommand(item, oldPosition);
        undoStack->push(moveCommand);
    }
    else
    {
        QUndoCommand *moveCommand = new MoveShapeCommand(scene, oldPosition);
        undoStack->push(moveCommand);
    }
}

void MainWindow::itemRotate(QGraphicsItem *item, const qreal oldAngle, bool fromProperty)
{
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    activeMdiChild()->setModified(true);

    if(!item)return;
    auto gItem = dynamic_cast<GraphicsItem*>(item);
    if(gItem)
    {
        scene->updateRelations();
        updateItem(gItem, fromProperty);
    }

    QUndoCommand *rotateCommand = new RotateShapeCommand(item , oldAngle);
    undoStack->push(rotateCommand);
}

void MainWindow::itemResize(QGraphicsItem *item, int handle, const QPointF& scale, bool fromProperty)
{
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    activeMdiChild()->setModified(true);

    if(!item)return;
    auto gItem = dynamic_cast<GraphicsItem*>(item);
    if(gItem)
    {
        scene->updateRelations();
        updateItem(gItem, fromProperty);        
    }

    QUndoCommand *resizeCommand = new ResizeShapeCommand(item ,handle, scale );
    undoStack->push(resizeCommand);
}

void MainWindow::itemControl(QGraphicsItem *item, int handle, const QPointF & newPos ,const QPointF &lastPos_)
{   

    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    activeMdiChild()->setModified(true);

    if(!item)return;
    auto gItem = dynamic_cast<GraphicsItem*>(item);
    if(gItem)
    {
        scene->updateRelations();
        updateItem(gItem, false);        
    }

    QUndoCommand *controlCommand = new ControlShapeCommand(item ,handle, newPos, lastPos_ );
    undoStack->push(controlCommand);
}

void MainWindow::updateItem(GraphicsItem* item, bool fromProperty)
{  
    auto widget = item->getWidget();
    if(!widget)return;

    //printWidgetTree();

    int type = widget->getTypeId();

    auto rx = QString::number(static_cast<int>(item->width()));
    auto ry = QString::number(static_cast<int>(item->height()));
    auto x = QString::number(static_cast<int>(item->pos().x() - rx.toInt() / 2.0));
    auto y = QString::number(static_cast<int>(item->pos().y() - ry.toInt() / 2.0));
    auto rotation = QString::number(-1 * item->rotation(), 'f', 1);

    if(item->parentItem())
    {
        auto prx = static_cast<int>(item->parentItem()->boundingRect().width());
        auto pry = static_cast<int>(item->parentItem()->boundingRect().height());

        x = QString::number(static_cast<int>(x.toInt() + prx/2));
        y = QString::number(static_cast<int>(y.toInt() + pry/2));
    }

    mA661Manager->updateProperty(widget, A661_SizeX_TEXT, rx);
    mA661Manager->updateProperty(widget, A661_SizeY_TEXT, ry);
    mA661Manager->updateProperty(widget, A661_PosX_TEXT,x);
    mA661Manager->updateProperty(widget, A661_PosY_TEXT, y);
    mA661Manager->updateProperty(widget, A661_RotationAngle_TEXT, rotation);
    mA661Manager->updateProperty(widget, A661_SelectingAreaWidth_TEXT, rx);
    mA661Manager->updateProperty(widget, A661_SelectingAreaHeight_TEXT, ry);

    if(type == static_cast<int>(A661Constant16Bit::A661_GP_LINE))
    {
        auto mPoints = qgraphicsitem_cast<BGraphicsLineItem *>(item)->points();
        if(mPoints.size() > 1)
        {
            mA661Manager->updateProperty(widget, A661_PosXStart_TEXT, QString::number(static_cast<int>(x.toInt() + mPoints.at(0).x() + rx.toInt()/2.0)));
            mA661Manager->updateProperty(widget, A661_PosYStart_TEXT, QString::number(static_cast<int>(y.toInt() + mPoints.at(0).y() + ry.toInt()/2.0)));
            mA661Manager->updateProperty(widget, A661_PosXEnd_TEXT, QString::number(static_cast<int>(x.toInt() + mPoints.at(1).x() + rx.toInt()/2.0)));
            mA661Manager->updateProperty(widget, A661_PosYEnd_TEXT, QString::number(static_cast<int>(y.toInt() + mPoints.at(1).y() + ry.toInt()/2.0)));
        }
    }
    else if(type == static_cast<int>(A661Constant16Bit::A661_GP_TRIANGLE))
    {
        mA661Manager->updateProperty(widget, A661_PosX_TEXT,  QString::number(static_cast<int>(x.toInt() + rx.toInt()/2.0)));
        mA661Manager->updateProperty(widget, A661_PosY_TEXT,  QString::number(y.toInt() + ry.toInt()));
        mA661Manager->updateProperty(widget, A661_PosX2_TEXT, QString::number(x.toInt()));
        mA661Manager->updateProperty(widget, A661_PosY2_TEXT, QString::number(y.toInt()));
        mA661Manager->updateProperty(widget, A661_PosX3_TEXT, QString::number(x.toInt() + rx.toInt()));
        mA661Manager->updateProperty(widget, A661_PosY3_TEXT, QString::number(y.toInt()));
    }
    else if(type == static_cast<int>(A661Constant16Bit::A661_GP_ARC_CIRCLE))
    {
        auto radius_ = QString::number(static_cast<int>(rx.toInt() / 2));
        auto cx = QString::number(x.toInt() + static_cast<int>(rx.toInt() / 2));
        auto cy = QString::number(y.toInt() + static_cast<int>(rx.toInt() / 2));

        mA661Manager->updateProperty(widget, A661_Radius_TEXT, radius_);
        mA661Manager->updateProperty(widget, A661_PosX_TEXT,   cx);
        mA661Manager->updateProperty(widget, A661_PosY_TEXT,   cy);
    }

    if(!fromProperty)
    {
        m_propertyController->setProperty(widget);
    }
}

void MainWindow::on_actionBringToFront_triggered()
{
    if (!activeMdiChild()) return ;

    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());

    if(!scene)return;

    if (scene->selectedItems().isEmpty())
        return;

    activeMdiChild()->setModified(true);

    auto selectedItems = scene->selectedItems();
    for(auto &sgItem : selectedItems)
    {
        auto overlapItems = sgItem->collidingItems();
        qreal zValue_ = 0;
        for(auto &item: overlapItems)
        {
            if(item->type() == GraphicsItem::Type)
            {
                auto gItem = dynamic_cast<GraphicsItem*>(item);
                if(gItem)
                {
                    if(gItem->proxy())
                        zValue_ = gItem->proxy()->zValue() + 0.1;
                    else
                        zValue_ = gItem->zValue() + 0.1;
                }
            }
        }

        auto gSelected= dynamic_cast<GraphicsItem*>(sgItem);
        if(!gSelected)return;

        gSelected->setProxyZValue(zValue_);
        gSelected->updateCoordinate();
    }

}
void MainWindow::on_actionSendToBack_triggered()
{
    if (!activeMdiChild()) return ;

    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    if(!scene)return;

    if (scene->selectedItems().isEmpty())
        return;

    activeMdiChild()->setModified(true);

    auto selectedItems = scene->selectedItems();
    for(auto &sgItem : selectedItems)
    {
        auto overlapItems = sgItem->collidingItems();
        qreal zValue_ = 0;
        for(auto &item: overlapItems)
        {
            if(item->type() == GraphicsItem::Type)
            {
                auto gItem = dynamic_cast<GraphicsItem*>(item);
                if(gItem)
                {
                    if(gItem->proxy())
                        zValue_ = gItem->proxy()->zValue() - 0.1;
                    else
                        zValue_ = gItem->zValue() - 0.1;
                }
            }
        }

        auto gSelected= dynamic_cast<GraphicsItem*>(sgItem);
        if(!gSelected)return;

        gSelected->setProxyZValue(zValue_);
        gSelected->updateCoordinate();
    }
}

void MainWindow::on_aglin_triggered()
{
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    if(!scene)return;

    activeMdiChild()->setModified(true);

    if ( sender() == rightAct ){
        scene->align(RIGHT_ALIGN);
    }else if ( sender() == leftAct){
        scene->align(LEFT_ALIGN);
    }else if ( sender() == upAct ){
        scene->align(UP_ALIGN);
    }else if ( sender() == downAct ){
        scene->align(DOWN_ALIGN);
    }else if ( sender() == vCenterAct ){
        scene->align(VERT_ALIGN);
    }else if ( sender() == hCenterAct){
        scene->align(HORZ_ALIGN);
    }else if ( sender() == heightAct )
        scene->align(HEIGHT_ALIGN);
    else if ( sender()==widthAct )
        scene->align(WIDTH_ALIGN);
    else if ( sender() == horzAct )
        scene->align(HORZEVEN_ALIGN);
    else if ( sender() == vertAct )
        scene->align(VERTEVEN_ALIGN);
    else if ( sender () == allAct )
        scene->align(ALL_ALIGN);
}

void MainWindow::zoomIn()
{
    if (!activeMdiChild()) return ;
    activeMdiChild()->zoomIn();
}

void MainWindow::zoomOut()
{
    if (!activeMdiChild()) return ;
    activeMdiChild()->zoomOut();
}

void MainWindow::on_group_triggered()
{
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());
    if(!scene)return;

    //QGraphicsItemGroup
    QList<QGraphicsItem *> selectedItems = scene->selectedItems();
    // Create a new group at that level
    if ( selectedItems.count() < 1) return;
    GraphicsItemGroup *group = scene->createGroup(selectedItems);
    if ( group ){
        QUndoCommand *groupCommand = new GroupShapeCommand(group,scene);
        undoStack->push(groupCommand);
    }
}

void MainWindow::on_unGroup_triggered()
{
    if (!activeMdiChild()) return ;
    auto scene = activeMdiChild()->scene();
    if(!scene)return;

    QGraphicsItemGroup *group = dynamic_cast<QGraphicsItemGroup*>(scene->selectedItems().first());
    if ( group )
    {
        dynamic_cast<GraphicsItemGroup*>(group)->updateCoordinate();
        QUndoCommand *unGroupCommand = new UnGroupShapeCommand(group,scene);
        undoStack->push(unGroupCommand);
    }
}

void MainWindow::on_copy()
{   
    if (!activeMdiChild()) return ;
    QGraphicsScene * scene = activeMdiChild()->scene();

    ShapeMimeData * data = new ShapeMimeData( scene->selectedItems() );
    QApplication::clipboard()->setMimeData(data);
    pasteAct->setEnabled(true);
}

void MainWindow::on_paste()
{
    if (!activeMdiChild()) return ;
    auto scene = dynamic_cast<DrawScene*>(activeMdiChild()->scene());

    auto mp = const_cast<QMimeData *>(QApplication::clipboard()->mimeData()) ;
    auto data = dynamic_cast<ShapeMimeData*>( mp );
    if ( data ){
        scene->clearSelection();
        for(auto &item: data->items())
        {
            auto sp = dynamic_cast<GraphicsItem*>(item);
            auto copy =  dynamic_cast<GraphicsItem*>(sp->duplicate());
            if ( copy ){
                copy->setSelected(true);
                copy->moveBy(50,50);

                QUndoCommand *addCommand = new AddShapeCommand(copy, scene);
                undoStack->push(addCommand);
                QApplication::clipboard()->clear();
                pasteAct->setEnabled(false);
            }
        }
    }
}

void MainWindow::dataChanged()
{

}

void MainWindow::positionChanged(int x, int y)
{
    QString xy;
    xy.append(QString("x: "));
    xy.append(QString::number(x));
    xy.append(QString("  "));
    xy.append(QString("y: "));
    xy.append(QString::number(y));

    statusBar()->showMessage(xy);
}

void MainWindow::setActiveSubWindow(QWidget *window)
{
    if (!window)
        return;
    mdiArea->setActiveSubWindow(qobject_cast<QMdiSubWindow *>(window));
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    Q_UNUSED(obj);

    if (event->type() == QEvent::Wheel) {
        handleWheel(dynamic_cast<QWheelEvent*> (event));
        // Don't propagate
        event->accept();
        return true;
    }
    return false;
}

void MainWindow::handleWheel(QWheelEvent* scrollevent)
{
    if(scrollevent->delta() > 0)
    {
        zoomIn();
    }
    else
    {
        zoomOut();
    }
}

void MainWindow::resetEditor()
{
    openClient->setEnabled(false);
    openServer->setEnabled(true);

    m_treeView->setEnabled(true);
    m_treeModel->clear();
    m_treeView->setModel(m_treeModel);
    m_treeView->clearSelection();
}


void MainWindow::on_open_server_triggered()
{
    if (activeMdiChild()) mdiArea->closeAllSubWindows();

    openClient->setEnabled(true);

    if(m_ServerInterface)
        delete m_ServerInterface;

    m_ServerInterface = new ServerInterface(this);
    QObject::connect(m_ServerInterface, &ServerInterface::on_close_server, this, &MainWindow::on_close_server_triggered , Qt::UniqueConnection);

    m_ServerInterface->show();
}

void MainWindow::on_open_client_triggered()
{
    if (activeMdiChild()) mdiArea->closeAllSubWindows();

    if(m_ClientInterface)
        delete m_ClientInterface;

    m_ClientInterface = new ClientInterface(this);
    QObject::connect(m_ClientInterface, &ClientInterface::on_close_client, this, &MainWindow::on_close_client_triggered , Qt::UniqueConnection);

    m_ClientInterface->show();
}

void MainWindow::on_close_server_triggered()
{
    openClient->setEnabled(false);
    qDebug() << "on_close_server_triggered";
}

void MainWindow::on_close_client_triggered()
{
    openClient->setEnabled(false);
    qDebug() << "on_close_client_triggered";
}
