#include "patientwidget.h"
#include "pateditdialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QSqlQuery>
#include <QRandomGenerator>
#include <QSqlError>


PatientWidget::PatientWidget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("患者管理");
    QVBoxLayout* vLayout = new QVBoxLayout(this);
    QPushButton* btnBack = new QPushButton("< 返回");

    QHBoxLayout* topBar = new QHBoxLayout;
    m_editSearch = new QLineEdit;
    QPushButton* btnSearch = new QPushButton("查找");
    QPushButton* btnAdd = new QPushButton("添加");
    QPushButton* btnDel = new QPushButton("删除");
    QPushButton* btnEdit = new QPushButton("修改");

    topBar->addWidget(btnBack);
    topBar->addWidget(m_editSearch);
    topBar->addWidget(btnSearch);
    topBar->addWidget(btnAdd);
    topBar->addWidget(btnDel);
    topBar->addWidget(btnEdit);

    m_tableView = new QTableView;
    m_model = new QSqlTableModel(this);
    m_model->setTable("Patient");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_tableView->setModel(m_model);
    refreshTable();

    vLayout->addLayout(topBar);
    vLayout->addWidget(m_tableView);

    connect(btnBack,&QPushButton::clicked,this,&PatientWidget::backHome);
    connect(btnSearch,&QPushButton::clicked,this,&PatientWidget::slotSearch);
    connect(btnAdd,&QPushButton::clicked,this,&PatientWidget::slotAdd);
    connect(btnDel,&QPushButton::clicked,this,&PatientWidget::slotDel);
    connect(btnEdit,&QPushButton::clicked,this,&PatientWidget::slotEdit);
}

void PatientWidget::refreshTable()
{
    m_model->setFilter("");
    m_model->select();
    m_model->setHeaderData(0,Qt::Horizontal,"患者ID");
    m_model->setHeaderData(2,Qt::Horizontal,"姓名");
}

void PatientWidget::slotSearch()
{
    QString kw = m_editSearch->text().trimmed();
    if(kw.isEmpty()){
        refreshTable();
        return;
    }
    //按姓名模糊查询
    QString filter = QString("NAME LIKE '%%1%%'").arg(kw);
    m_model->setFilter(filter);
    bool ok = m_model->select();
    if(!ok || m_model->rowCount()==0){
        QMessageBox::information(this,"查询结果","未找到匹配患者记录");
    }
}

void PatientWidget::slotAdd()
{
    PatEditDialog dlg(this);
    QString newId = QString("p%1").arg(QRandomGenerator::global()->bounded(10000,99999));

    QSqlRecord rec;
    rec.setValue("ID", newId);
    dlg.setRecord(rec);

    if(dlg.exec()==QDialog::Accepted){
        QSqlRecord rec = dlg.getRecord();
        m_model->insertRecord(-1,rec);
        if(!m_model->submitAll()){
            QMessageBox::critical(this,"新增失败",m_model->lastError().text());
        }else{
            QMessageBox::information(this,"成功","新增患者完成");
            refreshTable();
        }
    }
}


void PatientWidget::slotEdit()
{
    auto curIdx = m_tableView->currentIndex();
    if(!curIdx.isValid()){
        QMessageBox::warning(this,"提示","请先选中一行记录");
        return;
    }
    QSqlRecord rec = m_model->record(curIdx.row());
    PatEditDialog dlg(this);
    dlg.setRecord(rec);
    if(dlg.exec() == QDialog::Accepted){
        QSqlRecord newRec = dlg.getRecord();
        m_model->setRecord(curIdx.row(),newRec);
        if(!m_model->submitAll()){
            QMessageBox::critical(this,"修改失败",m_model->lastError().text());
        }else{
            QMessageBox::information(this,"成功","修改完成");
            refreshTable();
        }
    }
}

void PatientWidget::slotDel()
{
    auto curIdx = m_tableView->currentIndex();
    if(!curIdx.isValid()){
        QMessageBox::warning(this,"提示","请选择待删除行");
        return;
    }
    auto ret = QMessageBox::question(this,"确认删除","确定删除该患者记录？该操作不可撤销",QMessageBox::Yes|QMessageBox::No);
    if(ret != QMessageBox::Yes) return;

    m_model->removeRow(curIdx.row());
    if(!m_model->submitAll()){
        QMessageBox::critical(this,"删除失败",m_model->lastError().text());
    }else{
        QMessageBox::information(this,"完成","记录已删除");
        refreshTable();
    }
}
