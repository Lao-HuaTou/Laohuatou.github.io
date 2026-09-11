#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e6 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int dis[N];

void solve()
{
    cin>>n>>k;
    int maxn = 1 << k;
    for (int i = 0; i <= maxn + 5;i++){
        dis[i] = k;
    }

    queue<int> q;
    // q.push(0);
    int o, x;
    for (int i = 1; i <= n; i++)
    {
        cin >> o >> x;
        if(o==2){
            cout << dis[x] << endl;
        }
        else {
            if(dis[x]==0)
                continue;
            dis[x] = 0;
            q.push(x);
            while(!q.empty()){
                int u = q.front();
                q.pop();
                int v;
                for (int j = 0; j < k;j++){
                    // if(u&(1<<k))
                    //     continue;
                    v = u ^ (1 << j);
                    if(dis[u]+1<dis[v]){
                        dis[v] = dis[u] + 1;
                        q.push(v);
                    }
                }
            }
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