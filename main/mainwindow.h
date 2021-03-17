#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMdiSubWindow>
#include <QTimer>
#include "a661_editor/bdrawscene.h"
#include "a661_editor/bdrawview.h"
#include "a661_editor/bdrawobj.h"
#include "a661_editor/bcommands.h"
#include "a661_editor/bdrawtool.h"
#include "a661_editor/bpropertycontroller.h"
#include "a661_editor/btreemodel.h"
#include "a661_editor/btreeview.h"
#include "serverinterface.h"
#include "clientinterface.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    bool openFile(const QString &);
    void addItemToTree(const QDomDocument &, const QString &);
    void addActiveItemsToTree();
    bool addArincWidgets();

public slots:

    void newFile();
    void open();
    void saveXml();
    void saveXmlAs();
    void exitApp();
    void aboutApp();
    DrawView *createMdiChild();
    void updateMenus();
    void updateWindowMenu();
    void setActiveSubWindow(QWidget *);
    void addShape();
    void updateActions();

    void itemDeleted();
    void itemSelected();

    void itemMoved(QGraphicsItem *  , const QPointF & ,const bool& );
    void itemAdded(QGraphicsItem *  );
    void itemRotate(QGraphicsItem *  , const qreal ,bool );
    void itemResize(QGraphicsItem *  , int  , const QPointF& ,bool );
    void itemControl(QGraphicsItem *  , int  , const QPointF &  , const QPointF&  );
    void updateItem(GraphicsItem*, bool);
    void expandTree(const QModelIndex &, bool );
    void sceneUpdated();

    void on_actionBringToFront_triggered();
    void on_actionSendToBack_triggered();
    void on_aglin_triggered();    
    void zoomIn();
    void zoomOut();
    void on_group_triggered();
    void on_unGroup_triggered();
    void on_copy();
    void on_paste();   
    void dataChanged();
    void positionChanged(int , int );
    void selectionToolChanged();
    void treeClicked(const QModelIndex &);

    void on_open_server_triggered();
    void on_open_client_triggered();
    void on_close_server_triggered();
    void on_close_client_triggered();

protected:
    void closeEvent(QCloseEvent *) Q_DECL_OVERRIDE;
    bool eventFilter(QObject *, QEvent *) Q_DECL_OVERRIDE ;
    void handleWheel(QWheelEvent*);

private:
    void createActions();
    void createMenus();
    void createToolbars();
    void createPropertyController();
    void createToolBox();
    void createTreeView();       
    void resetEditor();

    ServerInterface *m_ServerInterface {};
    ClientInterface *m_ClientInterface {};

    QModelIndexList c_deleteList{};
    QModelIndexList p_deleteList{};

    DrawView *activeMdiChild();
    QMdiSubWindow *findMdiChild(const QString &);
    QListWidgetItem* current_widget();

    BTreeModel          *m_treeModel{};
    BPropertyController *m_propertyController{};
    A661::Managers::A661Manager *mA661Manager{};
    Definition *mDefinition{};

    BTreeView           *m_treeView{};
    QListWidget         *m_listView{};

    QMenu *windowMenu{};
    QMdiArea *mdiArea;
    QSignalMapper *windowMapper;

    // update ui
    QTimer      m_timer;
    bool triggerScene;
    // toolbox
    QToolBox *toolBox{};
    // edit toolbar;
    QToolBar * editToolBar{};

    // align toolbar
    QToolBar * alignToolBar{};
    QAction  * rightAct{};
    QAction  * leftAct{};
    QAction  * vCenterAct{};
    QAction  * hCenterAct{};
    QAction  * upAct{};
    QAction  * downAct{};
    QAction  * horzAct{};
    QAction  * vertAct{};
    QAction  * heightAct{};
    QAction  * widthAct{};
    QAction  * allAct{};
    QAction  * bringToFrontAct{};
    QAction  * sendToBackAct{};

    QAction * openServer{};
    QAction * openClient{};

    // file
    QAction * newAct{};
    QAction * openAct{};
    QAction * saveAct{};
    QAction * saveAsAct{};
    QAction * exitAct{};

    QAction  * groupAct{};
    QAction  * unGroupAct{};

    // edit action
    QAction  * deleteAct{};
    QAction  * undoAct{};
    QAction  * redoAct{};
    QAction  * copyAct{};
    QAction  * pasteAct{};
    QAction  * zoomInAct{};
    QAction  * zoomOutAct{};

    // drawing toolbar
    QToolBar * drawToolBar{};
    QActionGroup * drawActionGroup{};
    QAction  * selectAct{};
    QAction  * rotateAct{};

    QAction *closeAct{};
    QAction *tileAct{};
    QAction *cascadeAct{};
    QAction *separatorAct{};
    QAction *aboutQtAct{};

    QDockWidget *dockToolBox{};
    QDockWidget *dockTreeView{};

    //property editor
    QDockWidget *dockProperty{};
    QObject *theControlledObject{};

    QDockWidget *dockUndo{};
    QUndoStack *undoStack{};
    QUndoView *undoView{};
    QLabel *m_posInfo{};

    QDockWidget *dockStatus{};
};

#endif // MAINWINDOW_H
