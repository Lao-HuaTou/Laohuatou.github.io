//包装一个老接口，伪装成新接口的样子。
#include <bits/stdc++.h>
using namespace std;
// 老接口（国标插座）
class OldSocket
{
public:
    void power220V() { cout << "输出220V"; }
};

// 新需求（需要港版插座）
class TargetPort
{
public:
    virtual void power() = 0;
};

// 适配器：披着港版皮，干着国标事
class Adapter : public TargetPort
{
private:
    OldSocket *oldSocket;

public:
    Adapter(OldSocket *old) : oldSocket(old) {}
    void power() override
    {
        oldSocket->power220V(); // 内部悄悄调用老接口
    }
};