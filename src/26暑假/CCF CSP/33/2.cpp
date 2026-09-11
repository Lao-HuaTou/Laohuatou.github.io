#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
const int N = 2e3 + 5;
const int mod = 998244353;
using namespace std;

int n, m, k;
// string s1[N];
// string s2[N];
void mtolower(string&s){
    for(auto&c:s){
        if(c<='Z'&&c>='A'){
            c = c + 32;
        }
    }
}
map<string, int> mp,mp2;

int cnt1, cnt2;
void solve()
{
    cin >> n >> m;
    string s;
    for (int i = 1; i <= n; i++)
    {
        cin >> s;
        mtolower(s);
        if(!mp[s]){
            cnt2++;
        }
        mp[s] = 1;
    }
    for (int i = 1; i <= m;i++){
        cin >> s;
        mtolower(s);
        if(!mp[s]){
            cnt2++;
            
        }
        else if(!mp2[s]){
            cnt1++;
        }
        mp2[s] = 1;
        mp[s] = 1;
    }
    cout << cnt1 << '\n'
         << cnt2 << '\n';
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