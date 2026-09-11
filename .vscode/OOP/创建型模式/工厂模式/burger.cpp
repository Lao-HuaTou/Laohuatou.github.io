// 抽象产品
#include<bits/stdc++.h>
using namespace std;
class Burger
{
public:
    virtual void eat() = 0;
};
class CheeseBurger : public Burger
{
    void eat() override { cout << "吃吉士汉堡"; }
};
class ChickenBurger : public Burger
{
    void eat() override { cout << "吃鸡腿堡"; }
};

// 工厂：根据订单直接生产
class BurgerFactory
{
public:
    static Burger *createBurger(string type)
    {
        if (type == "cheese")
            return new CheeseBurger();
        if (type == "chicken")
            return new ChickenBurger();
        return nullptr;
    }
};