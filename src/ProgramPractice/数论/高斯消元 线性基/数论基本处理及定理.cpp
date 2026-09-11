#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, n) for (int i = 0; i < ll(n); i++)
const int MAX = 2e5 + 5;
const int MOD = 998244353;
int fact[MAX];
int invFact[MAX];
int n, m;
// 快速幂
long long power(long long base, long long exp)
{
    long long res = 1;
    base %= MOD;
    while (exp > 0)
    {
        if (exp % 2 == 1)
            res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

// 费马小定理求逆元
long long modInverse(long long n)
{
    return power(n, MOD - 2);
}
// 预处理阶乘及阶乘逆元
void precompute()
{
    fact[0] = 1;
    for (int i = 1; i < MAX; i++)
    {
        fact[i] = (1LL * fact[i - 1] * i) % MOD;
    }
    invFact[MAX - 1] = modInverse(fact[MAX - 1]);
    for (int i = MAX - 2; i >= 0; i--)
    {
        invFact[i] = (1LL * invFact[i + 1] * (i + 1)) % MOD;
    }
}
// 计算组合数 C(n, r)
long long nCr(int n, int r)
{
    if (r < 0 || r > n)
        return 0;
    return 1LL * fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

void solve()
{
}

//Raney
//m次操作 使得从n降到0 且过程中严格大于等于0的概率
//  (n/m)*C(m,w)*pow(p,w)*pow(1-p,m-w)
//  w=(m-n)/c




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
