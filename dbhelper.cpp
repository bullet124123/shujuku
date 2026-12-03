#include "dbhelper.h"
#include <QSqlError>


DbHelper* DbHelper::m_instance = nullptr;

DbHelper::DbHelper()
{

}

DbHelper *DbHelper::getInstance()
{
    if(m_instance == nullptr){
        m_instance = new DbHelper();
    }
    return m_instance;
}

bool DbHelper::openDb()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("hospital.db");
    if(!m_db.open())
    {
        QMessageBox::critical(nullptr,"数据库错误",m_db.lastError().text());
        return false;
    }
    return true;
}

void DbHelper::closeDb()
{
    m_db.close();
}

bool DbHelper::initTables()
{
    QSqlQuery q;
    //用户表 User
    QString createUser = R"(
    CREATE TABLE IF NOT EXISTS User(
        ID TEXT PRIMARY KEY,
        FULLNAME TEXT,
        USERNAME TEXT UNIQUE,
        PASSWORD TEXT
    );)";
    q.exec(createUser);

    //患者表 Patient
    QString createPat = R"(
    CREATE TABLE IF NOT EXISTS Patient(
        ID TEXT PRIMARY KEY,
        ID_CARD TEXT,
        NAME TEXT,
        SEX INTEGER,
        DOB TEXT,
        HEIGHT REAL,
        WEIGHT REAL,
        MOBILEPHONE TEXT,
        AGE INTEGER,
        CREATEDTIMESTAMP TEXT
    );)";
    q.exec(createPat);

    //插入默认管理员账号 admin /123456
    q.exec("SELECT * FROM User WHERE USERNAME='admin'");
    if(!q.next()){
        q.exec(R"(INSERT INTO User(ID,FULLNAME,USERNAME,PASSWORD)
        VALUES('u001','系统管理员','admin','123456');)");
    }
    return true;
}
