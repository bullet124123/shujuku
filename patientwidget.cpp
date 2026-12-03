#include "patientwidget.h"
#include "pateditdialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QSqlError>
#include <QStyledItemDelegate>
#include <QLocale>
#include <QAbstractItemView>
#include <QItemSelectionModel>
#include <QDebug>

class SexDelegate : public QStyledItemDelegate
{
public:
    explicit SexDelegate(QObject *parent = nullptr)
        : QStyledItemDelegate(parent)
    {}

    QString displayText(const QVariant &value, const QLocale &) const override
    {
        int sex = value.toInt();
        if (sex == 0) return "女";
        if (sex == 1) return "男";
        return value.toString();
    }
};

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
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);

    m_model = new QSqlTableModel(this);
    m_model->setTable("Patient");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_tableView->setModel(m_model);

    SexDelegate *sexDel = new SexDelegate(this);
    m_tableView->setItemDelegateForColumn(3, sexDel);

    refreshTable();

    vLayout->addLayout(topBar);
    vLayout->addWidget(m_tableView);

    connect(btnBack, &QPushButton::clicked, this, &PatientWidget::backHome);
    // 如果原来的 slotSearch 一直不触发，可以换成 lambda 版本：
    // connect(btnSearch, &QPushButton::clicked, this, [this](){ slotSearch(); });
    connect(btnSearch, &QPushButton::clicked, this, &PatientWidget::slotSearch);
    connect(btnAdd, &QPushButton::clicked, this, &PatientWidget::slotAdd);
    connect(btnDel, &QPushButton::clicked, this, &PatientWidget::slotDel);
    connect(btnEdit, &QPushButton::clicked, this, &PatientWidget::slotEdit);
}

void PatientWidget::refreshTable()
{
    m_model->setFilter("");
    bool ok = m_model->select();
    if (!ok)
        qDebug() << "refresh error:" << m_model->lastError().text();

    m_model->setHeaderData(0,Qt::Horizontal,"患者ID");
    m_model->setHeaderData(1,Qt::Horizontal,"ID_CARD");
    m_model->setHeaderData(2,Qt::Horizontal,"姓名");
    m_model->setHeaderData(3,Qt::Horizontal,"性别");
    m_model->setHeaderData(4,Qt::Horizontal,"DOB");
    m_model->setHeaderData(5,Qt::Horizontal,"HEIGHT");
    m_model->setHeaderData(6,Qt::Horizontal,"WEIGHT");
    m_model->setHeaderData(7,Qt::Horizontal,"MOBILEPHONE");
}

void PatientWidget::slotSearch()
{
    qDebug() << "===== 查找按钮被点击 =====";
    QString kw = m_editSearch->text().trimmed();
    qDebug() << "搜索关键词：" << kw;

    if (kw.isEmpty())
    {
        refreshTable();
        return;
    }
    // 转义单引号，防止 SQL 语法崩
    QString safeKw = kw.replace("'", "''");
    // 重点：这里的 name 必须和数据库列名一模一样！
    QString filter = QString("name LIKE '%1'").arg("%" + safeKw + "%");
    qDebug() << "filter:" << filter;

    m_model->setFilter(filter);
    bool ok = m_model->select();
    qDebug() << "select 返回:" << ok << " 错误:" << m_model->lastError().text();

    if (!ok)
    {
        QMessageBox::critical(this,"查询错误", m_model->lastError().text());
        return;
    }
    if (m_model->rowCount() == 0)
    {
        QMessageBox::information(this,"查询结果","未找到匹配患者记录");
    }
}

void PatientWidget::slotAdd()
{
    PatEditDialog dlg(this);
    QString newId = QString("p%1").arg(QRandomGenerator::global()->bounded(10000,99999));

    QSqlRecord rec = m_model->record();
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
    auto sel = m_tableView->selectionModel()->selectedRows();
    if(sel.isEmpty()){
        QMessageBox::warning(this,"提示","请先选中一行记录");
        return;
    }
    int row = sel.first().row();
    QSqlRecord rec = m_model->record(row);
    PatEditDialog dlg(this);
    dlg.setRecord(rec);
    if(dlg.exec() == QDialog::Accepted){
        QSqlRecord newRec = dlg.getRecord();
        m_model->setRecord(row,newRec);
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
    auto sel = m_tableView->selectionModel()->selectedRows();
    if(sel.isEmpty()){
        QMessageBox::warning(this,"提示","请选择待删除行");
        return;
    }
    int row = sel.first().row();

    auto ret = QMessageBox::question(this,"确认删除","确定删除该患者记录？该操作不可撤销",QMessageBox::Yes|QMessageBox::No);
    if(ret != QMessageBox::Yes) return;

    m_model->removeRow(row);
    if(!m_model->submitAll()){
        QMessageBox::critical(this,"删除失败",m_model->lastError().text());
    }else{
        QMessageBox::information(this,"完成","记录已删除");
        refreshTable();
    }
}
