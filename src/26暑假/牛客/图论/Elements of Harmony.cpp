#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
const int mod = 998244353;

int n, m;
int w[N];
pair<int, int> e[N];
int ans[N];
int d[N];
int d1[N];
int c = 0;
int head[N];
int nxt[N];
int v[N];
int change[N];
void add(int u, int to)
{
    c++;
    nxt[c] = head[u];
    head[u] = c;
    v[c] = to;
}
void solve()
{
    cin >> n >> m;

    for (int i = 1; i <= n;i++)
    {
        cin >> w[i];
        ans[i] = 0;
    }
    for (int i = 1; i <= m; i++)
    {
        cin >> e[i].first >> e[i].second;
        d[e[i].first]++;
        d[e[i].second]++;
        add(e[i].first, e[i].second);
        add(e[i].second, e[i].first);
    }
    for (int i = 1; i < +n;i++){
        int cur = 0;
        for (int j = head[i]; j; j = nxt[j])
        {
            if(v[j]==1)
                d1[i]++;
            
        }
        int d2=d[i]-d1[i];
        if(d1[i]>=d2){
            ans[i] = 1;
        }
        else 
            ans[i] = -1;
    }
    int cur = 0;
    for (int i = 1; i < +n;i++){
        cur+=ans[i]*w[i];
    }
    if(cur>=0){
        for (int i = 1; i < +n; i++)
        {
            cout << ans[i] << " ";
        }
    }
    else {
        for (int i = 1; i < +n; i++)
        {
            cout << -1*ans[i] << " ";
        }
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    //cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}
