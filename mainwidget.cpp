#include "mainwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout* v = new QVBoxLayout(this);
    QLabel* title = new QLabel("欢迎");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:18px;");

    QHBoxLayout* hbox = new QHBoxLayout;
    QPushButton* btnDept = new QPushButton("科室管理");
    QPushButton* btnDoc = new QPushButton("医生管理");
    m_btnPatient = new QPushButton("患者管理");
    btnDept->setFixedSize(120,120);
    btnDoc->setFixedSize(120,120);
    m_btnPatient->setFixedSize(120,120);

    hbox->addWidget(btnDept);
    hbox->addWidget(btnDoc);
    hbox->addWidget(m_btnPatient);

    //底部放置开发者信息
    QLabel* devInfo = new QLabel("开发者：余树锵 学号：2024414290137");
    devInfo->setAlignment(Qt::AlignRight);

    v->addWidget(title);
    v->addStretch(1);
    v->addLayout(hbox);
    v->addStretch(2);
    v->addWidget(devInfo);

    connect(m_btnPatient,&QPushButton::clicked,this,&MainWidget::goPatientManage);
    connect(btnDoc,&QPushButton::clicked,this,&MainWidget::goDoctorManage);
    connect(btnDept,&QPushButton::clicked,this,&MainWidget::goDeptManage);
}
