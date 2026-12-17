#ifndef RATECLIENT_H
#define RATECLIENT_H
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "dataexchange.h"
class RateClient:public QObject{Q_OBJECT
public:explicit RateClient(QObject *parent=nullptr);void refresh(const QString &base);bool loadCache(RateData *data,QString *error,bool allowStale=false)const;bool saveCache(const RateData &data,QString *error)const;static RateData demo(const QString &base);
signals:void ready(const RateData &data,bool cache);void failed(const QString &message);void logLine(const QString &message);
private:QNetworkAccessManager m_manager;QNetworkReply *m_reply=nullptr;
};
#endif
