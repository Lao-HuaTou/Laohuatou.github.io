#include <bits/stdc++.h>
using namespace std;
class TaskManager
{
private:
    TaskManager() {} // 1. 构造函数私有化，不准别人 new
public:
    // 2. 提供唯一获取实例的静态方法 (C++11 局部静态变量线程安全)
    static TaskManager &getInstance()
    {
        static TaskManager instance;
        return instance;
    }
    void show() { cout << "我是全局唯一的任务管理器"; }
};