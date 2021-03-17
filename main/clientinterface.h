#ifndef CLIENTINTERFACE_H
#define CLIENTINTERFACE_H

#include <QMainWindow>
#include <QTextBrowser>
#include <QDockWidget>
#include <QDesktopWidget>
#include <QUdpSocket>
#include <QTime>
#include "a661_editor/btreeservermodel.h"
#include "a661_editor/btreeserverview.h"
#include "a661_editor/bpropertycontroller.h"
#include "a661_manager/Managers/A661Manager.h"
#include "a661_manager/Message/BArincMessage.h"
#include "serverinterface.h"

namespace Ui {
class ClientInterface;
}

class ClientInterface : public QMainWindow
{
    Q_OBJECT

public:
    explicit ClientInterface(QWidget *parent = nullptr);
    virtual ~ClientInterface() override;

private:

    void createWidgets();
    void createTreeView();
    void createPropertyController();
    void initUDP(int);
    void deInitUDP();
    void make_connect();
    void make_disconnect();
    void enableItems();
    void disableItems();    
    void startSim();
    void stopSim();
    void expandTree(const QModelIndex &, bool );

    void sendData(QByteArray &);
    void sendPropertyValue(const QString &, const QString &);
    void sendWidgetData();

    A661::Managers::A661Manager *mA661Manager{};
    ServerInterface *serverInterface{};
    BPropertyController *m_propertyController{};
    BTreeServerView* m_treeView{};
    BTreeServerModel* m_treeModel{};
    A661::Message::ArincMessageParameter arincMessageParameter{};
    A661::Message::BArincMessage *arincMessage{};

    QDockWidget *dockTreeView{};
    QDockWidget *dockProperty{};

    WidgetDefinition* m_Widget{};

    QUdpSocket m_Socket{};
    QUdpSocket m_sendSocket;

    int m_timerId{};
    float m_realTime{};
    QTime m_time{};

    quint16 serverport_{};
    quint16 clientport_{};

    QByteArray m_sendData{};
    QString m_stringInfo{};
    QString m_messageName{};

    QListView *m_ListMessages{};
    QTextBrowser *m_TextLog{};
    QLabel *m_LabelMessages{};
    QLabel *m_LabelMessageHeader{};
    QLabel *m_LabelPort{};
    QPushButton *m_PushSend{};
    QPushButton *m_PushConnect{};
    QPushButton *m_PushSimulator{};
    QPushButton *m_Clear{};
    QCheckBox *m_CheckOutSource{};

private slots:
    void selectionTreeChanged(const QItemSelection& );
    void propertyValueChanged(QtProperty *, const QVariant &);
    void messageChanged(const QItemSelection &, const QItemSelection &);
    void pushConnectClick();
    void pushSendClick();
    void pushSimulatorClick();
    void checkEnableOutsource(bool);
    void clearText();
    void readData();

private:
    float alpha{};
    float beta{};
    float roll{};
    float pitch{};
    float heading{};
    float slipSkid{};
    float turnRate{};
    float devH{};
    float devV{};
    float airspeed{};
    float altitude{};
    float pressure{28.0f};
    float climbRate{};
    float machNo{};
    float adf{};
    float dme{};
    float latitude {};
    float longitude{};

signals:
    void on_close_client();

protected:
    void timerEvent( QTimerEvent * ) override;
    void closeEvent(QCloseEvent*) override;

private:
    Ui::ClientInterface *ui;
};

#endif // CLIENTINTERFACE_H
