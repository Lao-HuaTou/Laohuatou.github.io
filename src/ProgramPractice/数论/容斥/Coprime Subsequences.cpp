// 最大公约数为1的子序列数量
// 给你一个数组，返回有多少个子序列的最大公约数是1
// 结果可能很大对1000000007取模
// 测试链接 : https://www.luogu.com.cn/problem/CF803F
// 测试链接 : https://codeforces.com/problemset/problem/803/F
// 1 <= n <= 10^5
// 1 <= nums[i] <= 10^5
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 2e5 + 5;
const int mod = 1e9+7;
using namespace std;

int n, m, k;
int cnt[N];

int f[N], F[N];
int mpow(int x,int y){
    int res = 1;
    while(y){
        if(y&1){
            res = (res * x) % mod;
        }
        x = (x * x) % mod;
        y >>= 1;
    }
    return res;
}
void solve()
{
    cin >> n;
    int x;

    for (int i = 1; i <= n;i++){
        cin >> x;
        cnt[x]++;
    }
    for (int i = 100000; i >=1 ;i--){
        int cur = 0;
        for (int j = i; j <= 100000;j+=i){
            cur += cnt[j];
        }
        f[i] = mpow(2, cur) - 1;
        for (int j = i + i; j <= 100000;j+=i){
            f[i] = (f[i] - f[j] + mod) % mod;
        }
    }
    cout << f[1] << endl;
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