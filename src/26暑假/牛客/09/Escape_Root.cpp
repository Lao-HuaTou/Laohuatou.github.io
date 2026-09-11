#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int a[N];
struct edge
{
    int to, nxt;

} e[N << 1];
struct dot
{
    int s, pos;
    int id;
} d[N];

int head[N];
int c = 0;
int id[N];

void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
int dep[N];
void dfs(int u, int p)
{
    dep[u] = dep[p] + 1;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == p)
            continue;
        dfs(v, u);
    }
}


vector<pii> st[N];//在u出生的c id的人
map<int, int> mp[N]; // dot  c  id  在点u C为c id为id 没有加上 有了死
void dfs2(int u, int p)
{
    vector<int> dead;//当前节点要死的
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == p)
            continue;
        dfs2(v, u);
        if (mp[v].size() > mp[u].size())
        {
            swap(mp[u], mp[v]);
        }
        for (auto &p : mp[v])
        {
            int C = p.first;
            int p_id = p.second;
            if (mp[u].count(C))
            {
                dead.push_back(C);
            }
            else
            {
                mp[u][C] = p_id;
            }
        }
        mp[v].clear();
    }
    for (auto &p : st[u])//处理新生儿
    {
        int C = p.first;
        int p_id = p.second;
        if (mp[u].count(C))
        {
            dead.push_back(C);
        }
        else
        {
            mp[u][C] = p_id;
        }
    }
    for (int C : dead)
    {
        mp[u].erase(C);
    }
}

void solve()
{
    cin >> n >> m;
    int u, v;
    for (int i = 1; i < n; i++)
    {
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dep[0] = 0;
    dfs(1, 0);
    for (int i = 1; i <= m; i++)
    {
        cin >> d[i].pos >> d[i].s;
        d[i].id = i;
        int C = d[i].s + dep[d[i].pos];
        st[d[i].pos].push_back({C, d[i].id});
    }
    dfs2(1, 0);
    string ans(m, '0');
    for (auto &p : mp[1])
    {
        ans[p.second - 1] = '1';
    }
    cout << ans << endl;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    solve();
    return 0;
}