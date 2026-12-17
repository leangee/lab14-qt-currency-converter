#include "dataexchange.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QTextStream>
#include <QLocale>
#include <QJsonParseError>
#include <QElapsedTimer>
#include <QLocale>
static void setError(QString *e,const QString &s){if(e)*e=s;}
bool DataExchange::saveJson(const RateData &d,const QString &p,QString *e){
 QJsonObject rates;for(auto i=d.rates.cbegin();i!=d.rates.cend();++i)rates.insert(i.key(),i.value());
 QJsonObject root{{"version",1},{"base",d.base},{"timestamp",double(d.timestamp)},{"rates",rates}};
 QFile f(p);if(!f.open(QIODevice::WriteOnly|QIODevice::Truncate)){setError(e,f.errorString());return false;}f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));return true;
}
bool DataExchange::loadJson(RateData *d,const QString &p,QString *e){
 QFile f(p);if(!f.open(QIODevice::ReadOnly)){setError(e,f.errorString());return false;}QJsonParseError pe{};auto doc=QJsonDocument::fromJson(f.readAll(),&pe);
 if(pe.error!=QJsonParseError::NoError||!doc.isObject()){setError(e,pe.errorString());return false;}auto o=doc.object();if(o.value("version").toInt()!=1||!o.value("rates").isObject()){setError(e,QStringLiteral("Неподдерживаемая структура JSON"));return false;}
 RateData tmp;tmp.base=o.value("base").toString();tmp.timestamp=qint64(o.value("timestamp").toDouble());auto rates=o.value("rates").toObject();for(auto it=rates.begin();it!=rates.end();++it){if(!it.value().isDouble()||it.value().toDouble()<=0){setError(e,QStringLiteral("Некорректный курс %1").arg(it.key()));return false;}tmp.rates.insert(it.key(),it.value().toDouble());}
 if(tmp.base.isEmpty()||tmp.rates.isEmpty()){setError(e,QStringLiteral("Пустые обязательные поля"));return false;}*d=tmp;return true;
}
bool DataExchange::saveXml(const RateData &d,const QString &p,QString *e){
 QFile f(p);if(!f.open(QIODevice::WriteOnly|QIODevice::Truncate)){setError(e,f.errorString());return false;}QXmlStreamWriter x(&f);x.setAutoFormatting(true);x.writeStartDocument();x.writeStartElement("rates");x.writeAttribute("version","1");x.writeAttribute("base",d.base);x.writeAttribute("timestamp",QString::number(d.timestamp));for(auto i=d.rates.cbegin();i!=d.rates.cend();++i){x.writeStartElement("rate");x.writeAttribute("currency",i.key());x.writeCharacters(QLocale::c().toString(i.value(),'g',15));x.writeEndElement();}x.writeEndElement();x.writeEndDocument();return true;
}
bool DataExchange::loadXml(RateData *d,const QString &p,QString *e){
 QFile f(p);if(!f.open(QIODevice::ReadOnly)){setError(e,f.errorString());return false;}QXmlStreamReader x(&f);RateData tmp;
 while(!x.atEnd()){x.readNext();if(x.isStartElement()&&x.name()=="rates"){tmp.base=x.attributes().value("base").toString();tmp.timestamp=x.attributes().value("timestamp").toLongLong();}
 else if(x.isStartElement()&&x.name()=="rate"){const QString code=x.attributes().value("currency").toString();bool ok=false;const double value=QLocale::c().toDouble(x.readElementText(),&ok);if(!ok||value<=0||code.isEmpty()){setError(e,QStringLiteral("Некорректная запись XML"));return false;}tmp.rates.insert(code,value);}}
 if(x.hasError()||tmp.base.isEmpty()||tmp.rates.isEmpty()){setError(e,x.hasError()?x.errorString():QStringLiteral("Нет данных курсов"));return false;}*d=tmp;return true;
}
bool DataExchange::saveCsv(const RateData &d,const QString &p,QString *e){
 QFile f(p);if(!f.open(QIODevice::WriteOnly|QIODevice::Text|QIODevice::Truncate)){setError(e,f.errorString());return false;}QTextStream out(&f);out<<"version,base,timestamp\n1,"<<d.base<<","<<d.timestamp<<"\n";out<<"currency,rate\n";for(auto i=d.rates.cbegin();i!=d.rates.cend();++i)out<<i.key()<<","<<QLocale::c().toString(i.value(),'g',15)<<"\n";return true;
}
bool DataExchange::loadCsv(RateData *d,const QString &p,QString *e,int *skipped){
 QFile f(p);if(!f.open(QIODevice::ReadOnly|QIODevice::Text)){setError(e,f.errorString());return false;}QTextStream in(&f);RateData tmp;int bad=0;bool header=false;
 while(!in.atEnd()){QString line=in.readLine().trimmed();if(line.isEmpty()||line.startsWith("version," )||line=="currency,rate")continue;const auto parts=line.split(',');if(parts.size()!=3&&parts.size()!=2){++bad;continue;}if(parts.size()==3){tmp.base=parts[1];tmp.timestamp=parts[2].toLongLong();continue;}bool ok=false;double v=QLocale::c().toDouble(parts[1],&ok);if(!ok||v<=0||parts[0].isEmpty()){++bad;continue;}tmp.rates.insert(parts[0],v);header=true;}
 if(skipped)*skipped=bad;if(tmp.base.isEmpty()||tmp.rates.isEmpty()||!header){setError(e,QStringLiteral("В CSV не найдены корректные курсы"));return false;}*d=tmp;return true;
}
