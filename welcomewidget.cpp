#include "welcomewidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

WelcomeWidget::WelcomeWidget(QWidget *parent)
    : QWidget(parent)
{
    this->setWindowTitle("shujuku");
    this->resize(900, 650);

    // 标题
    QLabel *title = new QLabel("欢迎");
    title->setStyleSheet("font-size:24px;");
    title->setAlignment(Qt::AlignCenter);

    // 三个按钮
    btnDept = new QPushButton("科室管理");
    btnDoctor = new QPushButton("医生管理");
    btnPatient = new QPushButton("患者管理");
    QString btnStyle = "QPushButton{padding:40px 20px;font-size:16px;}";
    btnDept->setStyleSheet(btnStyle);
    btnDoctor->setStyleSheet(btnStyle);
    btnPatient->setStyleSheet(btnStyle);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(btnDept);
    btnLayout->addSpacing(40);
    btnLayout->addWidget(btnDoctor);
    btnLayout->addSpacing(40);
    btnLayout->addWidget(btnPatient);
    btnLayout->addStretch();

    // 底部右下角文字
    QLabel *infoLabel = new QLabel("开发者：余树锵 学号：202441429137");
    infoLabel->setAlignment(Qt::AlignRight);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addSpacing(40);
    mainLayout->addWidget(title);
    mainLayout->addSpacing(60);
    mainLayout->addLayout(btnLayout);
    mainLayout->addStretch();
    mainLayout->addWidget(infoLabel);
    mainLayout->setContentsMargins(40, 20, 40, 20);

    // 绑定点击信号
    connect(btnDept, &QPushButton::clicked, this, &WelcomeWidget::onDeptBtnClicked);
    connect(btnDoctor, &QPushButton::clicked, this, &WelcomeWidget::onDoctorBtnClicked);
    connect(btnPatient, &QPushButton::clicked, this, &onPatientBtnClicked);
}

void WelcomeWidget::onDeptBtnClicked()
{
    // 后续：跳转到科室管理界面
}

void WelcomeWidget::onDoctorBtnClicked()
{
    // 后续：跳转到医生管理界面
}

void WelcomeWidget::onPatientBtnClicked()
{
    // 后续：跳转到患者管理界面
}
