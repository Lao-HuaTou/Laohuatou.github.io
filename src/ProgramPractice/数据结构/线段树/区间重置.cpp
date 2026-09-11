#include <bits/stdc++.h>
using namespace std;

#define int long long

const int N = 1e5 + 5;
const int INF = 2e18; // 代表无穷大

struct SegTreeAssign
{
    struct Node
    {
        int l, r;
        int sum;
        int mx;
        int tag;      // 赋值懒标记
        bool has_tag; // 核心区分：当前是否有赋值标记？
    } tr[N << 2];

    // 向上传递
    void up(int u)
    {
        tr[u].sum = tr[u << 1].sum + tr[u << 1 | 1].sum;
        tr[u].mx = max(tr[u << 1].mx, tr[u << 1 | 1].mx);
    }

    // 懒标记逻辑：霸道覆盖！
    void lazy(int u, int val)
    {
        int len = tr[u].r - tr[u].l + 1;
        tr[u].sum = val * len; // 整个区间的和变成 val * 区间长度
        tr[u].mx = val;        // 整个区间都一样，最大值自然也是 val

        tr[u].tag = val;      // 记录赋的值
        tr[u].has_tag = true; // 挂上标记，大喊“我被覆盖了！”
    }

    // 标记下放
    void down(int u)
    {
        // 只有明确存在标记时，才下放
        if (tr[u].has_tag)
        {
            lazy(u << 1, tr[u].tag);
            lazy(u << 1 | 1, tr[u].tag);

            // 下放完毕，清空当前节点的标记状态
            tr[u].has_tag = false;
        }
    }

    // 建树
    void build(int l, int r, int u, int ar[])
    {
        tr[u] = {l, r, 0, -INF, 0, false};
        if (l == r)
        {
            tr[u].sum = ar[l];
            tr[u].mx = ar[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, u << 1, ar);
        build(mid + 1, r, u << 1 | 1, ar);
        up(u);
    }

    // 区间赋值 (重置) 操作
    void modify_assign(int jl, int jr, int val, int u = 1)
    {
        if (jl <= tr[u].l && tr[u].r <= jr)
        {
            lazy(u, val);
            return;
        }
        down(u); // 必须先下放以前的旧标记，再处理新操作
        int mid = (tr[u].l + tr[u].r) >> 1;
        if (jl <= mid)
            modify_assign(jl, jr, val, u << 1);
        if (jr > mid)
            modify_assign(jl, jr, val, u << 1 | 1);
        up(u);
    }

    // 区间求和查询
    int query_sum(int jl, int jr, int u = 1)
    {
        if (jl <= tr[u].l && tr[u].r <= jr)
        {
            return tr[u].sum;
        }
        down(u);
        int mid = (tr[u].l + tr[u].r) >> 1;
        int res = 0;
        if (jl <= mid)
            res += query_sum(jl, jr, u << 1);
        if (jr > mid)
            res += query_sum(jl, jr, u << 1 | 1);
        return res;
    }

    // 区间最大值查询
    int query_max(int jl, int jr, int u = 1)
    {
        if (jl <= tr[u].l && tr[u].r <= jr)
        {
            return tr[u].mx;
        }
        down(u);
        int mid = (tr[u].l + tr[u].r) >> 1;
        int res = -INF;
        if (jl <= mid)
            res = max(res, query_max(jl, jr, u << 1));
        if (jr > mid)
            res = max(res, query_max(jl, jr, u << 1 | 1));
        return res;
    }
} seg_assign;