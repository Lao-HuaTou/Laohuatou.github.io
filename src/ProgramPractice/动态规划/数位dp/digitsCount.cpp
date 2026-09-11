#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 3e5 + 5;
const int mod = 998244353;
using namespace std;

int a, b;
int cnt[10];
int target; // 当前要求的数
string s;
int dp[20][20];// target 在一条路径上 到达i出现cnt次的个数
// i        : 当前二进制位
// cnt      : 目标数字 target 已经出现的次数
int dfs(int i, int sum, bool is_limit, bool is_num)
{
    if (i == s.length())
    {
        return is_num ? sum : 0;
    }
    if (!is_limit && is_num && dp[i][sum] != -1)
    {
        return dp[i][sum];
    }
    int res = 0;
    if (!is_num)
    {
        res += dfs(i + 1, 0, 0, 0);
    }
    int up = is_limit ? s[i] - '0' : 9;
    int start = is_num ? 0 : 1;
    for (int k = start; k <= up; k++)
    {
        int next = sum;
        if (k == target)
        {
            next++;
        }
        res += dfs(i + 1, next, is_limit && (k == up), 1);
    }
    if (!is_limit && is_num)
    {
        dp[i][sum] = res;
    }
    return res;
}
int f(int x)
{
    s = to_string(x);
    memset(dp, -1, sizeof(dp));
    return dfs(0, 0, 1, 0);
}
void solve()
{
    cin >> a >> b;
    for (int i = 0; i <= 9; i++)
    {
        target = i;
        cnt[i] = f(b) - f(a - 1);
    }
    for (int i = 0; i <= 9; i++)
    {
        cout << cnt[i] << " ";
    }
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