#include "loginwidget.h"
#include "dbhelper.h"
#include <QSqlQuery>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout* vLayout = new QVBoxLayout(this);
    QLabel* labTitle = new QLabel("欢迎使用诊疗测试系统");
    labTitle->setStyleSheet("font-size:16px;");
    labTitle->setAlignment(Qt::AlignCenter);

    m_editUser = new QLineEdit;
    m_editUser->setPlaceholderText("用户名");
    m_editUser->setText("admin");

    m_editPwd = new QLineEdit;
    m_editPwd->setPlaceholderText("密码");
    m_editPwd->setEchoMode(QLineEdit::Password);
    m_editPwd->setText("123456");

    QPushButton* btnReg = new QPushButton("注册");
    QPushButton* btnLogin = new QPushButton("登录");

    QHBoxLayout* hBtn = new QHBoxLayout;
    hBtn->addWidget(btnReg);
    hBtn->addWidget(btnLogin);

    vLayout->addStretch();
    vLayout->addWidget(labTitle);
    vLayout->addSpacing(30);
    vLayout->addWidget(new QLabel("用户名："));
    vLayout->addWidget(m_editUser);
    vLayout->addWidget(new QLabel("密码："));
    vLayout->addWidget(m_editPwd);
    vLayout->addLayout(hBtn);
    vLayout->addStretch();

    connect(btnLogin,&QPushButton::clicked,this,&LoginWidget::slotLogin);
    connect(btnReg,&QPushButton::clicked,this,&LoginWidget::slotRegister);
}

void LoginWidget::slotLogin()
{
    QString user = m_editUser->text().trimmed();
    QString pwd = m_editPwd->text().trimmed();
    if(user.isEmpty()||pwd.isEmpty()){
        QMessageBox::warning(this,"提示","用户名密码不能为空");
        return;
    }
    QSqlQuery q;
    q.prepare("SELECT * FROM User WHERE USERNAME=? AND PASSWORD=?");
    q.addBindValue(user);
    q.addBindValue(pwd);
    q.exec();
    if(q.next()){
        QMessageBox::information(this,"登录成功","欢迎进入系统");
        emit loginSuccess();
    }else{
        QMessageBox::critical(this,"登录失败","用户名或者密码错误");
    }
}

void LoginWidget::slotRegister()
{
    QMessageBox::information(this,"提示","注册功能暂未实现");
}
