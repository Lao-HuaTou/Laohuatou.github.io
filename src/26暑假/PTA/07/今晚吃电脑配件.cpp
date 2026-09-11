#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
const int N = 1e6 + 5;
const int mod = 1e9;
using namespace std;

int n, m;
int p[N];
int d[N];
int s[N];   // 奇偶数环 1 / -1
bool so[N]; // 根节点是否已求解
int a[N];
int sz[N];

void build(int n)
{
    for (int i = 0; i <= n; i++)
    {
        p[i] = i;
        d[i] = 0;
        s[i] = 1;
        so[i] = 0;
        a[i] = 0;
        sz[i] = 1;
    }
}

int find(int x)
{
    if (p[x] == x)
    {
        return x;
    }
    int root = find(p[x]);
    d[x] = s[x] * d[p[x]] + d[x];
    s[x] = s[x] * s[p[x]];
    return p[x] = root;
}

bool add(int i, int j, int c_in)
{
    int C = c_in << 2; // 整体放大 4 倍，完美支持整数及 .5 实数解
    int ri = find(i);
    int rj = find(j);

    if (ri != rj)
    {
        if (so[ri] && so[rj])
        {
            return s[i] * a[ri] + d[i] + s[j] * a[rj] + d[j] == C;
        }
        p[ri] = rj;
        s[ri] = -s[i] * s[j];
        d[ri] = s[i] * (C - d[i] - d[j]);
        if (so[ri] && !so[rj])
        {
            so[rj] = 1;
            a[rj] = s[j] * (C - s[i] * a[ri] - d[i] - d[j]);
        }
        else if (so[rj] && !so[ri])
        {
            so[ri] = 1;
            a[ri] = s[i] * (C - s[j] * a[rj] - d[j] - d[i]);
        }
        return 1;
    }
    else
    {
        if (s[i] == -s[j])
        {
            return d[i] + d[j] == C;
        }
        else
        {
            int r = C - d[i] - d[j];
            r >>= 1;
            r *= s[i];
            if (so[ri])
            {
                return a[ri] == r;
            }
            else
            {
                so[ri] = 1;
                a[ri] = r;
                return 1;
            }
        }
    }
}

void solve()
{
    cin >> n >> m;
    build(n);
    int k = 0;
    for (int x = 1; x <= m; x++)
    {
        int a_in, b_in, d_in;
        cin >> a_in >> b_in >> d_in;
        int i = (a_in + k - 1) % n + 1;
        int j = (b_in + k - 1) % n + 1;
        int c = (d_in + k) % mod + 1;

        if (add(i, j, c)) // 内部自动做 c << 2 放大
        {
            k++;
            cout << "Yes\n";
        }
        else
        {
            cout << "No\n";
        }
    }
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