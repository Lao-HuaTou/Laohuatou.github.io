#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int dp[N][23];
int sum[N][23];
struct edge
{
    int to, nxt;
} e[N << 1];

int head[N];
int siz[N];
int c = 0;
// int a[N];
void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
// vector<pii> adj[N];
void dfs1(int u, int f)
{
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        dfs1(v, u);
        for (int j = 1; j <= k; j++)
        {
            sum[u][j] += sum[v][j - 1];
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
        dp[v][0] = sum[v][0];
        for (int j = 1; j <= k; j++)
        {
            if (j == 1)
            {
                dp[v][j] = sum[v][j] + sum[u][j - 1];
            }
            else
            {
                dp[v][j] = sum[v][j] + dp[u][j - 1] - sum[v][j - 2];
            }
        }
        dfs(v, u);
    }
}
void solve()
{
    cin >> n >> k;
    int u, v;
    for (int i = 1; i <= n; i++)
    {
        siz[i] = 1;
        // sum[i] = 1;
    }
    for (int i = 1; i < n; i++)
    {
        cin >> u >> v;
        add(u, v);
        add(v, u);
        // adj[u].push_back({v, 0});
        // adj[v].push_back({u, 1});
    }
    for (int i = 1; i <= n; i++)
        cin >> sum[i][0];
    dfs1(1, 0);
    for (int i = 0; i <= k; i++)
    {
        dp[1][i] = sum[1][i];
    }
    dfs(1, 0);
    for (int i = 1; i <= n; i++)
    {
        int ans = 0;
        for (int j = 0; j <= k; ++j)
        {
            ans += dp[i][j];
        }
        cout << ans << endl;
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
