#include <QApplication>
#include <QStackedWidget>
#include "loginwidget.h"
#include "mainwidget.h"
#include "patientwidget.h"
#include "dbhelper.h"
#include "welcomewidget.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //初始化数据库
    DbHelper::getInstance()->openDb();
    DbHelper::getInstance()->initTables();

    QStackedWidget stack;
    LoginWidget* wLogin = new LoginWidget;
    MainWidget* wMain = new MainWidget;
    PatientWidget* wPatient = new PatientWidget;

    stack.addWidget(wLogin);
    stack.addWidget(wMain);
    stack.addWidget(wPatient);
    stack.resize(700,500);
    stack.show();

    //信号槽切换页面
    QObject::connect(wLogin,&LoginWidget::loginSuccess,[&](){
        stack.setCurrentWidget(wMain);
    });
    QObject::connect(wMain,&MainWidget::goPatientManage,[&](){
        stack.setCurrentWidget(wPatient);
        wPatient->refreshTable();
    });
    QObject::connect(wPatient,&PatientWidget::backHome,[&](){
        stack.setCurrentWidget(wMain);
    });

    return a.exec();
}

