#include "pateditdialog.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QDateTime>

PatEditDialog::PatEditDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("编辑患者信息");
    QFormLayout* form = new QFormLayout;
    m_editId = new QLineEdit;
    m_editName = new QLineEdit;
    m_editIdCard = new QLineEdit;
    m_cmbSex = new QComboBox;
    m_cmbSex->addItems({"女","男"}); //0女，1男
    m_dateBirth = new QDateEdit(QDate(2000,1,1));
    m_dateBirth->setDisplayFormat("yyyy/M/d");
    m_spinHeight = new QDoubleSpinBox;
    m_spinHeight->setRange(0,300);
    m_spinWeight = new QDoubleSpinBox;
    m_spinWeight->setRange(0,300);
    m_editPhone = new QLineEdit;

    form->addRow("ID:",m_editId);
    form->addRow("姓名:",m_editName);
    form->addRow("身份证:",m_editIdCard);
    form->addRow("性别:",m_cmbSex);
    form->addRow("出生日期:",m_dateBirth);
    form->addRow("身高:",m_spinHeight);
    form->addRow("体重:",m_spinWeight);
    form->addRow("手机号:",m_editPhone);

    QPushButton* btnSave = new QPushButton("保存");
    QPushButton* btnCancel = new QPushButton("取消");
    QHBoxLayout* hbtn = new QHBoxLayout;
    hbtn->addWidget(btnSave);
    hbtn->addWidget(btnCancel);

    QVBoxLayout* v = new QVBoxLayout(this);
    v->addLayout(form);
    v->addLayout(hbtn);

    connect(btnSave,&QPushButton::clicked,[=](){
        if(m_editId->text().isEmpty()||m_editName->text().isEmpty()){
            QMessageBox::warning(this,"校验","ID、姓名不能为空！");
            return;
        }
        accept();
    });
    connect(btnCancel,&QPushButton::clicked,this,&QDialog::reject);
}

void PatEditDialog::setRecord(const QSqlRecord &rec)
{
    m_rec = rec;
    m_editId->setText(rec.value("ID").toString());
    m_editName->setText(rec.value("NAME").toString());
    m_editIdCard->setText(rec.value("ID_CARD").toString());
    m_cmbSex->setCurrentIndex(rec.value("SEX").toInt());
    m_dateBirth->setDate(QDate::fromString(rec.value("DOB").toString(),"yyyy/M/d"));
    m_spinHeight->setValue(rec.value("HEIGHT").toDouble());
    m_spinWeight->setValue(rec.value("WEIGHT").toDouble());
    m_editPhone->setText(rec.value("MOBILEPHONE").toString());
}

QSqlRecord PatEditDialog::getRecord()
{
    m_rec.setValue("ID",m_editId->text());
    m_rec.setValue("NAME",m_editName->text());
    m_rec.setValue("ID_CARD",m_editIdCard->text());
    m_rec.setValue("SEX",m_cmbSex->currentIndex());
    m_rec.setValue("DOB",m_dateBirth->date().toString("yyyy/M/d"));
    m_rec.setValue("HEIGHT",m_spinHeight->value());
    m_rec.setValue("WEIGHT",m_spinWeight->value());
    m_rec.setValue("MOBILEPHONE",m_editPhone->text());
    m_rec.setValue("CREATEDTIMESTAMP",QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    return m_rec;
}
