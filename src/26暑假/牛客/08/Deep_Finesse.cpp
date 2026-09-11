#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 5e3 + 5;
const int mod = 998244353;
// const int modd = 4294967296;
using namespace std;

int n, m;
int dp[N<<1][N]; // 走完前 i 步，分数为 j 的合法方案数
int a[N];
int v[N];
//  (n/m)*C(m,w)*pow(p,w)*pow(1-p,m-w)
//  w=(m-n)/c
// struct Combinatorics
// {
//     int mod;
//     vector<int> fact, invFact;
//     int power(int base, int exp)
//     {
//         int res = 1;
//         base %= mod;
//         while (exp > 0)
//         {
//             if (exp % 2 == 1)
//                 res = (res * base) % mod;
//             base = (base * base) % mod;
//             exp /= 2;
//         }
//         return res;
//     }
//     Combinatorics(int N, int m = 998244353) : mod(m)
//     {
//         fact.assign(N + 1, 0);
//         invFact.assign(N + 1, 0);
//         fact[0] = 1;
//         invFact[0] = 1;
//         for (int i = 1; i <= N; i++)
//         {
//             fact[i] = (1LL * fact[i - 1] * i) % mod;
//         }
//         invFact[N] = power(fact[N], mod - 2);
//         for (int i = N - 1; i >= 1; i--)
//         {
//             invFact[i] = (1LL * invFact[i + 1] * (i + 1)) % mod;
//         }
//     }
//     int C(int n, int r)
//     {
//         if (r < 0 || r > n)
//             return 0;
//         return 1LL * fact[n] * invFact[r] % mod * invFact[n - r] % mod;
//     }
// };
// Combinatorics com(10005);
void solve()
{
    cin >> n >> m;
    vector<int> ck(2 * n + 1, 0);
    for (int i = 0; i <= 2*n; i++)
    {
        for (int j = 0; j <= n;j++){
            dp[i][j] = 0;
        }
    }
    int f = 0;
    for (int i = 1; i <= m; i++)
    {
        cin >> a[i];
        if(a[i]<=2*n){
            ck[a[i]] = 1;
        }
        else {
            f = 1;
        }
    }
    if(f){
        cout << "0\n";
        return;
    }
    dp[0][0] = 1;
    for (int i = 1; i <= 2 * n; i++)
    {
        int mj = min(i, 2 * n - i);
        for (int j = 0; j <= mj; j++)
        {
            if (ck[i])
            {
                if (j > 0)
                {
                    dp[i][j] = dp[i - 1][j - 1];
                }
            }
            else
            {
                if (j > 0)
                {
                    dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % mod;
                }
                if (j + 1 <= n)
                {
                    dp[i][j] = (dp[i][j] + dp[i - 1][j + 1]) % mod;
                }
            }
        }
    }
    cout << dp[2 * n][0] << endl;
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
