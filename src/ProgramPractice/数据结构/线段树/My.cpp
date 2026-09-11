#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, q, mod; // 题目中的 m 对应这里的全局变量 mod
int ar[N];
int sum[N << 2];
int ad[N << 2];
int mul[N << 2]; // 乘法标记
struct SegTree
{
    void up(int i){
        sum[i] = (sum[i << 1] + sum[i << 1 | 1]) % mod;
    }
    void mullazy(int i,int v){
        sum[i] = (sum[i] * v) % mod;
        ad[i] = (ad[i] * v) % mod;
        mul[i] = (mul[i] * v) % mod;
    }
    void addlazy(int i,int v,int len){
        ad[i] = (ad[i] + v) % mod;
        sum[i] = (sum[i] + v*len) % mod;
    }
    void down(int i,int ln,int rn){
        if(mul[i]!=1){
            mullazy(i << 1, mul[i]);
            mullazy(i << 1 | 1, mul[i]);
            mul[i] = 1;
        }
        if(ad[i]!=0){
            addlazy(i << 1, ad[i],ln);
            addlazy(i<<1|1,ad[i],rn);
            ad[i] = 0;
        }
    }
    void build(int i,int l,int r){
        mul[i] = 1;
        ad[i] = 0;
        if(l==r){
            sum[i] = ar[l];
        }
        else {
            int mid = (l + r) >> 1;
            build(i << 1, l, mid);
            build(i << 1 | 1, mid + 1, r);
            up(i);
        }
    }
    void r_mul(int jl,int jr,int jv,int l,int r,int i){
        if(jl<=l&&jr>=r){
            mullazy(i, jv);
        }
        else {
            int mid = (l + r) >> 1;
            down(i, mid - l + 1, r - mid);
            if(jl<=mid){
                r_mul(jl, jr, jv, l, mid, i << 1);
            }
            if(jr>mid){
                r_mul(jl, jr, jv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }
    void r_add(int jl,int jr,int jv,int l,int r,int i){
        if(jl<=l&&jr>=r){
            addlazy(i, jv, r - l + 1);
        }
        else {
            int mid=(l+r)>>1;
            down(i, mid - l + 1, r - mid);
            if(jl<=mid){
                r_add(jl, jr, jv, l, mid, i << 1);
            }
            if(r>mid){
                r_add(jl, jr, jv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }
    int query(int jl,int jr,int l,int r,int i){
        if(jl<=l&&jr>=r){
            return sum[i];
        }
        int mid = (l + r) >> 1;
        down(i,mid-l+1,r-mid);
        int res = 0;
        if (jl<=mid){
            res += query(jl, jr, l, mid, i << 1);
        }
        if(jr>mid){
            res += query(jl, jr, mid + 1, r, i << 1 | 1);
        }
        return res;
    }
};

