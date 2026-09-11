#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 5e5 + 5;
const int mod = 998244353;
const int modd = 4294967296;
const int INF = 1e18;
using namespace std;

int n, m, k;
struct edge
{
    int to, nxt,w;

} e[N<<1];
int head[N];
int c;
int dist[N][2];
void add(int u, int v)
{
    e[++c] = {v, head[u],1};
    head[u] = c;
}
// void dfs(int u,int cur){
//     vis[u][cur] = true;

//     for (int i = head[u]; i != 0; i = e[i].nxt)
//     {
//         int v = e[i].to;
//         int next = cur ^ 1;
//         if (!vis[v][next])
//         {
//             dfs(v, next);
//         }
//     }
// }
struct Node
{
    int d, u, cur;
    bool operator<(const Node &o) const
    {
        return d > o.d;
    }
};
void dijkstra(int start)
{
    priority_queue<Node> pq;
    dist[start][0] = 0;
    pq.push({0, start, 0});

    while (!pq.empty())
    {
        auto [d, u, cur] = pq.top();
        pq.pop();
        if (d > dist[u][cur])
            continue;
        for (int i = head[u]; i != 0; i = e[i].nxt)
        {
            int v = e[i].to;
            int w = e[i].w;
            int next = cur ^ 1;
            if (dist[u][cur] + w < dist[v][next])
            {
                dist[v][next] = dist[u][cur] + w;
                pq.push({dist[v][next], v, next});
            }
        }
    }
}
void solve()
{
    c = 0;
    cin >> n >> m >> k;
    for (int i = 0; i <= n;i++){
        head[i] = 0;
        dist[i][0] = dist[i][1] = INF;
    }
    int u, v;
    for (int i = 1; i <= m;i++){
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    //0 偶数 1奇数
    dijkstra(1);
    vector<int> ans(n + 1, 0);
    // if(k&1){
    //     for (int i = 2; i <= n;i++){
    //         if(dist[i][1]==INF){
    //             ans[i] = -1;
    //             continue;
    //         }
    //         ans[i] = (k - 1 + dist[i][1]) / k * k;
    //     }
        
    // }
    // else 
    // {
    //     for (int i = 2; i <= n; i++)
    //     {
    //         if (dist[i][0] == INF)
    //         {
    //             ans[i] = -1;
    //             continue;
    //         }
    //         ans[i] = (k - 1 + dist[i][0]) / k * k;
    //     }
    // }
    for (int i = 2; i <= n;i++){
        int res = INF;
        if (k & 1)
        {
            if (dist[i][0] != INF)
            {
                int tt = (dist[i][0] + k - 1) / k;
                if (tt & 1)
                    tt++;
                res = min(res, tt * k);
            }
            if (dist[i][1] != INF)
            {
                int tt = (dist[i][1] + k - 1) / k;
                if (!(tt & 1))
                    tt++;
                res = min(res, tt * k);
            }
            ans[i] = (res == INF) ? -1 : res;
        }
        else
        {
            if (dist[i][0] == INF)
            {
                ans[i] = -1;
            }
            else
            {
                ans[i] = (dist[i][0] + k - 1) / k * k;
            }
        }
    }
        for (int i = 1; i <= n; i++)
        {
            cout << ans[i] << " ";
        }
    cout<<endl;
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
