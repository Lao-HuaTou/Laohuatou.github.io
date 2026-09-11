class A{
    public:
    A(int n1,int n2){
        a[0] = n1, a[1] = n2;
    }
    private:
        int a[2];
};
class B:public A{
    public:
        B(const B &rhs):A(rhs)
        {
            p = new int(*rhs.p);
        }
        B& operator=(const B&rhs){
            if(this!=&rhs){
                A::operator=(rhs);
                delete p;
                p = new int(*rhs.p);
            }
        }
    B(int n1,int n2,int *p):A(n1,n2),p(p){}
    ~B() { delete p; }
    private:
        int *p;
};
