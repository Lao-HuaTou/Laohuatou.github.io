#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 5e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int ans[N];
struct edge
{
    int to, nxt;
} e[N << 1];

int head[N];
int siz[N];
int maxsub[N];
int in1[N];
int in2[N];
int out[N], choose[N];
int c = 0;
// int a[N];
void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
void dfs1(int u, int f)
{
    siz[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (siz[maxsub[u]] < siz[v])
        {
            maxsub[u] = v;
        }
        int in = siz[v] <= n / 2 ? siz[v] : in1[v];
        if (in > in1[u])
        {
            in2[u] = in1[u];
            in1[u] = in;
            choose[u] = v;
        }
        else if (in > in2[u])
        {
            in2[u] = in;
        }
    }
}
void dfs(int u, int f)
{
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        if (n - siz[v] <= n / 2)
        {
            out[v] = n - siz[v];
        }
        else if (v != choose[u])
        {
            out[v] = max(in1[u], out[u]);
        }
        else
        {
            out[v] = max(in2[u], out[u]);
        }
        dfs(v, u);
    }
}
bool ck(int u)
{
    if (siz[maxsub[u]] > n / 2)
    {
        return siz[maxsub[u]] - in1[maxsub[u]] <= n / 2;
    }
    if (n - siz[u] > n / 2)
    {
        return n - siz[u] - out[u] <= n / 2;
    }
    return 1;
}
void solve()
{
    cin >> n;
    int u, v;
    for (int i = 1; i < n; i++)
    {
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dfs1(1, 0);
    dfs(1, 0);
    for (int i = 1; i <= n; i++)
    {
        ans[i] = ck(i) ? 1 : 0;
    }
    for (int i = 1; i <= n; i++)
    {
        cout << ans[i] << ' ';
    }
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
