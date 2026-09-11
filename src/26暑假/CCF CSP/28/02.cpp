#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e3 + 5;
const int mod = 998244353;
using namespace std;

int n, T;
struct edge
{
    int to, nxt;
} e[N << 1];
int head[N];
int c;
void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
int p[N], t[N], ans1[N], ans2[N];
// 10 5
// 0 0 0 0 0
// 1 2 3 2 10

// 1 1 1 1 1
// 10 9 8 9 1
int mt = 0;
void dfs(int u, int cur)
{
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        ans1[v] = cur;
        mt = max(mt, cur + t[v] - 1);
        dfs(v, cur + t[v]);
    }
}
void solve()
{
    cin >> T >> n;
    ans1[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        cin >> p[i];
        add(p[i], i);
    }
    for (int i = 1; i <= n; i++)
    {
        cin >> t[i];
    }
    dfs(0, 1);
    for (int i = 1; i <= n; i++)
    {
        cout << ans1[i] << " ";
    }
    cout << endl;
    if (mt > T)
    {
        return;
    }
    for (int i = 1; i <= n;i++){
        ans2[i] = T - t[i] + 1;
    }
    for (int i = n; i >= 1;i--){
        if(p[i]!=0){
            ans2[p[i]] = min(ans2[p[i]], ans2[i] - t[p[i]]);
        }
    }
    for (int i = 1; i <= n; i++)
    {
        cout << ans2[i] << " ";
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
