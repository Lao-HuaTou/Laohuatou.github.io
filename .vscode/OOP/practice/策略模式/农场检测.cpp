// 假设已有的数据结构
struct Data
{ /*...*/
};

// 1. 测算产量策略接口及具体实现
class YieldStrategy
{
public:
    virtual float calculateYield(Data history[], int years) = 0;
    virtual ~YieldStrategy() {}
};

class Method_A01 : public YieldStrategy
{
public:
    float calculateYield(Data history[], int years) override { /* 测算方法1实现 */ return 0.0; }
};

// 2. 测算价格策略接口及具体实现
class PriceStrategy
{
public:
    virtual float calculatePrice(Data history[], int years) = 0;
    virtual ~PriceStrategy() {}
};

class Method_B01 : public PriceStrategy
{
public:
    float calculatePrice(Data history[], int years) override { /* 测算方法1实现 */ return 0.0; }
};

// 3. 收入分析策略接口
class IncomeStrategy
{
public:
    virtual float analyze(float amount, float price) = 0;
    virtual ~IncomeStrategy() {}
};

// 4. 重构后的 Farm 类 (Context 环境角色)
class Farm
{
private:
    static const int N = 20;
    Data history[N];

    // 组合三种策略
    YieldStrategy *yieldStrategy;
    PriceStrategy *priceStrategy;
    IncomeStrategy *incomeStrategy;

public:
    Farm() : yieldStrategy(nullptr), priceStrategy(nullptr), incomeStrategy(nullptr) {}

    // 动态注入策略
    void setYieldStrategy(YieldStrategy *s) { yieldStrategy = s; }
    void setPriceStrategy(PriceStrategy *s) { priceStrategy = s; }
    void setIncomeStrategy(IncomeStrategy *s) { incomeStrategy = s; }

    void SetData() { /* ... */ }

    // 测算当年收入
    float Income()
    {
        if (!yieldStrategy || !priceStrategy || !incomeStrategy)
            return 0.0; // 安全检查

        float amount = yieldStrategy->calculateYield(history, N);
        float price = priceStrategy->calculatePrice(history, N);
        return incomeStrategy->analyze(amount, price);
    }
};