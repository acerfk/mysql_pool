#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include "mysqlconn.h"
#include "connectionpool.h"
using namespace std;
int query(){
    mysqlconn conn;
    conn.connect("root","12345678","mysql_pool","127.0.0.1");
    string sql="insert into user values(2,'wj','3');";
    cout<<conn.update(sql)<<endl;
    sql="select * from user;";
    conn.query(sql);
    while(conn.next()){
        cout<<conn.value(0)<<"  "<<conn.value(1)<<"  "<<conn.value(2)
            <<conn.value(3)<<endl;
    }
    return 0;
}
//连接池 插入数据
int func1(ConnectionPool* p,int begin,int end){
    for(int i=begin;i<end;i++){
        shared_ptr<mysqlconn> conn=p->getconnection();
        char sql[1024]={0};
        snprintf(sql,sizeof(sql),"insert into user values(%d,'jw',1)",i);
        conn->update(sql);
    }
    return 1;
}
void test1(){
    ConnectionPool* p=ConnectionPool::getconnectionPool();
    thread t1(func1,p,0,10);
    thread t2(func1,p,10,20);
    t1.join();
    t2.join();
}
//连接池 搜索数据
int func2(ConnectionPool* p,int begin,int end){
    for(int i=begin;i<end;i++){
        shared_ptr<mysqlconn> conn=p->getconnection();
        char sql[1024]={0};
        snprintf(sql,sizeof(sql),"select name from user");
        conn->query(sql);
        // while(conn->next()){
        //     cout<<conn->value(0)<<"  "<<conn->value(1)<<"  "<<conn->value(2)
        //     <<conn->value(3)<<endl;
        // }
    }
    return 1;
}
void test2(){
    chrono::steady_clock::time_point b=chrono::steady_clock::now();
    ConnectionPool* p=ConnectionPool::getconnectionPool();
    thread t1(func2,p,0,10);
    thread t2(func2,p,10,20);
    t1.join();
    t2.join();
    chrono::steady_clock::time_point e=chrono::steady_clock::now();
    auto l=chrono::duration_cast<chrono::microseconds>(e-b);
    cout<<l.count()<<"微秒"<<endl;
}
int main(){
    //query();
    //test1();
    test2();
    return 0;
}