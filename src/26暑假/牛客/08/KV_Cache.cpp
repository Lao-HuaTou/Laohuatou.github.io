// Belady 最佳淘汰算法(OPT)
// 当缓存满了必须删东西时，永远去删那个在未来最晚才会被再次访问的元素（如果以后都不访问了，视作下一次访问在正无穷远）。
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 1e6 + 5;
const int mod = 998244353;
using namespace std;

int n, m;
string s[N];
int tr[N][26];
int cnt[N];
int idx = 0;

void insert(string s)
{
    int p = 0;
    for (int i = 0; i < s.size(); i++)
    {
        int c = s[i] - 'a';
        if (!tr[p][c])
        {
            tr[p][c] = ++idx;
        }
        p = tr[p][c];
        cnt[p]++;
    }
}
int get()
{
    vector<int> w;
    for (int i = 1; i <= idx; i++)
    {
        w.push_back(cnt[i]);
    }
    sort(w.begin(), w.end(), greater<int>());
    int res = 0;
    int mm = min((int)w.size(), m);
    for (int i = 0; i < mm; i++)
    {
        res += w[i];
    }

    return res;
}
void solve()
{
    cin >> n >> m;
    int total = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> s[i];
        total += s[i].length();
        insert(s[i]);
    }

    cout << total - get() + min(m, idx) << endl;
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
