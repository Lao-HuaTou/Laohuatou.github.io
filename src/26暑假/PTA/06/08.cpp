#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
const int modd = 4294967296;
using namespace std;

int n, k;
string s, t;
void solve()
{
    cin >> n >> k;
    cin >> s >> t;
    vector<int> cnt(26, 0);
    for (char c : s)
        cnt[c - 'a']++;
    for (char c : t)
        cnt[c - 'a']--;
    for (int x : cnt)
    {
        if (x != 0)
        {
            cout << "No\n";
            return;
        }
    }
    if (n < 2 * k)
    {
        for (int i = 1; i < n - 1; i++)
        {
            if (s[i] != t[i])
            {
                cout << "No\n";
                return;
            }
        }
        cout << "Yes\n";
        return;
    }
    else if (n == 2 * k)
    {
        for (int i = 1; i < n; i++)
        {
            if (i == k - 1 || i == k)
                continue;
            if (s[i] != t[i])
            {
                cout << "No\n";
                return;
            }
        }
        string s1 = "", s2 = "", t1 = "", t2 = "";
        s1 += s[0];
        s1 += s[n - 1];
        s2 += s[k - 1];
        s2 += s[k];
        t1 += t[0];
        t1 += t[n - 1];
        t2 += t[k - 1];
        t2 += t[k];
        sort(s1.begin(), s1.end());
        sort(s2.begin(), s2.end());
        sort(t1.begin(), t1.end());
        sort(t2.begin(), t2.end());
        if ((s1 == t1 && s2 == t2) || (s1 == t2 && s2 == t1))
        {
            cout << "Yes\n";
            return;
        }
        else
        {
            cout << "No\n";
            return;
        }
    }
    else
    {
        for (int i = 1; i <= k - 2; i++)
        {
            if (s[i] != t[i])
                return void(cout << "No\n");
        }
        for (int i = n - k + 1; i <= n - 2; i++)
        {
            if (s[i] != t[i])
                return void(cout << "No\n");
        }
        cout << "Yes\n";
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
