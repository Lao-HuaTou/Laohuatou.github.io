#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int c[5];
int n;
int dp[N];
int d[5];
int s;
const int BIT = 15;

void solve()
{
    cin >> c[1] >> c[2] >> c[3] >> c[4] >> n;
    dp[0] = 1;
    for (int i = 1; i <= 4; i++)
    {
        for (int j = 0; j <= 100000; j++)
        {
            // dp[j] = dp[j];
            if (j >= c[i])
            {
                dp[j] += dp[j - c[i]];
            }
            // if(i==2)cout<<dp[j]<<' ';
        }
        // cout<<endl;
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= 4; j++)
        {
            cin >> d[j];
        }
        cin >> s;
        int ans = dp[s];
        for (int S = 1; S <= 15; S++)
        {
            int cnt = 0;
            int tem = 0;
            int ss = S;
            int cur = 0;
            while (ss)
            {
                cur++;
                if (ss & 1)
                {
                    cnt++;
                    tem += (d[cur] + 1) * c[cur];
                }
                ss >>= 1;
            }
            if (tem > s)
                continue;
            if (cnt & 1)
                ans -= dp[s - tem];
            else
                ans += dp[s - tem];
        }
        cout << ans << endl;
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    // cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}