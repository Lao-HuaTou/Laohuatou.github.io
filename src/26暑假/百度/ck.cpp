#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, x, y;
int a[N];
vector<pii> c;

void solve()
{
    cin >> n >> x >> y;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    sort(a + 1, a + 1 + n);
    int max_num = a[1];
    int max_cnt = 1;
    int cur_num = a[1];
    int cur_cnt = 1;
    c.clear();
    c.push_back({a[1], 1});
    for (int i = 2; i <= n; i++)
    {
        if (a[i] == a[i - 1])
        {
            cur_cnt++;
            if (cur_cnt > max_cnt)
            {
                max_num = a[i];
                max_cnt = cur_cnt;
            }
        }
        else
        {
            cur_cnt = 1;
            cur_num = a[i];
        }
    }
    a[0] = 0;
    int ans1 = n - max_cnt;
    ans1 *= y;
    int ans2 = 2e18;
    for (int i = 0; i <= n;i++){
        int tem = a[i] * x + y * (n - i);
        ans2 = min(ans2, tem);
    }

    // cout << ans1 << " " << ans2 << endl;
    cout << min(ans1, ans2) << endl;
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