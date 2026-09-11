#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int a[N];
int total;
struct edge
{
    int to, nxt, w;
} e[N << 1];

int cnt[N];
int head[N];
int c = 0;
int sz[N];
int id[N];

void add(int u, int v, int w)
{
    e[++c] = {v, head[u], w};
    head[u] = c;
}
int best = 1e18;
int center;

// 树的重心第一种求解方式
// 以某个节点为根时，最大子树的节点数最少，那么这个节点是重心
void dfs(int u, int f)
{
    sz[u] = cnt[u];
    int sub = 0;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        dfs(v, u);
        sz[u] += sz[v];
        sub = max(sub, sz[v]);
    }
    sub = max(sub, total - sz[u]);
    if (sub < best)
    {
        best = sub;
        center = u;
    }
}
int pth[N];
void dfs2(int u, int f)
{
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        pth[v] = pth[u] + e[i].w;
        dfs2(v, u);
    }
}

void solve()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        cin >> cnt[i];
        total += cnt[i];
    }
    int u, v, w;
    for (int i = 1; i <= n - 1; i++)
    {
        cin >> u >> v >> w;
        add(u, v, w);
        add(v, u, w);
    }
    dfs(1, 0);
    pth[center] = 0;
    dfs2(center, 0);
    int ans = 0;
    for (int i = 1; i <= n; i++)
    {
        ans += pth[i] * cnt[i];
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
