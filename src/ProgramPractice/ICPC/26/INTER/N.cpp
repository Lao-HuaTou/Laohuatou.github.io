#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e6 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
const int INF = -1e9;
struct Fenwick
{
    vector<int> tree;
    int n;
    void init(int _n)
    {
        n = _n;
        tree.assign(n + 1, INF);
    }
    void update(int i, int val)
    {
        for (; i <= n; i += i & -i)
        {
            tree[i] = max(tree[i], val);
        }
    }
    // 查询前缀 [1, i] 的最大值
    int query(int i)
    {
        int res = INF;
        for (; i > 0; i -= i & -i)
        {
            res = max(res, tree[i]);
        }
        return res;
    }
};
int R, Y, B, U[N], V[N];
vector<int> UV[N];
vector<int> VU[N];
Fenwick Ut[N];
Fenwick Vt[N];
int dp[N];
void solve()
{
    cin >> n;
    for (int i = 1, r, y, b; i <= n;i++){
        cin >> r >> y >> b;
        // cin >> r >> y >> b;
        R += r;
        Y += y;
        B += b;
        U[i] = R - Y;
        V[i] = R - B;
    }
    for (int i = 0; i <= n;i++){
        int u = U[i] + n;
        int v = V[i] + n;
        UV[u].push_back(v);
        VU[v].push_back(u);
    }
    for (int i = 0; i <= 2*n;i++){
        if(!UV[i].empty()){
            sort(UV[i].begin(), UV[i].end());
            UV[i].erase(unique(UV[i].begin(), UV[i].end()), UV[i].end());
            Ut[i].init(UV[i].size());
        }
        if (!VU[i].empty())
        {
            sort(VU[i].begin(), VU[i].end());
            VU[i].erase(unique(VU[i].begin(), VU[i].end()), VU[i].end());
            Vt[i].init(VU[i].size());
        }
    }
    dp[0] = 0;
    int v0 = V[0] + n;
    int u0 = U[0] + n;
    int pv0 = lower_bound(UV[u0].begin(), UV[u0].end(), v0)-UV[u0].begin()+1;
    int pu0 = lower_bound(VU[v0].begin(), VU[v0].end(), u0) - VU[v0].begin()+1;
    Ut[u0].update(pv0, 0);
    Vt[v0].update(pu0, 0);
    for (int i = 1; i <= n;i++){
        dp[i] = dp[i - 1];
        if (U[0] <= U[i] && V[0] <= V[i])
        {
            dp[i] = max(i, dp[i]);
        }
        int v = V[i] + n;
        int u = U[i] + n;
        int pv = upper_bound(UV[u].begin(), UV[u].end(), v) - UV[u].begin();
        if(pv>0){
            int tem = Ut[u].query(pv);
            dp[i] = max(dp[i], tem+i);
        }
        int pu = upper_bound(VU[v].begin(), VU[v].end(), u) - VU[v].begin();
        if (pu > 0)
        {
            int tem = Vt[v].query(pu);
            dp[i] = max(dp[i], tem+i);
        }
        int ppv = lower_bound(UV[u].begin(), UV[u].end(), v) - UV[u].begin() +1;
        int ppu = lower_bound(VU[v].begin(), VU[v].end(), u) - VU[v].begin()+1;
        Ut[u].update(ppv, dp[i]-i);
        Vt[v].update(ppu, dp[i]-i);
    }
    cout << dp[n];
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