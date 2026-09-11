// 距离<=k的点对数量，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，求出树上两点距离<=k的点对数量
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是同一个点对
// 测试链接 : https://www.luogu.com.cn/problem/P4178
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
using namespace std;

int n, l, w;

struct edge
{
    int to, nxt, w;
} e[N << 1];

int head[N];
int c = 0;

// void add(int u, int v)
// {
//     e[++c] = {v, head[u]};
//     head[u] = c;
// }
void add(int u, int v, int w)
{
    e[++c] = {v, head[u], w};
    head[u] = c;
}
int siz[N];
bool vis[N];

void dfs(int u, int f)
{
    siz[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (f == v || vis[v])
            continue;
        // int w = e[i].w;
        dfs(v, u);
        siz[u] += siz[v];
    }
}
int getCent(int u, int f)
{
    dfs(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find)
    {
        find = true;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].to;
            if (f == v || vis[v])
                continue;
            if (siz[v] > half)
            {
                f = u;
                u = v;
                find = 0;
                break;
            }
        }
    }
    return u;
}
// int dp[N];
int cnta;
vector<pii> all;
struct fen
{
    int tree[N];
    int lowbit(int i)
    {
        return i & -i;
    }

    void add(int i, int v)
    {
        i++;
        while (i <= l + 1)
        {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    int sum(int i)
    {
        i++;
        int ret = 0;
        while (i > 0)
        {
            ret += tree[i];
            i -= lowbit(i);
        }
        return ret;
    }
} fen;
void dfs(int u, int f, int dis, int ed)
{
    if (dis > w || ed > l)
        return;
    all.push_back({dis, ed});

    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (f == v || vis[v])
            continue;
        int w = e[i].w;
        dfs(v, u, dis + w, ed + 1);
    }
}
int cal(int u, int dis, int ed)
{
    int ans = 0;
    all.clear();

    dfs(u, 0, dis, ed);
    sort(all.begin(), all.end());
    for (auto [s, c] : all)
    {
        fen.add(c, 1);
    }
    int le = 0, r = all.size() - 1;
    while (le < r)
    {
        if (all[le].first + all[r].first <= w)
        {
            // ans += r - l;
            fen.add(all[le].second, -1);
            ans += fen.sum(l - all[le].second);
            le++;
        }
        else
        {
            fen.add(all[r].second, -1);
            r--;
        }
    }
    while (le <= r)
    {
        fen.add(all[le].second, -1);
        le++;
    }
    return ans;
}
int solve(int u)
{
    // cnta = 0;

    vis[u] = 1;
    int ans = cal(u, 0, 0);
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (vis[v])
            continue;
        int w = e[i].w;
        ans -= cal(v, w, 1);
        ans += solve(getCent(v, u));
    }
    return ans;
}
void solve()
{
    cin >> n >> l >> w;
    // fill(dp, dp + N, INF);
    for (int i = 2, p, w; i <= n; i++)
    {
        cin >> p >> w;
        // u++, v++;
        add(i, p, w);
        add(p, i, w);
    }
    cout << solve(getCent(1, 0));
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    // cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}