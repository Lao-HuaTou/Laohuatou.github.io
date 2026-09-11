#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int mp[1200][15];
int ans[1200];
void solve()
{
    cin >> n >> m;
    for (int i = 1; i <= n;i++){
        for (int j = 1; j <= m;j++){
            cin >> mp[i][j];
        }
    }
    for (int i = 1; i <= n;i++){
        int cur = 0;
        for (int j = 1; j <= n;j++){
            if(i==j)
                continue;
            cur = 0;
            for (int k = 1; k <= m;k++){
                if(mp[j][k]>mp[i][k]){
                    cur++;
                }
            }
            if(cur==m){
                ans[i] = j;
                break;
            }
        }
    }
    for (int i = 1; i <= n;i++){
        cout << ans[i] << '\n';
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