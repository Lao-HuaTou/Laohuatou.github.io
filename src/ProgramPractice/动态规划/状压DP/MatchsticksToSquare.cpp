#include <bits/stdc++.h>
using namespace std;
#define int long long
// 火柴拼正方形
// 你将得到一个整数数组 matchsticks
// 其中 matchsticks[i] 是第 i 个火柴棒的长度
// 你要用 所有的火柴棍 拼成一个正方形
// 你 不能折断 任何一根火柴棒，但你可以把它们连在一起，而且每根火柴棒必须
// 使用一次 如果你能拼出正方形，则返回 true ，否则返回 false 测试链接 :
// https://leetcode.cn/problems/matchsticks-to-square/
const int N = 16;
const int mod = 998244353;

int n, m[N];
int dp[1 << (N + 1)];
int d;
// fin  already
// sta  1111111   1011110
// carry   dang qian
int dfs(int fin, int sta, int carry) {
	if (fin == 4) {
		return sta == 0;
	} else if (sta == 0) {
		return 0;
	}
	if (dp[sta] != 0) {
		return dp[sta];
	}
	int ans = 0;
	for (int i = 0; i < n; i++) {
		if ((sta & (1 << i))) {
			int cur = m[i];
			if (carry + cur == d) {
				ans = dfs(fin + 1, sta ^ (1 << i), 0);
			} else if (carry + cur < d) {
				ans = dfs(fin, sta ^ (1 << i), carry + cur);
			}
			if (ans) break;
		}
	}
	dp[sta] = ans ? 1 : -1;
	return ans;
}

void solve() {
	cin >> n;
	int sum = 0;
	for (int i = 0; i < n; i++) {
		cin >> m[i];
		sum += m[i];
	}
	if (sum % 4 != 0) {
		cout << "false\n";
		exit(0);
	}
	d = sum / 4;
	int ans = dfs(0, (1 << n) - 1, 0);
	if (ans) {
		cout << "true\n";
	} else
		cout << "false\n";
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int tt = 1;
	// cin>>tt;
	for (int i = 1; i <= tt; i++) {
		solve();
	}
	return 0;
}
