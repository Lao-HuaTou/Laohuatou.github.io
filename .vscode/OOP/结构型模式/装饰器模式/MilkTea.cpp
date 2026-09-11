//拿着原对象，套一层新外壳增加功能。
#include <bits/stdc++.h>
using namespace std;
class MilkTea
{
public:
    virtual int cost() { return 10; }
}; // 原味奶茶 10元

// 装饰器基类，必须继承 MilkTea 并持有 MilkTea
class Decorator : public MilkTea
{
protected:
    MilkTea *baseTea;

public:
    Decorator(MilkTea *t) : baseTea(t) {}
};

// 珍珠加料（加2元）
class PearlDecorator : public Decorator
{
public:
    PearlDecorator(MilkTea *t) : Decorator(t) {}
    int cost() override { return baseTea->cost() + 2; }
};
// 用法：MilkTea* myTea = new PearlDecorator(new MilkTea());