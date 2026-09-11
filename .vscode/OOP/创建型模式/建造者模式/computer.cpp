//链式调用，一步步拼装复杂对象。
#include <bits/stdc++.h>
using namespace std;
class Computer
{
public:
    string cpu, ram;
};

class ComputerBuilder
{
private:
    Computer *comp = new Computer();

public:
    ComputerBuilder &setCPU(string cpu)
    {
        comp->cpu = cpu;
        return *this;
    }
    ComputerBuilder &setRAM(string ram)
    {
        comp->ram = ram;
        return *this;
    }
    Computer *build() { return comp; } // 最终交货
};

// 使用：一步步造
// Computer* myPC = builder.setCPU("i9").setRAM("32G").build();