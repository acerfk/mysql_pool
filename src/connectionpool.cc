#include "connectionpool.h"
bool ConnectionPool::parsejsonFile(){
        ip_="127.0.0.1";
        user_="root";
        passwd_="12345678";
        dbName_="mysql_pool";
        minSize_=2;
        maxSize_=4;
        timeout_=10;
        maxIdleTime_=5000;
        return true;
}
ConnectionPool* ConnectionPool::getconnectionPool(){
	static ConnectionPool pool;
       	return &pool;	
}
ConnectionPool::ConnectionPool(){
    parsejsonFile();
    for(int i=0;i<minSize_;i++){
        addConnection();
        currentSize_++;
    }
    producer_=std::thread(&ConnectionPool::produceConnection,this);
    recycler_=std::thread(&ConnectionPool::recycleConnection,this);
}
ConnectionPool::~ConnectionPool(){
    shutdown_=true;
    cond_.notify_all();
    if(producer_.joinable())    producer_.join();
    if(recycler_.joinable())    recycler_.join();
    while(!connectionQueue_.empty()){
        mysqlconn* conn=connectionQueue_.front();
        connectionQueue_.pop();
        delete conn;
        currentSize_--;
    }
}
void ConnectionPool::addConnection(){
    mysqlconn* conn=new mysqlconn;
    conn->connect(user_,passwd_,dbName_,ip_,port_);
    conn->refreshAliveTime();
    connectionQueue_.push(conn);
    currentSize_++;
}
//生产者
void ConnectionPool::produceConnection(){
    while(!shutdown_){
        std::unique_lock<std::mutex> lock(mutex_);
        //如果shutdown_||connectionQueue_.empty()有一个为true，就解锁
        cond_.wait(lock,[this]{return shutdown_||connectionQueue_.empty();});
        //shutdown_为true
        if(shutdown_) break;
        //队列为空
        if(connectionQueue_.empty()&&currentSize_<maxSize_){
            addConnection();
            currentSize_++;
            cond_.notify_all();
        }
    }
}
/**
 * 
 * 回收超过空闲时间的线程
 */
void ConnectionPool::recycleConnection(){
    while(!shutdown_){
        std::this_thread::sleep_for(std::chrono::microseconds(500));
        std::lock_guard<std::mutex> lock(mutex_);

        while((int)connectionQueue_.size()>minSize_){
            mysqlconn* conn=connectionQueue_.front();
            if(conn->getAliveTime()>=maxIdleTime_){
                connectionQueue_.pop();
                delete conn;
                currentSize_--;
            }
        }
    }
}
std::shared_ptr<mysqlconn> ConnectionPool::getconnection(){
    std::unique_lock<std::mutex> lock(mutex_);
    if(connectionQueue_.empty()){
        while(connectionQueue_.empty()){
            if(std::cv_status::timeout==cond_.wait_for(lock,std::chrono::microseconds(timeout_))){
                if(connectionQueue_.empty())    continue;
            }
        }
    }
    //shared_ptr<mysqlconn>(class T,class deleter),使用labmda表达式定义智能指针删除器
    //当引用计数为0,不是删除对象，而是返回一个mysqlconn对象及加入连接池队列
    std::shared_ptr<mysqlconn> connptr(connectionQueue_.front(),[this](mysqlconn* conn){
        std::lock_guard<std::mutex> lock(mutex_);
        conn->refreshAliveTime();
        connectionQueue_.push(conn);
    });
    connectionQueue_.pop();
    cond_.notify_all();
    return connptr;
}
