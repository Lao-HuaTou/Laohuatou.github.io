#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int a[N];


struct edge
{
    int to, nxt;
} e[N << 1];

int head[N];
int c = 0;
int sz[N];
int id[N];

void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
int best = 1e18;
int center;

// 树的重心第一种求解方式
// 以某个节点为根时，最大子树的节点数最少，那么这个节点是重心
void dfs(int u, int f)
{
    sz[u] = 1;
    int sub = 0;

    for (int i = head[u]; i;i=e[i].nxt){
        int v = e[i].to;
        if(v==f)
            continue;
        dfs(v, u);
        sz[u] += sz[v];
        sub = max(sz[u], n - sz[u]);
    }
    if(sub<best){// 单重心 多重心自己写
        best = sub;
        center = u;
    }
}
// 树的重心第二种求解方式
// 以某个节点为根时，每颗子树的节点数不超过总节点数的一半，那么这个节点是重心
int maxsub[N];
void dfs2(int u, int f)
{
    sz[u] = 1;
    maxsub[u] = 0;
    for (int i = head[u], v; i != 0; i = e[i].nxt)
    {
        v = e[i].to;
        if (v != f)
        {
            dfs(v, u);
            sz[u] += sz[v];
            maxsub[u] = max(maxsub[u], sz[v]);
        }
    }
    maxsub[u] = max(maxsub[u], n - sz[u]);
}

void solve()
{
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