#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, k;
int s;
void solve()
{
    cin >> n >> k;
    int last = 0, ans = 1, nxt = 0;
    cin >> s;
    if(s==-1){
        last = 1;
    }
    else {
        nxt = 1;
    }
    for (int i = 2; i <= n; i++)
    {
        cin >> s;
        if(s==1){
            nxt = nxt + ans;
            ans = ans + last;
            last = 0;
        }
        else {
            last = last + ans;
            ans = ans + nxt;
            nxt = 0;
        }
        last %= mod;
        ans %= mod;
        nxt &= mod;
    }
    cout << ans << endl;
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