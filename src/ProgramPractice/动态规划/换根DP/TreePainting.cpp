#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e6 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int dp[N];
int sum[N];
struct edge
{
    int to, nxt;
} e[N << 1];

int head[N];
int siz[N];
int c = 0;

void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
void dfs1(int u, int f)
{
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        dfs1(v, u);
        siz[u] += siz[v];
        sum[u] += sum[v] + siz[v];
    }
}
void dfs(int u, int f)
{
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        dp[v] = dp[u] - siz[v] + n - siz[v];
        dfs(v, u);
    }
}
void solve()
{
    cin >> n;
    int u, v;
    for (int i = 1; i <= n; i++)
    {
        siz[i] = 1;
        sum[i] = 1;
    }
    for (int i = 1; i < n; i++)
    {
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dfs1(1, 0);
    dp[1] = sum[1];
    dfs(1, 0);
    int ansid = 1, ans = dp[1];
    for (int i = 2; i <= n; i++)
    {
        if (dp[i] > ans)
        {
            ansid = i;
            ans = dp[i];
        }
    }
    cout << ansid;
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
