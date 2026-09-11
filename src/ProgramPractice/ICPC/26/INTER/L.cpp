#include <bits/stdc++.h>
using namespace std;
// #define int long long
const int maxn = 5e5 + 5;
int len[maxn];
const long long base = 1145141919810;
const long long mod = 1e18;

void solve()
{
    int n;
    cin >> n;
    long long ans = 0;
    unordered_map<long long, int> mp;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        ans += (long long)i;
        long long t = 0;
        long long b = 1;
        for (int j = 1; j <= s.size(); ++j)
        {
            t = (t + (s[j - 1] - 'a' + 114514) * b % mod) % mod;
            b = b * base % mod;
            mp[t]++;
            int tt = mp[t];
            if (j > len[tt])
            {
                ans -= ((long long)tt ^ len[tt]);
                ans += ((long long)tt ^ j);
                len[tt] = j;
            }
        }
        cout << ans << '\n';
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    while (t--)
        solve();
}