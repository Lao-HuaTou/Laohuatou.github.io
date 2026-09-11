#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
using namespace std;
#define int long long
#define pii pair<int, int>
const int inf = 1e18;
const int mod = 998244353;

void dfs(int u, int f, vector<vector<int>> &edge, vector<int> &a, vector<vector<int>> &dp)
{
    int sum = 0;
    for (auto v : edge[u])
    {
        if (v == f)
            continue;
        dfs(v, u, edge, a, dp);
        sum += dp[v][0];
    }
    int ma1, ma2;
    ma1 = ma2 = -inf;
    /*
    u:
    1.闭合，u可为右端点（son-----u）ok，中间点（son1--u--son2）ok,孤立点ok
    2.不闭合，u可为左端点（u-----inf）ok，中间点（son---u----inf）ok
    */
    dp[u][0] = max(dp[u][0], sum);        // u闭合，孤立点
    dp[u][1] = max(dp[u][1], sum + a[u]); // u不闭合，u当作左端点
    dp[u][2] = max(dp[u][2], sum - a[u]); // u不闭合，u当作左端点
    for (auto v : edge[u])
    {
        if (v == f)
            continue;
        dp[u][0] = max(dp[u][0], sum - dp[v][0] + dp[v][1] - a[u]); // u闭合，当作右端点
        dp[u][0] = max(dp[u][0], sum - dp[v][0] + dp[v][2] + a[u]); // u闭合，当作右端点
        dp[u][1] = max(dp[u][1], sum - dp[v][0] + dp[v][1]);        // u不闭合，中间点
        dp[u][2] = max(dp[u][2], sum - dp[v][0] + dp[v][2]);        // u不闭合，中间点
        ma1 = max(ma1, dp[v][1] - dp[v][0]);                        // u闭合，中间点//son1
        ma2 = max(ma2, dp[v][2] - dp[v][0]);                        // u闭合，中间点//son2
    }
    dp[u][0] = max(dp[u][0], sum + ma1 + ma2);
}

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<vector<int>> edge(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    vector<vector<int>> dp(n + 1, vector<int>(3, -inf));
    dfs(1, 0, edge, a, dp);
    cout << dp[1][0] << '\n';
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1; // cin >> t;
    while (t--)
        solve();
}