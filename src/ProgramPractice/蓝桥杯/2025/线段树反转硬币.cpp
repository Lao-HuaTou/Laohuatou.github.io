#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;

int n, m;
int ar[N];

struct Node {
	int cnt[6];	 // 模 6 余 0~5 的正面朝上数量
	int tot[6];	 // 模 6 余 0~5 的总数量
	int lazy;	 // 6位状压懒标记
} tree[N << 2];

void up(int i) {
	for (int r = 0; r < 6; r++) {
		tree[i].cnt[r] = tree[i << 1].cnt[r] + tree[i << 1 | 1].cnt[r];
	}
}

// 核心：执行翻转操作
void apply(int i, int mask) {
	tree[i].lazy ^= mask;
	for (int r = 0; r < 6; r++) {
		if ((mask >> r) & 1) {
			// 翻转：正面变反面，反面变正面
			tree[i].cnt[r] = tree[i].tot[r] - tree[i].cnt[r];
		}
	}
}

void down(int i) {
	if (tree[i].lazy) {
		apply(i << 1, tree[i].lazy);
		apply(i << 1 | 1, tree[i].lazy);
		tree[i].lazy = 0;
	}
}

void build(int l, int r, int i) {
	tree[i].lazy = 0;
	memset(tree[i].cnt, 0, sizeof(tree[i].cnt));
	memset(tree[i].tot, 0, sizeof(tree[i].tot));
	if (l == r) {
		int rem = l % 6;
		tree[i].tot[rem] = 1;
		tree[i].cnt[rem] = ar[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(l, mid, i << 1);
	build(mid + 1, r, i << 1 | 1);
	for (int r_mod = 0; r_mod < 6; r_mod++) {
		tree[i].tot[r_mod] =
			tree[i << 1].tot[r_mod] + tree[i << 1 | 1].tot[r_mod];
	}
	up(i);
}

void update(int jl, int jr, int mask, int l, int r, int i) {
	if (jl <= l && jr >= r) {
		apply(i, mask);
		return;
	}
	down(i);
	int mid = (l + r) >> 1;
	if (jl <= mid) {
		update(jl, jr, mask, l, mid, i << 1);
	}
	if (jr > mid) {
		update(jl, jr, mask, mid + 1, r, i << 1 | 1);
	}
	up(i);
}

int query(int jl, int jr, int l, int r, int i) {
	if (jl <= l && jr >= r) {
		int sum = 0;
		for (int r_mod = 0; r_mod < 6; r_mod++) {
			sum += tree[i].cnt[r_mod];
		}
		return sum;
	}
	down(i);
	int mid = (l + r) >> 1;
	int res = 0;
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
	for (int i = 1; i <= n; i++) {
		cin >> ar[i];
	}
	build(1, n, 1);

	while (m--) {
		int op, x, y;
		cin >> op >> x >> y;
		if (op == 1) {
			int mask = 0;
			for (int r = 0; r < 6; r++) {
				if (r % 2 == x % 2) {
					mask |= (1 << r);
				}
			}
			update(x, y, mask, 1, n, 1);
		} else if (op == 2) {
			int mask = 0;
			for (int r = 0; r < 6; r++) {
				if (r % 3 == x % 3) {
					mask |= (1 << r);
				}
			}
			update(x, y, mask, 1, n, 1);
		} else if (op == 3) {
			update(x, y, 63, 1, n, 1);	// 63 的二进制是 111111，表示全部翻转
		} else {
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