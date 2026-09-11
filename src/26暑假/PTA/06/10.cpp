// 你正在玩一款卡牌游戏。
// 你手中的牌分为蓝色牌和红色牌两种。最初，你有
// x张蓝色牌和y 张红色牌。此外，还有一个变量k
//初始为 1。
//   然后，你需要打出
//   x + y次牌。对于每次出牌：
//    若你打出了一张蓝色牌，则会令 k 增加 1
// 若你打出了一张红色牌，设出牌后你的剩余手牌数为
//             p，则会造成k×p 点伤害，然后将k 设为 1
// 请你求出你能造成的最大伤害


// 长度为N的 被y个red分成y+1份
// 每份记作 L_i
// SUM L_i =N
// each L_i has value of
// L_i*(L_(i+1)+L_(i+2)+...+L_(y+1))
// ans = SUM L_i*L_j  (1 <= i < j <= y+1)       by: (x+y+c)^2 = x^2 + y^2 + z^2 + 2*(xy+xz+yz)
//     = 1/2*((SUM L_i)^2 - (SUM L_i^2))
//     = 1/2*(N^2 - SUM L_i^2)
#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
    const int N = 2e5 + 5;
const int mod = 998244353;
const int modd = 4294967296;
using namespace std;

int x,y;

void solve()
{
    cin >> x >> y;//x blue   y red
    int n = x + y;
    int a = n / (y + 1);
    int b = x + (1 - a) * y - a;
    int c = y + 1 - b;
    int vb = (a + 1)*(a+1);
    int vc = a*a;
    int ans = n * n - b * vb - c * vc;
    ans >>= 1;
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
