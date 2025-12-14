#include "mysqlconn.h"
mysqlconn::mysqlconn(){
    conn_=mysql_init(nullptr);
    mysql_set_character_set(conn_,"utf8");
}
mysqlconn::~mysqlconn(){
    if(conn_!=nullptr){
        mysql_close(conn_);
    }
}
bool mysqlconn::connect(const std::string& user,const std::string& passwd,const std::string dbname,const std::string& ip,
                    const unsigned int& port){
    MYSQL* p=mysql_real_connect(conn_,ip.c_str(),user.c_str(),passwd.c_str(),dbname.c_str(),port,NULL,0);
    return p!=nullptr;
}
bool mysqlconn::update(const std::string& sql){
    if(mysql_query(conn_,sql.c_str())){
        return false;
    }
    return true;
}
//查询结果集
bool mysqlconn::query(const std::string& sql){
    //释放之前的结果集
    freeResult();
    if(mysql_query(conn_,sql.c_str())){
        return false;
    }
    result_=mysql_store_result(conn_);
    return true;
}
//得到结果集的字段值
std::string mysqlconn::value(int index){
    int count=mysql_num_fields(result_);
    if(index>=count||index<0){
        return std::string();
    }
    char* val=row_[index];
    unsigned long length=mysql_fetch_lengths(result_)[index];
    //就是把length长的val返回
    return std::string(val,length);
}
//查询结果集
bool mysqlconn::next(){
    if(result_!=nullptr){
        row_=mysql_fetch_row(result_);
        if(row_!=nullptr){
            return true;
        }
    }
    return false;
}
//释放结果集
void mysqlconn::freeResult(){
    if(result_){
        std::cout<<"释放result_"<<std::endl;
        mysql_free_result(result_);
        result_=nullptr;
    }
}
void mysqlconn::refreshAliveTime(){
        m_alivetime=std::chrono::steady_clock::now();
}
long long mysqlconn::getAliveTime(){
    std::chrono::nanoseconds res=std::chrono::steady_clock::now()-m_alivetime;
    std::chrono::milliseconds millsec=std::chrono::duration_cast<std::chrono::milliseconds>(res);
    return millsec.count();
}