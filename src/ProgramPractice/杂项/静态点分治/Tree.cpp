// 距离<=k的点对数量，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，求出树上两点距离<=k的点对数量
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是同一个点对
// 测试链接 : https://www.luogu.com.cn/problem/P4178
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
using namespace std;

int n, m, k;

struct edge
{
    int to, nxt, w;
} e[N << 1];

int head[N];
int c = 0;

// void add(int u, int v)
// {
//     e[++c] = {v, head[u]};
//     head[u] = c;
// }
void add(int u, int v, int w)
{
    e[++c] = {v, head[u], w};
    head[u] = c;
}
int siz[N];
bool vis[N];

void dfs(int u, int f)
{
    siz[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (f == v || vis[v])
            continue;
        // int w = e[i].w;
        dfs(v, u);
        siz[u] += siz[v];
    }
}
int getCent(int u, int f)
{
    dfs(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while(!find){
        find = true;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].to;
            if (f == v || vis[v])
                continue;
            if(siz[v]>half){
                f = u;
                u = v;
                find = 0;
                break;
            }
        }
    }
    return u;
}
// int dp[N];
int cnta;
vector<int> all;
// pii cur[N];

// pii all[N];

// int ans = -1;
void dfs(int u, int f, int dis)
{
    if(dis>k)
        return;
    all.push_back(dis);
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (f == v || vis[v])
            continue;
        int w = e[i].w;
        dfs(v, u, dis + w);
    }
}
int cal(int u,int dis)
{
    // vis[u] = 1;
    int ans = 0;
    all.clear();
    dfs(u, 0, dis);
    sort(all.begin(), all.end());
    int l = 0, r = all.size() - 1;
    while(l<r){
        if(all[l]+all[r]<=k){
            ans += r - l;
            l++;
        }
        else {
            r--;
        }
    }
    return ans;
}
int solve(int u)
{
    cnta = 0;
    vis[u] = true;
    int ans=cal(u,0);
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (vis[v])
            continue;
        ans -= cal(v, e[i].w);
        ans += solve(getCent(v, u));

    }
    return ans;
}
void solve()
{
    cin >> n ;
    // fill(dp, dp + N, INF);
    for (int i = 1, u, v, w; i < n; i++)
    {
        cin >> u >> v >> w;
        // u++, v++;
        add(u, v, w);
        add(v, u, w);
    }
    cin >> k;
    int cc = getCent(1, 0);
    int ans = solve(cc);
    cout << ans;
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