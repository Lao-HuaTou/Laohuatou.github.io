#include<bits/stdc++.h>
using namespace std;

class Door{
public:
    virtual ~Door(){}
    virtual void Lock() = 0;
    virtual void unLock() = 0;
};
class Alarm{
    public:
    virtual ~Alarm(){}
    virtual void alarm() = 0;
};
class AlarmDoor:public Door{
    public:
    AlarmDoor(Alarm* a):alarm(a){}
    virtual ~AlarmDoor(){}
    virtual void Lock()override{}
    virtual void unLock()override{}
    void doAlarm(){
        if(alarm){
            alarm->alarm();
        }
    }
    private:
        Alarm *const alarm;
};
class Alarm_01:public Alarm{
    public:
    virtual~Alarm_01(){}
    void alarm()override{

    }
};