#ifndef TREEMODEL_H
#define TREEMODEL_H

#include <QStandardItemModel>
#include <QGraphicsProxyWidget>
#include <QDomDocument>
#include <QFile>
#include "bdrawobj.h"
#include "bgraphicsitem.h"

#include "a661_manager/Managers/A661Manager.h"

class DrawScene;

class BTreeModel : public QStandardItemModel {
    Q_OBJECT
public:
    enum Roles {LineStartRole = Qt::UserRole + 1, LineEndRole};    /* Custom roles for data() */
    explicit BTreeModel(QObject *parent = nullptr);
    ~BTreeModel(){}
    static BTreeModel* getInstance();

    void getEachChilderen(const QModelIndex& , int , QList<QModelIndex> &, QList<int> &);
    QStandardItem* getItem(const QString &);
    GraphicsItem* getGraphicItem(const QString & );
    void reset();
    QStandardItem* insertRootItem(const QString& );
    QStandardItem* setRootItem(const QDomElement &);
    void removeItem(const QModelIndex &);

    DrawScene *getScene() const;
    void setScene(DrawScene *);
    void updateTree(QList<QGraphicsItem*>);    
    static bool checkWhetherRoot(QGraphicsItem*);
    static bool checkWhetherTraversable(QGraphicsItem*);

    Definition *getDefinition() const;
    void setDefinition(Definition *);

private:

    Definition *mDefinition{};  
    DrawScene * m_scene{};

    void appendWidget(WidgetDefinition*, GraphicsItem*);
    void addRecursively(QGraphicsItem*, QGraphicsItem* , QStandardItem*);

public slots:
    void appendItem(QStandardItem* , QStandardItem* );

private:
    static BTreeModel *theInstance_;
};
//end
#endif // XMLTREEMODEL_H
