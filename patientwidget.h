#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QSqlTableModel>



class PatientWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PatientWidget(QWidget *parent = nullptr);
    void refreshTable();

signals:
    void backHome(); //返回主菜单

private slots:
    void slotAdd();
    void slotEdit();
    void slotDel();
    void slotSearch();


private:
    QLineEdit* m_editSearch;
    QTableView* m_tableView;
    QSqlTableModel* m_model;
};

#endif // PATIENTWIDGET_H
