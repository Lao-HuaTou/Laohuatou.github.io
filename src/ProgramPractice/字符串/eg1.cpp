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
int nxt[N];
int s1[N];
int s2[N];
void get()
{
    nxt[0] = -1;
    nxt[1] = 0;
    int i = 2, cn = 0;
    while (i < m)
    {
        if (s2[i - 1] == s2[cn])
        {
            nxt[i++] = ++cn;
        }
        else if (cn > 0)
        {
            cn = nxt[cn];
        }
        else
        {
            nxt[i++] = 0;
        }
    }
}
int kmp()
{
    if (m == 0)
        return;
    int x = 0, y = 0;
    while (x < n && y < m)
    {
        if (s1[x] == s2[y])
        {
            x++;
            y++;
        }
        else if (y == 0)
        {
            x++;
        }
        else
        {
            y = nxt[y];
        }
    }
    return y == m ? x - y : -1;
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
