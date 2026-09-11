#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 3e3 + 5;
const int mod = 1e9 + 7;
using namespace std;

int n, m, k;
string l, r;
string s;
int len;
int dp[N][11][11][2];
// has_moe：布尔值，记录之前是否已经凑出了 AA 或 ABA 结构。如果有，后面直接起飞。
int dfs(int i, bool is_num, bool has, bool is_limit, int pp, int p)
{
    if (i == len)
    {
        return has && is_num ? 1 : 0;
    }
    if (!is_limit && is_num && dp[i][pp][p][has] != -1)
    {
        return dp[i][pp][p][has];
    }
    int res = 0;
    if (!is_num)
    {
        res += dfs(i + 1, false, false, false, 10, 10);
    }
    int up = is_limit ? s[i] - '0' : 9;
    int start = is_num ? 0 : 1;
    for (int k = start; k <= up; k++)
    {
        bool next = has;
        if (is_num)
        {
            if (k == p || k == pp)
            {
                next = true;
            }
        }
        res = (res + dfs(i + 1, true, next, is_limit && (k == up), p, k)) % mod;
    }
    if (is_num && !is_limit)
    {
        dp[i][pp][p][has] = res;
    }
    return res;
}
int f(string x)
{
    memset(dp, -1, sizeof(dp));
    len = x.length();
    s = x;
    return dfs(0, false, false, true, 10, 10);
}
bool check(const string &str)
{
    for (int i = 1; i < str.length(); i++)
    {
        if (str[i] == str[i - 1])
            return true;
        if (i >= 2 && str[i] == str[i - 2])
            return true;
    }
    return false;
}
void solve()
{
    cin >> l >> r;

    int ans = (f(r) - f(l) + mod) % mod;
    if (check(l))
    {
        ans = (ans + 1) % mod;
    }
    cout << ans << endl;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // PrimeSieve(300000);
    int tt = 1;

    // cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}

struct PrimeSieve
{
    vector<bool> is_prime;
    vector<int> prime;
    PrimeSieve(int maxn)
    {
        is_prime.assign(maxn + 1, true);
        is_prime[0] = is_prime[1] = false;
        for (int i = 2; i <= maxn; i++)
        {
            if (is_prime[i])
            {
                prime.push_back(i);
            }
            for (int p : prime)
            {
                if (i * p > maxn)
                {
                    break;
                }
                is_prime[i * p] = false;
                if (i % p == 0)
                {
                    break;
                }
            }
        }
    }
};
struct Combinatorics
{
    int mod;
    vector<int> fact, invFact;
    int power(int base, int exp)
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
        return res;
    }
    Combinatorics(int N, int m = 998244353) : mod(m)
    {
        fact.assign(N + 1, 0);
        invFact.assign(N + 1, 0);
        fact[0] = 1;
        invFact[0] = 1;
        for (int i = 1; i <= N; i++)
        {
            fact[i] = (1LL * fact[i - 1] * i) % mod;
        }
        invFact[N] = power(fact[N], mod - 2);
        for (int i = N - 1; i >= 1; i--)
        {
            invFact[i] = (1LL * invFact[i + 1] * (i + 1)) % mod;
        }
    }
    int C(int n, int r)
    {
        if (r < 0 || r > n)
            return 0;
        return 1LL * fact[n] * invFact[r] % mod * invFact[n - r] % mod;
    }
};