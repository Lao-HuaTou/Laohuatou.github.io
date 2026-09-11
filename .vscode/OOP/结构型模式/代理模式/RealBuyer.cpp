//接口一样，但中间人可以拦截、加锁或收费。
#include <bits/stdc++.h>
using namespace std;
class Subject
{
public:
    virtual void buy() = 0;
};
class RealBuyer : public Subject
{
public:

    void buy() override { cout << "买海外手办"; }
};

class ProxyDaigou : public Subject
{
private:
    RealBuyer *realBuyer;

public:
    ProxyDaigou() { realBuyer = new RealBuyer(); }
    void buy() override
    {
        cout << "代购收10%手续费..."; // 前置操作
        realBuyer->buy();             // 真正去买
    }
};