// 聪聪可可，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 如果点对(u, v)的简单路径权值和能被3整除，则称这个点对是合法的
// 认为点对(x, x)的简单路径权值和是0，并且认为(x, y)和(y, x)是不同的点对
// 打印(合法点对的数量 / 点对的总数量)的最简分数形式
// 1 <= n、边权 <= 2 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P2634
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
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
int vis[N];

void dfs(int u, int f)
{
    siz[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        int w = e[i].w;
        if (v == f || vis[v])
            continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
}
int getCent(int u, int f)
{
    dfs(u, f);
    int half = siz[u] >> 1;
    int find = 0;
    while (!find)
    {
        find = 1;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].to;
            int w = e[i].w;
            if (v == f || vis[v])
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
int all[3];
int cur[3];
void dfs(int u, int f, int dis)
{
    cur[dis % 3]++;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        int w = e[i].w;
        if (v == f || vis[v])
            continue;
        dfs(v, u, dis + w);
    }
}
int cal(int u)
{
    memset(all, 0, sizeof(all));
    int ans = 1;

    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        int w = e[i].w;
        if (vis[v])
            continue;
        cur[0] = cur[1] = cur[2] = 0;
        dfs(v, u, w % 3);
        ans += all[0] * cur[0] * 2 + all[1] * cur[2] * 2 + all[2] * cur[1] * 2;
        ans += cur[0] * 2;
        all[0] += cur[0];
        all[1] += cur[1];
        all[2] += cur[2];
    }
    return ans;
}
int solve(int u)
{
    int ans = 0;
    vis[u] = 1;
    ans += cal(u);
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        int w = e[i].w;
        if (vis[v])
            continue;
        ans += solve(getCent(v, u));
    }
    return ans;
}
void solve()
{
    cin >> n;
    for (int i = 1, u, v, w; i < n; i++)
    {
        cin >> u >> v >> w;
        add(u, v, w);
        add(v, u, w);
    }
    int cc = getCent(1, 0);
    int a = solve(cc);
    int b = n * n;
    int g = __gcd(a, b);
    a /= g;
    b /= g;
    cout << a << '/' << b << endl;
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