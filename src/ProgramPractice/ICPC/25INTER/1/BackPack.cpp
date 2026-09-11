#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, V,t;
int a[N];
struct edge{
    int to, nxt, w;
} e[N<<1];
int head[N];
int c=0;
void add(int u,int v,int w){
    e[++c] = {v, head[u], w};
    head[u] = c;
}
struct value{
    int cnt = 0, carry = 0;
    bool operator<(const value&o)const{
        if(cnt==o.cnt)
            return carry < o.carry;
        return cnt < o.cnt;
    }
};
void build(){
    for (int i = 0; i <= n;i++){
        head[i] = 0;
    }
    c = 0;
}
void solve()
{
    cin >> n >> m >> V >> t;
    build();
    for (int i = 1, u, v, w; i <= m; i++)
    {
        cin >> u >> v >> w;
        add(u, v, w);
        add(v, u, w);
    }
    struct Node
    {
        int u, cnt, carry;
        bool operator>(const Node &o) const
        {
            if (cnt == o.cnt)
                return carry > o.carry;
            return cnt > o.cnt;
        }
    };
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    const int INF = 1e18;
    vector<value> dis(n + 1, {INF, INF});
    dis[t] = {1, 0};
    pq.push({t, 1, 0});
    while(!pq.empty()){
        auto [u, cnt, carry] = pq.top();
        pq.pop();

        for (int i = head[u]; i;i=e[i].nxt){
            int v = e[i].to;
            int w = e[i].w;
            int nxt_cnt = cnt;
            int nxt_carry = carry + w;
            if(nxt_carry>V){
                nxt_cnt++;
                nxt_carry = w;
            }
            if (nxt_cnt < dis[v].cnt || (nxt_cnt == dis[v].cnt && nxt_carry < dis[v].carry))
            {
                dis[v] = {nxt_cnt, nxt_carry};
                pq.push({v, nxt_cnt, nxt_carry});
            }
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (dis[i].cnt == INF)
        {
            cout << -1 << " ";
        }
        else
        {
            cout << dis[i].cnt << " ";
        }
    }
    cout << endl;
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