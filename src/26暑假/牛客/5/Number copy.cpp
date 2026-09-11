#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e6 + 5;
const int mod = 998244353;
using namespace std;

int n, b;
int q[N];
int r[N];
int a[N];
int d[N];

void solve()
{
    cin >> b;
    if (b & 1 || b < 4)
    {
        cout << "-1\n";
        return;
    }
    if(b==4){
        cout << "2 1 0 3\n";
        cout << "0 3 1 2\n";
        cout << "3 0 2 1\n";
        return ;
    }
    int n = b / 2;
    for (int i = 0; i < b;i++){
        a[i] = (i < n) ? 1 : 0;
    }
    vector<pii> adj[2];
    a[1] = 0;
    a[n+1] = 1;
    for (int i = 0; i < b;i++){
        q[i] = (i + b - 2) % b;
        int sum = q[i] + i + a[i];
        r[i] = sum % b;
        d[i] = sum / b;
        adj[a[i]].push_back({d[i],i});
    }
    vector<int> path;
    auto dfs = [&](auto &self, int u) -> void
    {
        while (!adj[u].empty())
        {
            auto [v, edge] = adj[u].back();
            adj[u].pop_back();

            // 递归访问下一个节点
            self(self, v);

            // 回溯时记录边，这样天然就是倒序的
            path.push_back(edge);
        }
    };
    // 算式的最右侧（最低位）不接受进位，所以从节点 0 出发
    dfs(dfs, 0);
    for (int i = 0; i < b; ++i)
    {
        cout << path[i] << " ";
    }
    cout << "\n";

    for (int i = 0; i < b; ++i)
    {
        cout << q[path[i]] << " ";
    }
    cout << "\n";

    for (int i = 0; i < b; ++i)
    {
        cout << r[path[i]] << " ";
    }
    cout << "\n";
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
