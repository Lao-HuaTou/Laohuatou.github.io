#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>
#include <cstring>

using namespace std;

const double ALPHA = 0.7;
const int MAXN = 100001;
int head = 0;
int cnt = 0;
int key[MAXN];
int key_count[MAXN];
int ls[MAXN];
int rs[MAXN];
int siz[MAXN];
int diff[MAXN];
int collect[MAXN];
int ci;
int top;
int father;
int side;

int init(int num){
    key[++cnt] = num;
    ls[cnt] = rs[cnt] = 0;
    diff[cnt] = siz[cnt] = key_count[cnt] = 1;
    return cnt;
}

void up(int i){
    siz[i] = siz[ls[i]] + siz[rs[i]] + key_count[i];
    diff[i] = diff[ls[i]] + diff[rs[i]] + key_count[i]>0?1:0;
}
void inorder(int i){
    if(i!=0){
        inorder(ls[i]);
        collect[++ci] = key[i];
        inorder(rs[i]);
    }
}

int build(int l,int r){
    if(l>r) return 0;
    int mid = (l+r)/2;
    int i = collect[mid];
    ls[i] = build(l,mid-1);
    rs[i] = build(mid+1,r);
    up(i);
    return i;
}
void rebuild(){
    if(top!=0){
        ci = 0;
        inorder(top);
        if(ci>0){
            if(father==0){
                head = build(1, ci);
            }
            else if(side==1){
                ls[father] = build(1, ci);
            }
            else {
                rs[father] = build(1, ci);
            }
        }
    }
}

bool balance(int i){
    return ALPHA*siz[i]>=max(siz[ls[i]],siz[rs[i]]);
}
void add(int i,int f,int s,int num){
    if(i==0){
        if(f==0){
            head = init(num);
        }
        else if(s==1){
            ls[f]=init(num);
        }
        else {
            rs[f]=init(num);
        }
    }
    else {
        if(key[i]==num){
            key_count[i]++;
        }
        else if(key[i]>num){
            add(ls[i],i,1,num);
        }
        else {
            add(rs[i],i,2,num);
        }
        up(i);
        if(!balance(i)){
            father = f;
            side = s;
            top = i;
        }
    }
}
void add(int num){
    top=father=side=0;
    add(head,0,0,num);
    rebuild();
}
//same as AVL
int small(int i, int num)
{
    if (i == 0)
        return 0;
    if (key[i] >= num)
    {
        return small(ls[i], num); // 当前太大，去左边找
    }
    else
    {
        // 去右边找，别忘了加上左子树的大小和自身的词频
        return siz[ls[i]] + key_count[i] + small(rs[i], num);
    }
}

// 查询排名 (小于它的个数 + 1)
int getRank(int num)
{
    return small(head, num) + 1;
}


void remove(int i,int f,int s,int num){
    if(key[i]==num){
        key_count[i]--;
    }
    else if(key[i]>num){
        remove(ls[i],i,1,num);
    }
    else {
        remove(rs[i],i,2,num);

    }
    up(i);
    if(!balance(i)){
        father = f;
        side = s;
        top = i;
    }
}
void remove(int num){
    if(getRank(num)!=getRank(num+1)){
        //存在这个数
        top=father=side=0;
        remove(head,0,0,num);
        rebuild();
    }   
}