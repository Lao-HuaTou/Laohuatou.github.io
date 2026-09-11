#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int mod = 998244353;

int n, m, k;
int a[N], b[N];

int ck(int x) {
	int res = 0;
	for (int i = 1; i <= n; i++) {
		int t = upper_bound(b + 1, b + 1 + n, x - a[i]) - b - 1;
		res += t;
	}
	return res >= k;
}
void solve() {
	cin >> n >> m >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		cin >> b[i];
	}
	sort(b + 1, b + 1 + n);
	int mid;
	int l = 0, r = 1e18;
	int ans;
	while (l <= r) {
		mid = (l + r) / 2;
		if (ck(mid)) {
			r = mid - 1;
			ans = mid;
		} else
			l = mid + 1;
	}
	cout << ans;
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