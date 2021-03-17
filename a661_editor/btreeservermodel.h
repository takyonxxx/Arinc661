#ifndef BTREESERVERMODEL_H
#define BTREESERVERMODEL_H
#include <QStandardItemModel>
#include <QGraphicsProxyWidget>
#include <QDomDocument>
#include <QFile>
#include "bdrawobj.h"
#include "bgraphicsitem.h"

#include "a661_manager/Managers/A661Manager.h"

class DrawScene;

class BTreeServerModel : public QStandardItemModel {
    Q_OBJECT
public:
    enum Roles {LineStartRole = Qt::UserRole + 1, LineEndRole};    /* Custom roles for data() */
    explicit BTreeServerModel(QObject *parent = nullptr);
    ~BTreeServerModel(){}
    static BTreeServerModel* getInstance();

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

    void setUpdateFinished(bool value);

private:

    Definition *mDefinition{};
    DrawScene * m_scene{};
    bool updateFinished{false};

    void appendWidget(WidgetDefinition*, GraphicsItem*);
    void addRecursively(QGraphicsItem*, QGraphicsItem* , QStandardItem*);

public slots:
    void appendItem(QStandardItem* , QStandardItem* );

private:
    static BTreeServerModel *theInstance_;
};

#endif // BTREESERVERMODEL_H
