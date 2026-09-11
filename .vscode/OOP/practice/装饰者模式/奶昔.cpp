#include <iostream>
#include <string>
#include <vector>
#include <memory> // 必须引入智能指针
using namespace std;

// ================== 配料家族 ==================
// 1. 配料抽象基类
class Condiment
{
public:
    virtual ~Condiment(){};
    virtual string getName() const = 0;
    virtual float getPrice() const = 0;
};

// 2. 具体配料子类
class Strawberry : public Condiment
{
public:
    string getName() const override { return "草莓"; }
    float getPrice() const override { return 2.0; }
};

class Pudding : public Condiment
{
public:
    string getName() const override { return "布丁"; }
    float getPrice() const override { return 3.0; }
};

// ================== 饮料家族 ==================
// 3. 饮料抽象基类
class Drink
{
protected:
    // 【核心】使用存放智能指针的 vector，完美支持多态，杜绝对象切割！
    vector<Condiment*> condiments;

public:
    virtual ~Drink() = default;
    virtual string getBaseName() const = 0;
    virtual float getBasePrice() const = 0;

    // 添加配料 (接收智能指针)
    void addCondiment(Condiment* c)
    {
        condiments.push_back(c);
    }

    // 计价逻辑
    float getTotalCost() const
    {
        float total = getBasePrice();
        for (const auto &c : condiments)
        {
            total += c->getPrice(); // 多态调用子类的价格
        }
        return total;
    }

    // 命名逻辑
    string getDescription() const
    {
        string desc = "";
        for (const auto &c : condiments)
        {
            desc += c->getName(); // 多态调用子类的名字
        }
        desc += getBaseName();
        return desc;
    }
};

// 4. 具体饮料子类
class MilkShake : public Drink
{
public:
    string getBaseName() const override { return "奶昔"; }
    float getBasePrice() const override { return 9.0; }
};

// ================== 测试 ==================
int main()
{
    MilkShake myDrink;

    // 动态创建配料子类，交由智能指针管理，塞入 vector
    myDrink.addCondiment(new Pudding);
    myDrink.addCondiment(new Pudding);

    // 输出: 草莓布丁奶昔 ￥14
    cout << myDrink.getDescription() << " ￥" << myDrink.getTotalCost() << endl;

    return 0;
}