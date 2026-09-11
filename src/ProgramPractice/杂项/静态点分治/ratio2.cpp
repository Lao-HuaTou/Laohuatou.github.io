// 距离为k的点对是否存在，C++版
// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 一共有m条查询，每条查询给定数字k，打印树上距离为k的点对是否存在
// 1 <= n <= 10^4    1 <= 边权 <= 10^4
// 1 <= m <= 100     1 <= k <= 10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3806
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e4 + 5;
const int mod = 998244353;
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
int q[N];
int ask[N];

int maxk;
bool st[10000001];
void dfs(int u, int f)
{
    siz[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        int w = e[i].w;
        if (v == f || vis[v])
            continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
}
int getCent(int u, int f)
{
    dfs(u, f);
    int half = siz[u] >> 1;
    int find = 0;
    while (!find)
    {
        find = 1;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].to;
            int w = e[i].w;
            if (v == f || vis[v])
                continue;
            if (siz[v] > half)
            {
                f = u;
                u = v;
                find = 0;
                break;
            }
        }
    }
    return u;
}
int all[N];
int cnta, cntc;
int cur[N];
void dfs(int u, int f, int dis)
{
    if(dis>maxk){
        return;
    }
    cur[++cntc] = dis;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        int w = e[i].w;
        if (v == f || vis[v])
            continue;
        dfs(v, u,dis+w);
        
    }
}
void cal(int u)
{
    cnta = 0;
    vis[u] = 1;
    st[0] = 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (!vis[v])
        {
            cntc = 0;
            dfs(v, u, e[i].w);
            for (int i = 1; i <= m;i++){
                if(ask[i])continue;
                for (int j = 1; j <= cntc;j++){
                    if(q[i]-cur[j]>=0){
                        ask[i] |= st[q[i] - cur[j]];
                        // break;
                    }
                }
            }
            for (int j = 1; j <= cntc;j++){
                all[++cnta] = cur[j];
                st[all[cnta]] = 1;
            }
        }
    }
    for (int i = 1; i <= cnta;i++){
        st[all[i]] = 0;
    }
}
void solve(int u)
{

    vis[u] = 1;
    cal(u);
    for (int i = head[u]; i;i=e[i].nxt)
    {
        int v = e[i].to;
        if (!vis[v])
        {
            solve(getCent(v,u));
        }
    }
}
void solve()
{
    cin >> n>>m;
    for (int i = 1, u, v, w; i < n; i++)
    {
        cin >> u >> v >> w;
        add(u, v, w);
        add(v, u, w);
    }
    for (int i = 1; i <= m;i++){
        cin >> q[i];
        maxk = max(maxk, q[i]);
    }
    int cen = getCent(1, 0);
    solve(cen);
    for (int i = 1; i <= m;i++){
        if(ask[i]){
            cout << "AYE\n";

        }
        else {
            cout << "NAY\n";
        }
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