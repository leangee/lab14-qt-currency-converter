#include "rateclient.h"
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
RateClient::RateClient(QObject *p):QObject(p){}
QString cachePath(){return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath("rates-cache.json");}
bool RateClient::loadCache(RateData *data,QString *error,bool allowStale)const{RateData d;if(!DataExchange::loadJson(&d,cachePath(),error))return false;const qint64 age=QDateTime::currentSecsSinceEpoch()-d.timestamp;if(age<0||(!allowStale&&age>3600)){if(error)*error=QStringLiteral("Кэш непригоден: возраст %1 секунд (лимит 3600)").arg(age);return false;}*data=d;return true;}
bool RateClient::saveCache(const RateData &d,QString *error)const{QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));return DataExchange::saveJson(d,cachePath(),error);}
RateData RateClient::demo(const QString &base){RateData d;d.base=base;d.timestamp=QDateTime::currentSecsSinceEpoch();const QMap<QString,double> eur{{"EUR",1.0},{"USD",1.08},{"GBP",0.85},{"RUB",98.0},{"JPY",160.0},{"PLN",4.3}};const double divisor=eur.value(base,1.0);for(auto i=eur.cbegin();i!=eur.cend();++i)d.rates.insert(i.key(),i.value()/divisor);if(!d.rates.contains(base))d.rates.insert(base,1.0);return d;}
void RateClient::refresh(const QString &base){if(m_reply){m_reply->abort();m_reply->deleteLater();m_reply=nullptr;}QUrl url(QStringLiteral("https://api.frankfurter.dev/v1/latest"));QUrlQuery q;q.addQueryItem("base",base);url.setQuery(q);QNetworkRequest req(url);req.setHeader(QNetworkRequest::UserAgentHeader,"QtCurrencyLab/1.0");m_reply=m_manager.get(req);emit logLine(QStringLiteral("[HTTP] GET %1").arg(url.toString()));connect(m_reply,&QNetworkReply::finished,this,[this]{auto *r=m_reply;m_reply=nullptr;const auto err=r->error();const QByteArray body=r->readAll();const int code=r->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();r->deleteLater();if(err!=QNetworkReply::NoError||code<200||code>=300){emit failed(QStringLiteral("Ошибка API: %1, HTTP %2").arg(err).arg(code));return;}QJsonParseError pe{};auto doc=QJsonDocument::fromJson(body,&pe);if(pe.error!=QJsonParseError::NoError||!doc.isObject()){emit failed(QStringLiteral("Ошибка JSON: %1").arg(pe.errorString()));return;}auto o=doc.object();RateData d;d.base=o.value("base").toString();d.timestamp=QDateTime::currentSecsSinceEpoch();auto rates=o.value("rates").toObject();for(auto i=rates.begin();i!=rates.end();++i)if(i.value().isDouble()&&i.value().toDouble()>0)d.rates.insert(i.key(),i.value().toDouble());d.rates.insert(d.base,1.0);if(d.base.isEmpty()||d.rates.isEmpty()){emit failed(QStringLiteral("Ответ API не содержит курсов"));return;}QString error;if(!saveCache(d,&error))emit logLine(QStringLiteral("[CACHE] Не удалось сохранить: %1").arg(error));emit ready(d,false);emit logLine(QStringLiteral("[HTTP] HTTP %1, валют: %2").arg(code).arg(d.rates.size()));});}
