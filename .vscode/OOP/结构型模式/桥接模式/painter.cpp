//把“颜色”抽象出来，作为指针塞进“画笔”里，两者独立变化。

#include <bits/stdc++.h>
using namespace std;
// 维度1：颜色 (实现)
class Color
{
public:
    virtual string paint() = 0;
};
class Red : public Color
{
    string paint() override { return "红色的"; }
};

// 维度2：画笔 (抽象)
class Pen
{
protected:
    Color *color; // 桥接点：组合代替继承
public:
    Pen(Color *c) : color(c) {}
    virtual void draw() = 0;
};
class ThickPen : public Pen
{
public:
    ThickPen(Color *c) : Pen(c) {}
    void draw() override { cout << "画出" << color->paint() << "粗线"; }
};