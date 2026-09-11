#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e6 + 5;
const int mod = 998244353;
using namespace std;

int n;
string s;
// int a[N];
// int total = 0;
// int lg[N];

void solve()
{
    cin >> n;
    cin >> s;
    int lian0 = 0;
    if (s[0] == '0')
    {
        lian0 = 1;
        // break;
    }
    for (int i = 0; i < n - 1; i++)
    {

        if (s[i] == '0' && s[i + 1] == '0')
        {
            lian0 = 1;
            break;
        }
    }
    if (lian0)
    {
        cout << "-1\n";
        return;
    }
    int f1 = 1;
    int cur = 0;
    for (int i = 0; i < n; i++)
    {
        if (s[i] == '+')
        {
            if (cur < 0)
            {
                f1 = 0;
                break;
            }
            else if (cur <= 1)
            {
                cur++;
            }
            else
            {
                cur--;
            }
        }
        if (s[i] == '0')
        {
            if (!(cur == 1 || cur == -1))
            {
                f1 = 0;
                break;
            }
            else
            {
                cur = 0;
            }
        }
        if (s[i] == '-')
        {
            if (cur > 0)
            {
                f1 = 0;
                break;
            }
            else if (cur >= -1)
            {
                cur--;
            }
            else
            {
                cur++;
            }
        }
    }
    if (f1)
    {
        cout << "1\n";
        return;
    }
    cur = 0;
    int f2 = 1;
    int cnt = 1;
    for (int i = 1; i < n; i++)
    {
        if (s[i] == s[i - 1])
        {
            cnt++;
        }
        else
        {
            if (i - cnt - 1 >= 0)
            {
                if ((s[i - 1] == '+' && s[i] == '-' && s[i] == s[i - cnt - 1]) ||
                    (s[i - 1] == '-' && s[i] == '+' && s[i] == s[i - cnt - 1]))
                {

                    if (cnt==2)
                    {
                        f2 = 0;
                        break;
                    }
                }
            }
            cnt = 1;
        }
    }
    if (f2)
    {
        cout << "2\n";
        return;
    }
    cout << "3\n";
    return;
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