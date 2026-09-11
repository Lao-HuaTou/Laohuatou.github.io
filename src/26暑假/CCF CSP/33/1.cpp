#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e2 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int vis[N];
int cnt[N];
int cnt2[N];
void solve()
{
    cin >> n >> m;
    int l;
    for (int i = 1; i <= n; i++)
    {
        cin >> l;
        for (int i = 1; i <= m; i++)
        {
            vis[i] = 0;
        }
        int x;
        for (int i = 1; i <= l; i++)
        {
            cin >> x;
            if(vis[x]){
                cnt[x]++;
            }
            else {
                vis[x] = 1;
                cnt2[x]++;
                cnt[x]++;
            }
        }
    }
    for (int i = 1; i <= m;i++){
        cout << cnt2[i] << ' ' << cnt[i] << '\n';
    }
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