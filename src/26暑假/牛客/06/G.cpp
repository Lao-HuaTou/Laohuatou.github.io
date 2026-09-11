#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
const int modd = 4294967296;
using namespace std;

int n, m, k;
struct edge
{
    int to, nxt, w;

} e[N << 1];
int head[N];
int c;

void add(int u, int v)
{
    e[++c] = {v, head[u], 1};
    head[u] = c;
}
int ty[N]; // 1 special 0 common 2 expanded  4 double
vector<int> ans;
int cnt = 0;
void dfs(int u)
{
    ty[u] = 3;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (ty[v] == 0)
        {
            ty[v] = 2;
            cnt++;
            ans.push_back(v);
        }
        else if (ty[v] == 2)
        {
            ty[v] = 1;
            dfs(v);
        }
    }
}
void solve()
{
    c = 0;
    cnt = 0;
    ans.clear();
    cin >> n >> m >> k;
    for (int i = 0; i <= n; i++)
    {
        head[i] = 0;
        ty[i] = 0;
    }
    int u, v;
    for (int i = 1; i <= m; i++)
    {
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    for (int i = 1, x; i <= k; i++)
    {
        cin >> x;
        ty[x] = 1;
    }

    for (int i = 1; i <= n;i++){
        if(ty[i]==1){
            dfs(i);
        }
    }
        // for (int i = 1; i <= n;i++){
        //     if(ty[i])
        //         continue;
        //     int has2 = 0;
        //     int tem = 0;
        //     int temp[3];
        //     for (int j = head[i]; j; j = e[j].nxt)
        //     {
        //         if (ty[e[j].to==2])
        //         {
        //             has2++;
        //             temp[tem++] = ty[e[j].to];
        //         }
        //     }
        //     int f = 0;
        //     if(has2<2)
        //         continue;
        //     for (int j = 0; j < tem;j++){
        //         int uu = temp[i];
        //         for (int k = head[uu]; k;k=e[k].nxt){
        //             int v = e[k].to;
        //             for (int xx = 0; xx < tem;xx++){
        //                 if(temp[xx]==v){
        //                     f = 1;
        //                     break;
        //                 }
        //             }
        //             if(f)
        //                 break;
        //         }
        //         if(f)
        //             break;
        //     }
        //     if(f){
        //         cnt++;
        //         ty[i] = 3;
        //     }
        // }
    cout << cnt << endl;
    sort(ans.begin(), ans.end());
    for (auto x : ans)
    {
        cout << x << " ";
    }
    cout << endl;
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
