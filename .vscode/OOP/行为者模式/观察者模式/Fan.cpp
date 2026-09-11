#include<bits/stdc++.h>
using namespace std;

class Fan
{
public:
    virtual void update(string msg) = 0;
};

// UP主 (被观察者)
class UPZhu
{
private:
    vector<Fan *> fans;

public:
    void addFan(Fan *f) { fans.push_back(f); }
    void notify(string video)
    {
        for (auto fan : fans)
        {
            fan->update(video); // 通知所有人
        }
    }
};