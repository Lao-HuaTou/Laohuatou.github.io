// 一共有n个节点，给定n-1条边，每条边的权值为1，所有节点组成一棵树
// 一共有m条查询，格式 x k : 打印有多少点与x的距离恰好为k
// 1 <= n、m <= 10^5
// 0 <= k < n
// 测试链接 : https://www.luogu.com.cn/problem/P6626
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
using namespace std;

int n, m;

struct edge
{
    int to, nxt;
} e[N << 1];

int head[N];
int c = 0;

void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}

int siz[N];
bool vis[N];

vector<pii> que[N];
int ans[N];
int nodeCnt[N];
int maxEdge;

struct Node
{
    int need, id;
} arr[N];
int cnta;

void dfs(int u, int f)
{
    siz[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (f == v || vis[v])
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

// 收集当前连通块内特定距离的点和相关查询
void dfs(int u, int f, int dis)
{
    nodeCnt[dis]++;
    maxEdge = max(maxEdge, dis);

    // 如果这个点身上绑了查询，把可能在这个连通块里匹配的查询存下来
    for (auto [k, id] : que[u])
    {
        if (k >= dis)
        {
            arr[++cnta] = {k - dis, id};
        }
    }

    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (f == v || vis[v])
            continue;
        dfs(v, u, dis + 1);
    }
}

void cal(int u, int dis, int effect)
{
    cnta = 0;
    maxEdge = 0;
    dfs(u, 0, dis);

    for (int i = 1; i <= cnta; i++)
    {
        ans[arr[i].id] += nodeCnt[arr[i].need] * effect;
    }
    for (int i = 0; i <= maxEdge; i++)
    {
        nodeCnt[i] = 0;
    }
}

void solve(int u)
{
    vis[u] = 1;
    cal(u, 0, 1);
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (vis[v])
            continue;
        cal(v, 1, -1);
        solve(getCent(v, u));
    }
}

void solve()
{
    cin >> n >> m;
    c = 0;
    for (int i = 1; i <= n; i++)
    {
        head[i] = 0;
        vis[i] = 0;
        que[i].clear();
    }
    for (int i = 1; i <= m; i++)
    {
        ans[i] = 0;
    }
    for (int i = 1, u, v; i < n; i++)
    {
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    for (int i = 1, x, k; i <= m; i++)
    {
        cin >> x >> k;
        que[x].push_back({k, i});
    }
    int cc = getCent(1, 0);
    solve(cc);
    for (int i = 1; i <= m; i++)
    {
        cout << ans[i] << endl;
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}