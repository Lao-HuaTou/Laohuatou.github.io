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
void solve()
{
    cin >> n;
    int x, sum1 = 0, sum2 = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> x;
        sum1 += x;
    }
    for (int i = 1; i <= n; i++)
    {
        cin >> x;
        sum2 += x;
    }
    if (sum1 % 2 == sum2 % 2)
    {
        cout << "Yes\n";
    }
    else
        cout << "No\n";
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