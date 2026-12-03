#ifndef DBHELPER_H
#define DBHELPER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

class DbHelper
{
public:
    static DbHelper* getInstance();
    bool openDb();
    void closeDb();
    bool initTables(); //初始化全部数据表 User、Patient

private:
    DbHelper();
    static DbHelper* m_instance;
    QSqlDatabase m_db;
};

#endif // DBHELPER_H
