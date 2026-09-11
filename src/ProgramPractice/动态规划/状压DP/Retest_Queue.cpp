#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
const int N = 2e4 + 5;
const int INF = 1e18; // 【新增】无穷大常量
using namespace std;

int n, m;
int d[25];
int dp[1ll << 20];

int mask[N];
int S[21][1ll << 20];

void solve()
{
    cin >> n >> m;
    int maxbit = 1ll << m;
    int all_mask = maxbit - 1;

    for (int i = 0; i <= all_mask; i++)
        dp[i] = INF;
    dp[0] = 0;

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j <= all_mask; j++)
        {
            S[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> d[j];
        }
        string s;
        cin >> s;
        int cur = 0;
        for (int j = 0; j < m; j++)
        {
            if (s[j] == 'R')
                cur |= (1ll << j);
        }
        mask[i] = cur;
        for (int j = 0; j < m; j++)
            S[j][mask[i]] += d[j];
    }

    for (int i = 0; i < m; i++) // 第i个点
    {
        for (int j = 0; j < m; j++) // 第j维 
        {
            for (int mask = 0; mask < maxbit; mask++)
            {
                if (mask & (1ll << j))
                {

                    S[i][mask] += S[i][mask ^ (1ll << j)];
                }
            }
        }
    }

    for (int mask = 1; mask <= all_mask; mask++)
    {
        for (int i = 0; i < m; i++)
        {
            if (mask & (1ll << i)) 
            {
                int prev = mask ^ (1ll << i); 
                int comp_prev = all_mask ^ prev; 

                dp[mask] = min(dp[mask], dp[prev] + S[i][comp_prev]);
            }
        }
    }

    cout << dp[all_mask] << endl;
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