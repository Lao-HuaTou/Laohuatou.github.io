#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int mod = 998244353;

int n, m;
int c;

void solve()
{
    cin >> n >> m >> c;
    double ans = 0;
    ans = exp(n);
    ans *= m;
    cout<<setprecision(c)<<fixed<<ans<<endl;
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
