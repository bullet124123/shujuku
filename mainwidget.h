#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QPushButton>

class MainWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MainWidget(QWidget *parent = nullptr);

signals:
    void goPatientManage(); //跳转到患者管理
    void goDoctorManage();
    void goDeptManage();

private:
    QPushButton* m_btnPatient;
};

#endif // MAINWIDGET_H
