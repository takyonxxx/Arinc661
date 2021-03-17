#ifndef DRAWVIEW_H
#define DRAWVIEW_H
#include <QGraphicsView>

#include "brulebar.h"
#include "bdrawobj.h"
#include "bdrawscene.h"
#include "btreemodel.h"
#include "bdrawmanager.h"

#include "a661_manager/Managers/A661Manager.h"

class QMouseEvent;

class DrawView : public QGraphicsView
{
    Q_OBJECT
public:
    DrawView(DrawScene *scene, bool hideRuler);
    void zoomIn();
    void zoomOut();

    int newFile();
    bool loadXmlFile(const QString &);
    void drawLayerItems(BDrawManager *, Layer* );
    void drawWidgetItems(BDrawManager *, WidgetDefinition* );
    bool saveXml();   
    bool saveXmlAs();    
    bool saveXmlFile(const QString &);
    QString userFriendlyCurrentFile();

    QString currentFile() { return curFile_; }
    void setModified( bool value ) { isModified_ = value ; }
    bool isModified() const { return isModified_; }

    bool isServer() const;

signals:
    void positionChanged(int  , int  );

protected:
    void closeEvent(QCloseEvent *) Q_DECL_OVERRIDE;

    void mouseMoveEvent(QMouseEvent * ) Q_DECL_OVERRIDE;
    void resizeEvent(QResizeEvent *) Q_DECL_OVERRIDE;
    void scrollContentsBy(int , int ) Q_DECL_OVERRIDE;
    void updateRuler();
    QtRuleBar *m_hruler{};
    QtRuleBar *m_vruler{};
    QtCornerBox * box{};

private:
    bool maybeSave();
    void setCurrentFile(const QString &);
    QString strippedName(const QString &);
    A661::Managers::A661Manager *mA661Manager{};

    BTreeModel *m_treeModel{};
    DrawScene* m_scene{};      
    QString curFile_{};
    bool isUntitled_{};
    bool isModified_{};
    bool isServer_{};
    int currentRow{};
};

#endif // DRAWVIEW_H
