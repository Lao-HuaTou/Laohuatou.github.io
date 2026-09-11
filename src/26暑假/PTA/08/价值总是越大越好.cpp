#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 4e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int a[N];
int ck[N];
int qpow(int base, int exp)
{
    int res = 1;
    base %= mod;
    while (exp > 0)
    {
        if (exp % 2 == 1)
            res = (res * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    // cout << "my\n";
    return res;
}
int fact[N];
void compute()
{
    fact[0] = 1;
    for (int i = 1; i <= N - 1; i++)
    {
        fact[i] = (1LL * fact[i - 1] * i) % mod;
    }
}
void solve()
{
    int cnt00 = 0;
    int cntb = 0;
    int cnts = 0;
    cin >> n;
    for (int i = 1; i <= n * 2; i++)
    {
        cin >> a[i];
    }
    for (int i = 1; i <= 2 * n; i++)
    {
        ck[i] = 0;
    }
    for (int i = 1; i <= 2 * n; i += 2)
    {
        if (a[i] && a[i + 1])
        {
            ck[a[i]] = ck[a[i + 1]] = 1;
        }
        else if (a[i] == 0 && a[i + 1] == 0)
        {
            cnt00++;
        }
        else
        {
            if (a[i] == 0)
            {
                ck[a[i + 1]] = 2;
            }
            else
            {
                ck[a[i]] = 2;
            }
        }
    }
    vector<int> left;
    for (int i = 1; i <= 2 * n; i++)
    {
        if (ck[i] == 1)
            continue;
        left.push_back(i);
    }
    int m = left.size();
    if (m == 1 || m == 0)
    {
        cout << "1\n";
        return;
    }

    // cout<<m<<" "<<left[m/2]<<endl;
    int c2 = 0;
    int c1 = 0;
    for (auto x : left)
    {
        if (ck[x] == 2)
        {
            if (x >= left[m / 2])
            {
                c2++;
            }
            else
            {
                c1++;
            }
        }
    }
    int ans = fact[c1 + cnt00] * fact[c2 + cnt00] % mod;
    ans = (ans * qpow(2, cnt00));
    ans %= mod;
    cout << ans << endl;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    compute();
    cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}
