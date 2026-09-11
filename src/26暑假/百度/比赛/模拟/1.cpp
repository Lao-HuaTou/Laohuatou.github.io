#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m;
int l, r, k;
int a[N];
int mu[N];
int prime[N];
int cnt;
bool vis[N];

int h[N];
vector<int> fact[N];
vector<int> p[N];
void compute()
{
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
            vis[t] = 1;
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
    for (int d = 1; d < N; d++)
    {
        for (int k = d; k < N; k += d)
        {
            h[k] += d * d * mu[k / d];
        }
    }
    for (int i = 1; i < N; i++)
    {
        for (int j = i; j < N; j += i)
        {
            fact[j].push_back(i);
        }
    }
}
void solve()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        p[i].clear();
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        for(int f:fact[a[i]]){
            p[f].push_back(i);
        }
    }
    int ans;
    for (int xx = 1; xx <= m; xx++)
    {
        cin >> l >> r >> k;
        ans = 0;
        for (int f : fact[k])
        {
            ans += h[f] * (upper_bound(p[f].begin(), p[f].end(), r) - lower_bound(p[f].begin(), p[f].end(), l));
        }
        cout << ans << endl;
    }

}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    compute();
    int tt = 1;
    cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}