#ifndef WELCOMEWIDGET_H
#define WELCOMEWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class WelcomeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit WelcomeWidget(QWidget *parent = nullptr);

private slots:
    void onDeptBtnClicked();
    void onDoctorBtnClicked();
    void onPatientBtnClicked();

private:
    QPushButton *btnDept;
    QPushButton *btnDoctor;
    QPushButton *btnPatient;
};

#endif // WELCOMEWIDGET_H
