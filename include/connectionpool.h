#include "mysqlconn.h"
#include <memory>
#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <thread>
class ConnectionPool{
public:
    //单例模式，为什么用static？
    static ConnectionPool* getconnectionPool();
    std::shared_ptr<mysqlconn> getconnection();
    ~ConnectionPool();
      
private:
    ConnectionPool();
    ConnectionPool(const ConnectionPool& obj)=delete;
    ConnectionPool(const ConnectionPool&& obj)=delete;
    ConnectionPool& operator=(const ConnectionPool& obj)=delete;

    void produceConnection();
    void recycleConnection();
    void addConnection();
    bool parsejsonFile();
    
    std::mutex mutex_;
    std::condition_variable cond_;
    std::atomic<bool> shutdown_{false};

    std::queue<mysqlconn*> connectionQueue_;
    std::thread producer_;
    std::thread recycler_;

    std::string ip_;
    std::string user_;
    std::string passwd_;
    std::string dbName_;
    unsigned short port_;
    int minSize_;
    int maxSize_;
    int currentSize_;
    int timeout_;
    int maxIdleTime_;
};
