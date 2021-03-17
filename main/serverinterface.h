#ifndef SERVERINTERFACE_H
#define SERVERINTERFACE_H

#include <QMainWindow>
#include <QUdpSocket>
#include <QNetworkInterface>
#include "a661_editor/barincconstants.h"
#include "a661_editor/bdrawview.h"
#include "a661_editor/btreeservermodel.h"
#include "a661_manager/Managers/A661Manager.h"
#include "a661_manager/Message/BArincMessage.h"

namespace Ui {
class ServerInterface;
}

class ServerInterface : public QMainWindow
{
    Q_OBJECT

public:
    explicit ServerInterface(QWidget *parent = nullptr);
    virtual ~ServerInterface() override;

    static ServerInterface* getInstance();

    BTreeServerModel *treeModel() const;
    DrawScene *getScene() const;
    A661::Message::BArincMessage *arincMessage{};
    BDrawManager * m_drawManager;

    void initUDP(int);
    void deInitUDP();
    QString getIpAddress();

    void drawLayerItems(BDrawManager *, Layer* );
    void drawWidgetItems(BDrawManager *, WidgetDefinition* );

    void setEnableOutSource(bool);

private:

    DrawView *createView();
    bool loadXmlFile(const QString &);
    void updateOutsource(QByteArray);
    void updateWidgets(QByteArray);
    void updateInstruments();
    void updateItem(WidgetDefinition*);
    void sendEvent(WidgetDefinition*, const QString &, int);
    void sendData(QByteArray &);

    QByteArray m_sendData{};

    A661::Managers::A661Manager *mA661Manager{};
    BTreeServerModel *m_treeModel{};
    A661::Message::ArincMessageParameter arincMessageParameter{};

    int m_Width{0};
    int m_Height{0};

    QUdpSocket m_Socket{};
    QUdpSocket m_cSocket{};

    quint16 serverport_{};
    quint16 clientport_{};

    DrawView *m_view{};
    DrawScene *m_scene{};

    bool enableOutSource{false};

    float alpha{};
    float beta{};
    float roll{};
    float pitch{};
    float yav{};
    float heading{};
    float heading_bug{};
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
    float course{};
    float latitude {};
    float longitude{};

public slots:
    void readData();
    void eventChanged(bool );
    void valueChanged(const QString& );
    void indexChanged(int );


signals:
    void on_close_server();

protected:
    void closeEvent (QCloseEvent *event) override;

private:
    static ServerInterface *theInstance_;
    Ui::ServerInterface *ui;
};

#endif // SERVERINTERFACE_H
