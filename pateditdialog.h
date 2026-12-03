#ifndef PATEDITDIALOG_H
#define PATEDITDIALOG_H

#include <QDialog>
#include <QSqlRecord>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>

class PatEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatEditDialog(QWidget *parent = nullptr);
    void setRecord(const QSqlRecord &rec);
    QSqlRecord getRecord();

private:
    QSqlRecord m_rec;
    QLineEdit* m_editId;
    QLineEdit* m_editName;
    QLineEdit* m_editIdCard;
    QComboBox* m_cmbSex;
    QDateEdit* m_dateBirth;
    QDoubleSpinBox* m_spinHeight;
    QDoubleSpinBox* m_spinWeight;
    QLineEdit* m_editPhone;
};

#endif // PATEDITDIALOG_H
