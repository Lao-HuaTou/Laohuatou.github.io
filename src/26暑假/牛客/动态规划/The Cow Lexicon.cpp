#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int mod = 998244353;

string word[700];
string g;
int dp[700];
int n, m;
int ans = 0;
void solve()
{
    cin >> n >> m;
    cin >> g;
    for(int i=0;i<n;i++){
        cin>>word[i];
    }
    dp[0] = 0;
    for (int i = 1; i <= m; i++)
    {
        dp[i] = dp[i - 1] + 1;
        for (int k = 0; k < n;k++){
            string cur = word[k];
            int len = cur.length();
            int p_g = i - 1;
            int p_w = len - 1;
            if(i>=len){
                while(p_g >= 0 && p_w >= 0){
                    if(g[p_g]==cur[p_w]){
                        p_w--;
                    }
                    p_g--;
                
                }
                if(p_w<0){
                    dp[i] = min(dp[i], dp[p_g + 1] + (i-(p_g+1))-len);
                }
            }
        }
    }
    cout<<dp[m]<<endl;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    //cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}
