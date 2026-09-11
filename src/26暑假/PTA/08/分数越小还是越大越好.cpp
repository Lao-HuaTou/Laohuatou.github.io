#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e3 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
struct dot
{
    int deg, pos;
    bool operator<(const dot &x) const
    {
        return deg < x.deg;
    }
    dot() : deg(0), pos(0) {}
} d[N];

struct edge
{
    int to, nxt;
} e[N << 1];

int head[N];
int c = 0;
int id[N];
bool in[N];
int f[N][N];

void build()
{
    for (int i = 0; i <= n; i++)
    {
        head[i] = 0;
        d[i].deg = 0;
        d[i].pos = i;
    }
    c = 0;
}
void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
void dfs(int r, int u, int p, int cur)
{
    in[id[u]] = true;
    while (in[cur])
    {
        cur++;
    }
    f[r][u] = cur;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v != p)
        {
            dfs(r, v, u, cur);
        }
    }
    in[id[u]] = false;
}
int get()
{
    int res = 0;
    for (int i = 0; i <= n; i++)
        in[i] = false;
    for (int i = 1; i <= n; i++)
    {
        dfs(i, i, 0, 0);
    }
    for (int u = 1; u <= n; u++)
    {
        for (int v = u; v <= n; v++)
        {
            res += f[u][v];
        }
    }
    return res;
}
void solve()
{
    cin >> n;
    build();
    int u, v;
    for (int i = 1; i < n; i++)
    {
        cin >> u >> v;
        d[u].deg++;
        d[v].deg++;
        add(u, v);
        add(v, u);
    }
    sort(d + 1, d + 1 + n);
    int cur = 0;
    for (int i = 1; i <= n; i++)
    {
        id[d[i].pos] = cur;
        cur++;
    }
    int ans1 = get();
    cur = n - 1;
    for (int i = 1; i <= n; i++)
    {
        id[d[i].pos] = cur;
        cur--;
    }
    int ans2 = get();
    cout << ans1 << " " << ans2 << endl;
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