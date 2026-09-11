#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
const int N = 1e5 + 5;
using namespace std;

int n;
vector<int> adj[N];
int sz[N];
vector<int> cents;
void get_cents(int u, int p)
{
    sz[u] = 1;
    int max_sub = 0;
    for (int v : adj[u])
    {
        if (v == p)
            continue;
        get_cents(v, u);
        sz[u] += sz[v];
        max_sub = max(max_sub, sz[v]);
    }
    max_sub = max(max_sub, n - sz[u]);
    if (max_sub <= n / 2)
    {
        cents.push_back(u);
    }
}

int leaf, leaf_p;
void get_leaf(int u, int p)
{
    bool is_leaf = true;
    for (int v : adj[u])
    {
        if (v == p)
            continue;
        is_leaf = false;
        get_leaf(v, u);
    }
    if (is_leaf)
    {
        leaf = u;
        leaf_p = p;
    }
}

void solve()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        adj[i].clear();
    }
    cents.clear();
    int u, v;
    for (int i = 1; i <= n - 1; i++)
    {
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    get_cents(1, 0);

    if (cents.size() == 1)
    {
        int x = 1;
        int y = adj[1][0];
        cout << x << " " << y << endl;
        cout << x << " " << y << endl;
    }
    else
    {
        int c1 = cents[0];
        int c2 = cents[1];
        get_leaf(c2, c1);
        cout << leaf_p << " " << leaf << endl;
        cout << c1 << " " << leaf << endl;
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