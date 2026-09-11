
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e6 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
vector<int> adj[N];
int p[N];
void add(int u, int v)
{
    adj[u].push_back(v);
}
int sz[N];
int he[N];
void dfs(int u, int p)
{
    sz[u] = 1;
    for (int v : adj[u])
    {
        if (v == p)
            continue;
        he[v] = he[u] + 1;
        dfs(v, u);
        sz[u] += sz[v];
    }
}
int dfs1(int u, int p)
{
    int res = 0;
    priority_queue<int, vector<int>, greater<>> q;
    for (auto v : adj[u])
    {
        if (v == p)
        {
            continue;
        }

        int cost_v = dfs1(v, u);
        res += cost_v;
        q.push(sz[v]);
    }
    while (q.size() > 2)
    {
        res += q.top();
        int tem = q.top();
        q.pop();
        res += q.top();
        tem += q.top();
        q.pop();
        q.push(tem);
    }
    return res;
}
int dfs2(int u, int p)
{
    priority_queue<int, vector<int>, greater<>> q;
    for (auto v : adj[u])
    {
        if (v == p)
            continue;
        q.push(dfs2(v, u));
    }

    if (q.empty())
        return 0;
    while (q.size() > 2)
    {
        int a = q.top();
        q.pop();
        int b = q.top();
        q.pop();
        q.push(max(a, b) + 1);
    }
    int res = 0;
    while (!q.empty())
    {
        res = max(res, q.top());
        q.pop();
    }

    return res + 1;
}
void solve()
{
    cin >> n;
    int h = 0;
    if (n == 1)
    {
        cout << "0 0\n";
        return;
    }
    for (int i = 1; i <= n; i++)
    {
        adj[i].clear();
        sz[i] = 0;
        he[i] = 0;
    }
    for (int i = 2; i <= n;i++){
        cin >> p[i];
        add(i, p[i]);
        add(p[i], i);
    }
    dfs(1, 0);
    for (int i = 1; i <= n;i++){
        h += he[i];
    }
    h+=dfs1(1, 0);
    int ma = dfs2(1, 0);
    cout <<ma<<" "<< h << endl;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    // PrimeSieve(300000);
    int tt = 1;

    cin >> tt;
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
