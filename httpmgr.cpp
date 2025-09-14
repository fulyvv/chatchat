#include "httpmgr.h"

HttpMgr::~HttpMgr()
{

}

HttpMgr::HttpMgr() {
    connect(this, &HttpMgr::sig_http_finished, this, &HttpMgr::slot_http_finished);
}

void HttpMgr::PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod)
{
    //把待发送的json数据转字节数组
    QByteArray data = QJsonDocument(json).toJson();
    //构造请求
    QNetworkRequest request(url);

    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setHeader(QNetworkRequest::ContentLengthHeader, QByteArray::number(data.length())); //长度是多少
    auto self = shared_from_this();
    QNetworkReply *reply = _manager.post(request, data);
    QObject::connect(reply, &QNetworkReply::finished, [self, reply, req_id, mod](){
        //处理错误情况
        if (reply->error() != QNetworkReply::NoError){
            qDebug() << reply->errorString();
            emit self->sig_http_finished(req_id, "", ErrorCode::ERR_NETWORK, mod);
            reply->deleteLater();
            return;
        }

        //无错误情况
        QString res = reply->readAll();
        emit self->sig_http_finished(req_id, res, ErrorCode::SUCCESS, mod);
        reply->deleteLater();
        return;
    });
}

void HttpMgr::slot_http_finished(ReqId id, QString res, ErrorCode err, Modules mod)
{
    if (mod == Modules::REGISTERMOD){
        //发送信号通知指定模块的http响应结束了
        emit sig_reg_mod_finished(id, res, err);
    }
}
