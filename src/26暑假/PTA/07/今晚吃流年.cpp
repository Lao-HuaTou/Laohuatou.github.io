#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
int co[N];
struct edge
{
    int v, nxt;
} e[N << 1];
int c;
int f = 1;
int head[N];
void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}

void dfs1(int u,int p){
    for (int i = head[u]; i;i=e[i].nxt){
        int v = e[i].v;
        if(v==p)
            continue;
        int nxt = (co[u] == 1) ? -1 : 1;
        if(co[v]==co[u]){
            f = 0;
            return;
        }
        if (co[v] != 0)
        {
            if (co[v] == co[u])
            {
                f = 0;
                return;
            }
        }
        else
        {
            co[v] = nxt;
            dfs1(v, u);
        }
    }
}
void solve()
{
    cin >> n >> m;
    int u, v;
    c = 0;
    f = 1;
    
    for (int i = 0; i <= n; i++)
    {
        co[i] = 0;
        head[i] = 0;
        e[i] = {0, 0};
    }
    co[1] = 1;
    for (int i = 1; i <= m; i++)
    {
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dfs1(1, 0);
    if(!f){
        cout << "No\n";
        return;
    }
    int has_0 = 0;
    int last = 1;
    int a, b;
    for (int i = 1; i <= n; i++)
    {
        if(co[i]==last){
            last = co[i];
            continue;
        }
        else {
            if(co[i]==-1){
                if(has_0){
                    f = 0;
                    break;
                }
                has_0 = 1;
                a = i;
            }else {
                b = i;
            }
        }
        last = co[i];
    }
    if (!f)
    {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
    cout << a << " " << b << endl;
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