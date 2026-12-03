#ifndef PATEDITDIALOG_H
#define PATEDITDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QSqlRecord>

class PatEditDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatEditDialog(QWidget *parent = nullptr);
    void setRecord(const QSqlRecord& rec); //传入记录，编辑模式
    QSqlRecord getRecord(); //获取填写完成的数据

private:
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

