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
int sum;
// struct edge
// {
//     int to, nxt;
// } e[N << 1];

// int head[N];
// int siz[N];
// int c = 0;

// void add(int u, int v)
// {
//     e[++c] = {v, head[u]};
//     head[u] = c;
// }
vector<pii> adj[N];
void dfs1(int u, int f)
{
    // for (int i = head[u]; i; i = e[i].nxt)
    // {
    //     int v = e[i].to;
    //     if (v == f)
    //         continue;
    //     dfs1(v, u);
    //     siz[u] += siz[v];
    //     sum[u] += sum[v] + siz[v];
    // }
    for (auto [v, w] : adj[u])
    {
        if (v == f)
            continue;
        if (w == 1)
            sum++;
        dfs1(v, u);
    }
}
void dfs(int u, int f)
{
    // for (int i = head[u]; i; i = e[i].nxt)
    // {
    //     int v = e[i].to;
    //     if (v == f)
    //         continue;
    //     dp[v] = dp[u] - siz[v] + n - siz[v];
    //     dfs(v, u);
    // }
    for (auto [v, w] : adj[u])
    {
        if (v == f)
            continue;
        if (w == 1)
            dp[v] = dp[u] - 1;
        else
            dp[v] = dp[u] + 1;
        dfs(v, u);
    }
}
void solve()
{
    cin >> n;
    int u, v;
    // for (int i = 1; i <= n; i++)
    // {
    //     siz[i] = 1;
    //     sum[i] = 1;
    // }
    for (int i = 1; i < n; i++)
    {
        cin >> u >> v;
        // add(u, v);
        // // add(v, u);
        adj[u].push_back({v, 0});
        adj[v].push_back({u, 1});
    }
    dfs1(1, 0);
    dp[1] = sum;
    dfs(1, 0);
    int ansid = 1;
    int cur = dp[1];
    vector<int> ans;
    ans.push_back(1);
    for (int i = 2; i <= n; i++)
    {
        if (dp[i] < cur)
        {
            ansid = i;
            cur = dp[i];
            ans.clear();
            ans.push_back(i);
        }
        else if (dp[i] == cur)
        {
            ans.push_back(i);
        }
        // cout<<dp[i]<<endl;
    }
    cout << cur << endl;
    for (auto x : ans)
    {
        cout << x << ' ';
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
