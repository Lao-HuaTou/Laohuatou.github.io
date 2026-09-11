#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
const int mod = 998244353;

int n, m;
int ar[N];
int ad[N << 2];
int sum[N << 2];
int change[N << 2];
bool update[N << 2];

void up(int i) {
	sum[i] = sum[i << 1] + sum[i << 1 | 1];
}
void uplazy(int i, int v, int n) {
	sum[i] = v * n;
	update[i] = true;
	ad[i] = 0;
	change[i] = v;
}
void adlazy(int i, int v, int n) {
	sum[i] += v * n;
	ad[i] += v;
}
void down(int i, int ln, int rn) {	// 下发任务
	if (update[i]) {
		uplazy(i << 1, change[i], ln);
		uplazy(i << 1 | 1, change[i], rn);
		update[i] = 0;
	}
	if (ad[i] != 0) {
		adlazy(i << 1, ad[i], ln);
		adlazy(i << 1 | 1, ad[i], rn);
		ad[i] = 0;
	}
}

void build(int l, int r, int i) {
	if (l == r) {
		sum[i] = ar[l];
	} else {
		int mid = (l + r) >> 1;
		build(l, mid, i << 1);
		build(mid + 1, r, i << 1 | 1);
		up(i);
	}
	ad[i] = 0;
	update[i] = 0;
	change[i] = 0;
}
void add(int jl, int jr, int jv, int l, int r, int i) {
	if (jl <= l && jr >= r) {
		adlazy(i, jv, r - l + 1);
	} else {
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		if (jl <= mid) {
			add(jl, jr, jv, l, mid, i << 1);
		}
		if (jr > mid) {
			add(jl, jr, jv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}
void upd(int jl, int jr, int jv, int l, int r, int i) {
	if (jl <= l && jr >= r) {
		uplazy(i, jv, r - l + 1);
	} else {
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		if (jl <= mid) {
			upd(jl, jr, jv, l, mid, i << 1);
		}
		if (jr > mid) {
			upd(jl, jr, jv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}
int query(int jl, int jr, int l, int r, int i) {
	if (jl <= l && jr >= r) {
		return sum[i];
	}
	int res = 0;
	int mid = (l + r) >> 1;
	down(i, mid - l + 1, r - mid);
	if (jl <= mid) {
		res += query(jl, jr, l, mid, i << 1);
	}
	if (jr > mid) {
		res += query(jl, jr, mid + 1, r, i << 1 | 1);
	}
	return res;
}

void solve() {
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		cin >> ar[i];
	}
	build(1, n, 1);
	int op, x, y, z;
	while (m--) {
		cin >> op;
		if (op == 1) {
			cin >> x >> y >> z;
			add(x, y, z, 1, n, 1);
		} else {
			cin >> x >> y;
			cout << query(x, y, 1, n, 1) << endl;
		}
	}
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
