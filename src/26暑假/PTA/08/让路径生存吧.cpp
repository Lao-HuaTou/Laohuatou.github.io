#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 5e5 + 5;
const int mod = 998244353;
using namespace std;
const int INF = 1e18;
int n, m, k;
int a[N];
int p[N];
struct edge
{
    int to, nxt;
} e[N << 1];
int head[N];
int c;
int pre[N];
int dis[N];
int t[N];
int ok[N];
int vis[N];
void build(int x)
{
    for (int i = 0; i <= x; i++)
    {
        head[i] = 0;
        pre[i] = -1;
        dis[i] = INF;
        t[i] = 0;
        ok[i] = 0;
        vis[i] = 0;
    }
    c = 0;
}
void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
void bfs(queue<int>& q)
{
    
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        if (ok[u] == 0)
            continue;
        if (u == n)
            break;
        for (int i = head[u]; i; i = e[i].nxt)
        {

            int v = e[i].to;
            if (vis[v])
                continue;
            vis[v] = 1;
            if (dis[v] == INF)
            {
                dis[v] = dis[u] + 1;
                pre[v] = u;
                q.push(v);
            }
        }
    }
}
void solve()
{
    cin >> n >> m >> k;
    build(n);
    queue<int> q;
    int u, v;
    for (int i = 0; i < m; i++)
    {
        cin >> u >> v;
        add(u, v);
        // add(v, u);
    }
    for (int i = 1; i <= k; i++)
    {
        cin >> p[i];
        t[p[i]] = i;
    }
    for (int i = 1; i <= n; i++)
    {
        if (t[i] == 0)
        {
            ok[i] = 1;
        }
    }

    q.push(1);
    pre[1] = 0;
    dis[1] = 0;
    vis[1] = 1;
    bfs(q);
    if (vis[n])
    {
        cout << "YES\n";
        return;
    }
    for (int i = k; i >= 1; i--)
    {

        ok[p[i]] = 1;
        if(vis[p[i]]){
            q.push(p[i]);
            bfs(q);
        }
   
        if (vis[n])
        {
            cout << i - 1 << endl;
            return;
        }
    }
    cout << "NO\n";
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