#pragma once
#include <iostream>
#include <mysql/mysql.h>
#include <chrono>
#include <string>
class mysqlconn{
public:
    mysqlconn();
    ~mysqlconn();
    bool connect(const std::string& user,const std::string& passwd,const std::string dbname,const std::string& ip,
                    const unsigned int& port=3306);
    bool update(const std::string& sql);
    bool query(const std::string& sql);
    bool next();
    std::string value(int index);
    //bool transaction();
    void refreshAliveTime();
    long long getAliveTime();
    void freeResult();

private:
        MYSQL* conn_=nullptr;
        MYSQL_RES* result_=nullptr;
        MYSQL_ROW row_=nullptr;
        std::chrono::steady_clock::time_point m_alivetime;
};