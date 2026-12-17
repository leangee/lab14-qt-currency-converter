#ifndef DATAEXCHANGE_H
#define DATAEXCHANGE_H
#include <QList>
#include <QString>
#include <QMap>
struct RateData { QString base; QMap<QString,double> rates; qint64 timestamp=0; };
namespace DataExchange {
bool saveJson(const RateData &,const QString &,QString *);
bool loadJson(RateData *,const QString &,QString *);
bool saveXml(const RateData &,const QString &,QString *);
bool loadXml(RateData *,const QString &,QString *);
bool saveCsv(const RateData &,const QString &,QString *);
bool loadCsv(RateData *,const QString &,QString *,int *skipped=nullptr);
}
#endif
