#include <math.h>
#include <algorithm> // 为了使用 std::max

using namespace std;

const int N = 3;

// ---------------- 1. 抽象基类 ----------------
class Vector
{
public:
    // 构造函数初始化数据
    Vector(const double values[N])
    {
        for (int i = 0; i < N; ++i)
        {
            items[i] = values[i];
        }
    }

    // 带有虚函数的基类，必须提供虚析构函数（好习惯）
    virtual ~Vector() {}

    double Item(int index) const
    {
        return items[index];
    }

    // 【核心改造1】纯虚函数：计算模，不再需要传参，由子类自己决定怎么算
    virtual double NormalValue() const = 0;

    // 【核心改造2】模板方法：标准化逻辑是通用的，基类统一实现
    Vector &Standard()
    {
        double nv = NormalValue(); // 触发多态，调用对应子类的算模方法

        // 执行标准化 (题目说暂不考虑异常，但加个防御性除零判断更严谨)
        if (nv != 0.0)
        {
            for (int i = 0; i < N; ++i)
            {
                items[i] /= nv;
            }
        }
        return *this;
    }

protected:
    double items[N]; // 保护成员，供子类读取
};

class Vector1:public Vector{
public:
    Vector1(const double value[N]):Vector(value){}
    virtual ~Vector1(){}
    double NormalValue()const override{
        double tem = 0.0;
        for (int i = 0; i < N;i++){
            tem += fabs(Item(i));
        }
        return tem / N;
    }
};
class Vector2 : public Vector
{
public:
    Vector2(const double value[N]) : Vector(value) {}
    virtual ~Vector2() {}
    double NormalValue() const override
    {
        double tem = 0.0;
        for (int i = 0; i < N; i++)
        {
            tem += fabs(Item(i)*Item(i));
        }
        return sqrt(tem/N);
    }
};
class VectorINF : public Vector
{
public:
    VectorINF(const double value[N]) : Vector(value) {}
    virtual ~VectorINF() {}
    double NormalValue() const override
    {
        double tem = 0.0;
        for (int i = 0; i < N; i++)
        {
            tem = max(tem, fabs(Item(i)));
        }
        return tem;
    }
};
class VectorK : public Vector
{
private:
    int k;

public:
    VectorK(const double value[N],int x) : Vector(value),k(x) {}
    virtual ~VectorK() {}
    double NormalValue() const override
    {
        double tem = 0.0;
        for (int i = 0; i < N; i++)
        {
            tem += fabs(pow(Item(i),k));
        }
        return pow(tem / N,1.0/k);
    }
};