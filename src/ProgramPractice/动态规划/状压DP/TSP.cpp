#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 20;
const int mod = 998244353;
// 售货员的难题 - TSP问题
// 某乡有n个村庄(1<=n<=20)，有一个售货员，他要到各个村庄去售货
// 各村庄之间的路程s(1<=s<=1000)是已知的
// 且A村到B村的路程，与B到A的路大多不同(有向带权图)
// 为了提高效率，他从商店出发到每个村庄一次，然后返回商店所在的村，
// 假设商店所在的村庄为1
// 他不知道选择什么样的路线才能使所走的路程最短
// 请你帮他选择一条最短的路
// 测试链接 : https://www.luogu.com.cn/problem/P1171

int n, m;
int mat[N][N];
int dp[1 << N][N];

int f(int s, int c) {
	if (s == 0) {
		return mat[c][0];
	}
	if (dp[s][c] != -1) {
		return dp[s][c];
	}
	int ans = 1e18;
	for (int i = 0; i < n; i++) {
		if (i == c) continue;
		if ((s & (1 << i))) {
			ans = min(ans, mat[c][i] + f(s ^ (1 << i), i));
		}
	}
	dp[s][c] = ans;
	return ans;
}
void solve() {
	cin >> n;
	memset(dp, -1, sizeof(dp));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cin >> mat[i][j];
		}
	}
	cout << f(((1 << n) - 1) ^ 1, 0);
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
