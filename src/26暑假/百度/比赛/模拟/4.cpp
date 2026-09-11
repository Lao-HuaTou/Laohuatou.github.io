#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int l, r;

void solve()
{
    cin >> l >>r;
    if (l == r && l != 1)
    {
        cout << "infty\n";
        return;
    }
    if(l==1){
        cout << "0\n";
        return;
    }
    if(r>=2*l-1){
        cout << l - 1 << endl;
        return;
    }

    int d = r - l;
    if(d==1){
        int ans = l * (l - 1) / 2;
        cout << ans << endl;
        return;
    }
    int f = (l - 1) % d;
    int cnt = (l - 1) / d+1;
    int ans = (f + l - 1) * cnt / 2;
    cout << ans << endl;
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