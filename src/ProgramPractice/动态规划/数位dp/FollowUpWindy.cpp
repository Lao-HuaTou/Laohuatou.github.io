#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 3e5 + 5;
const int mod = 998244353;
using namespace std;

int a, b;
int la, lb;
string s;
int dp[20][11]; // 当前位置和上个位置的数  10代表无
// i        : 当前填到字符串的第几位
// mask     : 二进制状态压缩，记录 0~9 哪些数字用过了 (1表示用了，0表示没用)
// is_limit : 当前位是否受到上限限制（比如 n=234，第一位填2时，第二位最大只能填3）
// is_num   : 前面是否已经填过数字（用于处理前导零的问题）
int dfs(int i, int pre, bool is_limit, bool is_num)
{
    if (i == s.length())
    {
        return is_num ? 1 : 0;
    }
    if (!is_limit && is_num && dp[i][pre] != -1)
    {
        return dp[i][pre];
    }
    int res = 0;
    if (!is_num)
    {
        res += dfs(i + 1, 10, false, false);
    }
    int up = is_limit ? s[i] - '0' : 9;
    int start = is_num ? 0 : 1;
    for (int d = start; d <= up; d++)
    {
        if (!is_num || abs(d - pre) >= 2)
        {
            res += dfs(i + 1, d, is_limit && (d == up), true);
        }
    }

    if (!is_limit && is_num)
    {
        dp[i][pre] = res;
    }
    return res;
}
int f(int x)
{
    if (x == 0)
        return 0;
    memset(dp, -1, sizeof(dp));
    s = to_string(x);
    return dfs(0, 10, true, false);
}
void solve()
{
    cin >> a >> b;
    int ans = f(b) - f(a - 1);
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