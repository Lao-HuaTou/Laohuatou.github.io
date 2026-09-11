// 给定 N,M，求 1≤x≤N，1≤y≤M 且 gcd(x,y) 为质数的 (x,y) 有多少对。
// https://www.luogu.com.cn/problem/P2257
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e7 + 5;
const int mod = 998244353;
using namespace std;

int n, m;
int mu[N];
bool vis[N];
int prime[N];
int cnt;

int pre[N];
// ans= sigma(T:1,n) n/T*m/T sigma(k|T k is prime) mu(T/k)
void compute()
{
    memset(vis, false, sizeof(vis));
    mu[1] = 1;
    cnt = 0;
    for (int i = 2; i < N; i++)
    {
        if (!vis[i])
        {
            prime[cnt++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < cnt && i * prime[j] < N; j++)
        {
            int t = i * prime[j];
            vis[t] = true;
            if (i % prime[j] == 0)
            {
                mu[t] = 0;
                break;
            }
            else
            {
                mu[t] = -mu[i];
            }
        }
    }
    for (int i = 0; i < cnt; i++)
    {
        int k = prime[i];
        for (int j = 1; j * k < N; j++)
        {
            pre[j * k] += mu[j];
        }
    }
    for (int i = 1; i < N; i++)
    {
        pre[i] += pre[i - 1];
    }
}
void solve()
{
    cin >> n >> m;
    int ans = 0;
    for (int l = 1, r = 0; l <= min(m, n); l = r + 1)
    {
        r = min((n / (n / l)), m / (m / l));
        ans += (pre[r] - pre[l - 1]) * (n / l) * (m / l);
    }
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