#include <bits/stdc++.h>
#define int __int128
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;
typedef long long ll;

ll x, a, b;
int get(int n, int k)
{
    if (k == 0)
        return n * (int)b;
    int damage = ((int)a - 1) * k * (k + 1) / 2 + k;
    int du = (int)a * k - k;
    int t = min(du, n - k);
    damage += (n - k) * (int)b;
    damage += t * du - t * (t - 1) / 2;
    return damage;
}
int res_max;
void check(ll k,ll n)
{
    if (k >= 0 && k <= n)
    {
        int cur = get((int)n, (int)k);
        if (cur > res_max)
            res_max = cur;
    }
};
int get_max(ll n)
{
    res_max = 0;

    check(0,n);
    check(n,n);
    ll k1 = n / a;
    for (ll i = k1 - 2; i <= k1 + 2; i++)
        check(i,n);
    ll k2 = n - b / a;
    for (ll i = k2 - 2; i <= k2 + 2; i++)
        check(i,n);
    return res_max;
}

void solve()
{
    cin >> x >> a >> b;
    ll l = 1, r = (x + b - 1) / b;
    ll mid;
    ll ans = r;
    while (l <= r)
    {
        mid = l + (r - l) / 2;
        if (get_max(mid) >= (int)x)
        {
            r = mid - 1;
            ans = mid;
        }
        else
        {
            l = mid + 1;
        }
    }
    cout << (ll)ans << endl;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}