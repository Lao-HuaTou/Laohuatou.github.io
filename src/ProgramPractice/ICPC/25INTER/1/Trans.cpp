#include <bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;

const int N = 5005;
const int INF = 1e18;

int n, m;
vector<pair<int, int>> tree[N];
vector<int> trans[N];
void dfs_up(int u, int p, vector<int> &dp)
{
    for (auto &edge : tree[u])
    {
        int v = edge.first;
        int w = edge.second;
        if (v != p)
        {
            dfs_up(v, u, dp);
            dp[u] = min(dp[u], dp[v] + w);
        }
    }
}

void dfs_down(int u, int p, vector<int> &dp)
{
    for (auto &edge : tree[u])
    {
        int v = edge.first;
        int w = edge.second;
        if (v != p)
        {
            dp[v] = min(dp[v], dp[u] + w);
            dfs_down(v, u, dp);
        }
    }
}

void solve()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
    {
        tree[i].clear();
        trans[i].clear();
    }
    for (int i = 1, u, v, w; i < n; i++)
    {
        cin >> u >> v >> w;
        tree[u].push_back({v, w});
        tree[v].push_back({u, w});
    }

    for (int i = 1, u, v; i <= m; i++)
    {
        cin >> u >> v;
        trans[u].push_back(v);
        trans[v].push_back(u);
    }
    vector<int> dp(n + 1, INF);
    dp[1] = 0;
    dfs_up(1, 0, dp);
    dfs_down(1, 0, dp);
    int last = 0;
    for (int i = 1; i <= n; i++)
        last += dp[i];
    cout << last << endl;

    for (int k = 1; k <= n; k++)
    {
        vector<int> next_dp = dp;
        for (int u = 1; u <= n; u++)
        {
            for (int v : trans[u])
            {
                next_dp[v] = min(next_dp[v], dp[u]);
            }
        }
        dfs_up(1, 0, next_dp);
        dfs_down(1, 0, next_dp);
        int cur = 0;
        for (int i = 1; i <= n; i++)
        {
            cur += next_dp[i];
        }
        cout << cur << endl;
        if (cur == last)
        {
            for (int temk = k + 1; temk <= n; temk++)
            {
                cout << cur << endl;
            }
            break;
        }
        dp = next_dp;
        last = cur;
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    // cin >> tt;
    while (tt--)
        solve();
    return 0;
}