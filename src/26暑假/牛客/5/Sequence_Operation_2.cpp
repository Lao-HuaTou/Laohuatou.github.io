#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;
int n;
string s;
void solve()
{

    cin >> n;

    cin >> s;
    int N = (1 << n) - 1;
    vector<int> a(N + 1);
    for (int i = 1; i <= N; i++)
    {
        a[i] = s[i-1] - '0';
    }
    vector<int> ans(N + 1, 0);
    for (int x = N; x >= 1; x--)
    {
        if ((x & (x + 1)) == 0)
            continue;
        if (a[x])
        {
            int k = __lg(x);
            int y = (1 << (k + 1)) - 1;
            int z = x ^ y;
            ans[x] = y;
            a[x] ^= 1;
            a[y] ^= 1;
            a[z] ^= 1;
        }
    }

    vector<int> q;
    for (int x = 1; x <= N; x++)
    {
        if ((x & (x + 1)) == 0)
        {
            if (a[x])
            {
                q.push_back(x);
            }
        }
    }
    if (q.size() >= 2)
    {
        int cur = q[0] ^ q[1];
        ans[q[0]] = q[1];
        for (int i = 2; i < q.size(); i++)
        {
            ans[q[i]] = cur;
            cur ^= q[i];
        }
    }

    for (int i = 1; i <= N; i++)
    {
        cout << ans[i] << " ";
    }
    cout << "\n";
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    cin>>tt;
    while (tt--)
    {
        solve();
    }
    
    return 0;
}