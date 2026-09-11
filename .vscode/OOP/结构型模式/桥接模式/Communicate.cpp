#include<bits/stdc++.h>
using namespace std;
class Communicate{
    public:
    virtual ~Communicate(){}
    virtual void SendData(const string &s) const = 0;
};
class Wifi:public Communicate{
    public:
    virtual ~Wifi(){}
    void SendData(const string &s)const override{
        cout << "Send with Wifi: " << s << endl;
    }
};

class app{
protected:
    Communicate *com;
public:
    app(Communicate *comm) : com(comm) {}
    virtual ~app() {}

    // 动态切换通信方式
    void setCommunication(Communicate *comm) { com = comm; }

    virtual void send(const string &message) = 0; // 交互呈现
};
class WeChat:public app{
    public:
        WeChat(Communicate *c) : app(c){}
        void send(const string &s)override{
            cout << "WeChat ";
            com->SendData(s);
        }
};
