#ifndef BTREESERVERVIEW_H
#define BTREESERVERVIEW_H

#include <QTreeView>
#include <QDebug>
class QMimeData;

class BTreeServerView :public QTreeView
{
    Q_OBJECT
public:
    BTreeServerView(QWidget *parent = nullptr);
    static BTreeServerView* getInstance();

public slots:
    void dragEnterEvent(QDragEnterEvent *)Q_DECL_OVERRIDE;
    void dragMoveEvent(QDragMoveEvent *)Q_DECL_OVERRIDE;
    void dropEvent(QDropEvent *)Q_DECL_OVERRIDE;

protected:
    void dataChanged(const QModelIndex &, const QModelIndex &,
                     const QVector<int> &roles = QVector<int>()) Q_DECL_OVERRIDE;

private:
    static BTreeServerView *theInstance_;
};

#endif // BTREESERVERVIEW_H
