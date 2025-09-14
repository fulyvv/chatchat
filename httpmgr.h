#ifndef HTTPMGR_H
#define HTTPMGR_H
#include "singleton.h"
#include <QString>
#include <QUrl>
#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include <QJsonDocument>

#include "global.h"
// 使用CRTP实现
class HttpMgr : public QObject, public Singleton<HttpMgr>,
                public std::enable_shared_from_this<HttpMgr>
{
    //使用信号和槽
    Q_OBJECT
public:
    ~HttpMgr();
    //发送函数
    void PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod);

private:
    //声明为友元，让基类能够访问构造函数
    friend class Singleton<HttpMgr>;
    HttpMgr();
    QNetworkAccessManager _manager;

private slots:
    void slot_http_finished(ReqId id, QString res, ErrorCode err, Modules mod);

signals:
    void sig_http_finished(ReqId id, QString res, ErrorCode err, Modules mod);//发生http请求完成的信号
    void sig_reg_mod_finished(ReqId id, QString res, ErrorCode err);
};

#endif // HTTPMGR_H
