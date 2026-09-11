#include<bits/stdc++.h>
using namespace std;

// 2. 树状数组 (Binary Indexed Tree / Fenwick Tree)
// 用于在 O(log N) 时间内查询和更新前缀最大值
// ==========================================
struct BIT
{
    int n;
    vector<uint16_t> t;

    BIT(int _n) : n(_n), t(_n + 1) {}

    void clear() { fill(t.begin(), t.end(), 0); }

    // 在位置 x 插入一个值 v，更新所有覆盖该位置的区间最大值
    void add(int x, uint16_t v)
    {
        for (; x <= n; x += x & -x)
        {
            if (t[x] >= v)
                break; // 剪枝：如果当前节点记录的最大值已经比 v 大了，不用再往上更新了
            t[x] = v;
        }
    }

    // 查询 [1, x] 区间的历史最大值
    uint16_t ask(int x)
    {
        uint16_t res = 0;
        for (; x; x -= x & -x)
            if (res < t[x])
                res = t[x];
        return res;
    }
};