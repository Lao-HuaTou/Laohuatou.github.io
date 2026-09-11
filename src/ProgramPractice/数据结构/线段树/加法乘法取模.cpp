#include <bits/stdc++.h>
using namespace std;
#define int long long  // 涉及乘法，必须开 long long 防止中途溢出

const int N = 1e5 + 5;

int n, q, mod;	// 题目中的 m 对应这里的全局变量 mod
int ar[N];
int sum[N << 2];
int ad[N << 2];
int mul[N << 2];  // 乘法标记

void up(int i) {
	sum[i] = (sum[i << 1] + sum[i << 1 | 1]) % mod;
}

// 乘法标记下传：不仅 sum 和 mul 要乘，原有的加法标记 ad 也要跟着乘
void mullazy(int i, int v) {
	sum[i] = (sum[i] * v) % mod;
	mul[i] = (mul[i] * v) % mod;
	ad[i] = (ad[i] * v) % mod;
}

// 加法标记下传：照常维护
void adlazy(int i, int v, int len) {
	sum[i] = (sum[i] + v * len) % mod;
	ad[i] = (ad[i] + v) % mod;
}

void down(int i, int ln, int rn) {
	// 先下传乘法标记
	if (mul[i] != 1) {
		mullazy(i << 1, mul[i]);
		mullazy(i << 1 | 1, mul[i]);
		mul[i] = 1;	 // 乘法标记恢复为 1
	}
	// 再下传加法标记
	if (ad[i] != 0) {
		adlazy(i << 1, ad[i], ln);
		adlazy(i << 1 | 1, ad[i], rn);
		ad[i] = 0;	// 加法标记恢复为 0
	}
}

void build(int l, int r, int i) {
	mul[i] = 1;	 // 乘法初始化为 1
	ad[i] = 0;
	if (l == r) {
		sum[i] = ar[l] % mod;
	} else {
		int mid = (l + r) >> 1;
		build(l, mid, i << 1);
		build(mid + 1, r, i << 1 | 1);
		up(i);
	}
}

// 操作 1：区间乘法
void multiply(int jl, int jr, int jv, int l, int r, int i) {
	if (jl <= l && jr >= r) {
		mullazy(i, jv);
	} else {
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		if (jl <= mid) {
			multiply(jl, jr, jv, l, mid, i << 1);
		}
		if (jr > mid) {
			multiply(jl, jr, jv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

// 操作 2：区间加法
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

// 操作 3：区间求和查询
int query(int jl, int jr, int l, int r, int i) {
	if (jl <= l && jr >= r) {
		return sum[i];
	}
	int mid = (l + r) >> 1;
	down(i, mid - l + 1, r - mid);
	int res = 0;
	if (jl <= mid) {
		res = (res + query(jl, jr, l, mid, i << 1)) % mod;
	}
	if (jr > mid) {
		res = (res + query(jl, jr, mid + 1, r, i << 1 | 1)) % mod;
	}
	return res;
}

void solve() {
	cin >> n >> q >> mod;
	for (int i = 1; i <= n; ++i) {
		cin >> ar[i];
	}
	build(1, n, 1);
	while (q--) {
		int op, x, y, z;
		cin >> op;
		if (op == 1) {	// 区间乘
			cin >> x >> y >> z;
			multiply(x, y, z, 1, n, 1);
		} else if (op == 2) {  // 区间加
			cin >> x >> y >> z;
			add(x, y, z, 1, n, 1);
		} else {  // 区间查
			cin >> x >> y;
			cout << query(x, y, 1, n, 1) << "\n";
		}
	}
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int tt = 1;
	// cin >> tt;
	for (int i = 1; i <= tt; i++) {
		solve();
	}
	return 0;
}