#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e3 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int mp[N][N];
int a[N];
int pre[N];

bool ck(int x)
{
    for (int i = 1; i <= n;i++){
        pre[i] = pre[i - 1] + (a[i] >= x ? 1 : -1);
    }
    int ok = 0;
    int need = (1 + n) * n / 2;
    for (int y = 1; y <= n;y++){
        for (int x = y; x>=1;--x){
            int tem=pre[y] - pre[x - 1]>0?1:-1;
            mp[x][y] = mp[x + 1][y] + mp[x][y - 1] - mp[x + 1][y - 1] + tem;
            if(mp[x][y] > 0){
                ok++;
            }
        }
    }
    return ok * 2 > need;
}
void solve()
{
    cin >> n;
    for (int i = 1; i <= n;i++)
        cin >> a[i];
    int l=0,r=2e9;
    int mid;
    int ans=-1;
    while (l <= r)
    {
        mid = (l + r) >> 1;
        if(ck(mid)){
            ans = mid;
            l = mid + 1;
        }
        else{
            r = mid - 1;
        }

    }
    cout << ans << '\n';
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