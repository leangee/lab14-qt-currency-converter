#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
#include "dataexchange.h"
class QDoubleSpinBox;class QComboBox;class QLabel;class QTextEdit;class QTableWidget;class RateClient;
class MainWindow:public QWidget{Q_OBJECT
public:explicit MainWindow(QWidget *parent=nullptr);
private slots:void convert();void onRates(const RateData &,bool);void refreshRates();void exportData();void importData();void compareFormats();
private:RateData m_data;RateClient *m_client=nullptr;QDoubleSpinBox *m_amount=nullptr;QComboBox *m_from=nullptr,*m_to=nullptr;QLabel *m_result=nullptr,*m_status=nullptr;QTableWidget *m_table=nullptr;QTextEdit *m_log=nullptr;void log(const QString &);void updateCurrencies();
};
#endif
