#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
// const int mod = 998244353;
using namespace std;
class Solution
{
public:
    string s, t, e;
    int nxt[1000];
    int m;
    int n;
    const int mod = 1e9 + 7;
    int dp[1000][1000][2];
    void build()
    {
        for (int i = 0; i <= n; i++)
        {
            for (int j = 0; j <= m; j++)
            {
                dp[i][j][0] = dp[i][j][1] = -1;
            }
        }
    }
    void get()
    {
        nxt[0] = -1;
        nxt[1] = 0;
        int i = 2, cn = 0;
        while (i < m)
        {
            if (e[i - 1] == e[cn])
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
    int kmp(string s1, string s2)
    {

        if (m == 0)
            return -1;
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
    int findGoodStrings(int nn, string s1, string s2, string evil)
    {
        s = s1, t = s2, e = evil;
        n = nn;
        m = e.length();
        get();
        build();
        int ans2 = get(s2, 0, 0, 0);
        int ans1 = get(s1, 0, 0, 0);
        int ans = (ans2 - ans1 + mod) % mod;
        if (kmp(s1, e) == -1)
        {
            ans = (ans + 1) % mod;
        }
        return ans;
    }
    int get(string ss, int i, int j, int free)
    { // free: same as ss?0:1;
        if (j == m)
            return 0;
        if (i == n)
        {
            return 1;
        }
        if (dp[i][j][free] != -1)
        {
            return dp[i][j][free];
        }
        char cur = ss[i];
        int res = 0;
        if (free == 0)
        {
            for (char a = 'a'; a < cur; a++)
            {
                res = (res + mod + get(ss, i + 1, jump(a, j) + 1, 1)) % mod;
            }
            res = (res + mod + get(ss, i + 1, jump(cur, j) + 1, 0)) % mod;
        }
        else
        {
            for (char a = 'a'; a <= 'z'; a++)
            {
                res = (res + mod + get(ss, i + 1, jump(a, j) + 1, 1)) % mod;
            }
        }
        dp[i][j][free] = res;
        return res;
    }
    int jump(char pick, int j)
    {
        while (j >= 0 && pick != e[j])
        {
            j = nxt[j];
        }
        return j;
    }
};
int n, m, k;
int a[N];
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