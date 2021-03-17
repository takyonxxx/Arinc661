#ifndef BTREEVIEW_H
#define BTREEVIEW_H

#include <QTreeView>
#include <QDebug>
class QMimeData;

class BTreeView :public QTreeView
{
    Q_OBJECT
public:
    BTreeView(QWidget *parent = nullptr);
    static BTreeView* getInstance();

public slots:
    void dragEnterEvent(QDragEnterEvent *)Q_DECL_OVERRIDE;
    void dragMoveEvent(QDragMoveEvent *)Q_DECL_OVERRIDE;
    void dropEvent(QDropEvent *)Q_DECL_OVERRIDE;

protected:
    void dataChanged(const QModelIndex &, const QModelIndex &,
                     const QVector<int> &roles = QVector<int>()) Q_DECL_OVERRIDE;

private:
    static BTreeView *theInstance_;

};

#endif // BTREEVIEW_H
