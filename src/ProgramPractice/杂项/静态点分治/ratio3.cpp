// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，要求找到路径权值和等于k的简单路径，并且边的数量最小
// 打印这个最小的边数，如果不存在路径权值和等于k的简单路径，那么打印-1
// 注意，本题给定的点的编号从0开始
// 测试链接 : https://www.luogu.com.cn/problem/P4149
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
using namespace std;

int n, m, k;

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
    bool find = 0;
    int half = siz[u] >> 1;
    while (!find)
    {
        find = 1;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].to;
            if (f == v || vis[v])
                continue;
            // int w = e[i].w;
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
int dp[N]; // the minimum cnt segs with length of i
int cnta, cntc;
pii cur[N];

pii all[N];

// int ans = -1;
void dfs(int u, int f, int dis, int car)
{
    if (dis > k)
        return;
    // dp[dis] = min(dp[dis], car);
    // int cntc = 0;
    // dp[0] = 0;
    cur[++cntc] = {dis, car};
    int ans = INF;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (f == v || vis[v])
            continue;
        int w = e[i].w;
        dfs(v, u, dis + w, car + 1);
    }
}
int cal(int u)
{
    vis[u] = 1;
    cnta = 0;
    dp[0] = 0;
    int ans = INF;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (vis[v])
            continue;
        cntc = 0;
        dfs(v, u, e[i].w, 1);
        for (int i = 1; i <= cntc; i++)
        {
            ans = min(ans, dp[k - cur[i].first] + cur[i].second);
        }
        for (int i = 1; i <= cntc; i++)
        {
            all[++cnta] = cur[i];
            dp[all[cnta].first] = min(dp[all[cnta].first], cur[i].second);
        }
    }
    for (int i = 1; i <= cnta; i++)
    {
        dp[all[i].first] = INF;
    }
    return ans;
}
int solve(int u)
{
    vis[u] = 1;
    int ans = cal(u);
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (!vis[v])
        {
            ans = min(ans, solve(getCent(v, u)));
        }
    }

    return ans;
}
void solve()
{
    cin >> n >> k;
    fill(dp, dp + N, INF);
    for (int i = 1, u, v, w; i < n; i++)
    {
        cin >> u >> v >> w;
        u++, v++;
        add(u, v, w);
        add(v, u, w);
    }
    int cc = getCent(1, 0);
    int ans = solve(cc);
    if (ans == INF)
    {
        ans = -1;
    }
    cout << ans << endl;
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