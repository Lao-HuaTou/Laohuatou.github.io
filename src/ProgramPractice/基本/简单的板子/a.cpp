#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;	// 节点数
const int M = 1e6 + 5;	// 边数（双向树边乘以 2）
const int power = 19;	// 2^19 = 524288 > N，足够应付 50 万节点
int n, m, s;
struct edge {
	int to, nxt, w;
} e[N << 1], q[M];
int head[N];
int c;
void add(int u, int v) {
	e[++c].to = v;
	e[c].nxt = head[u];
	head[u] = c;
}
int headq[N], cq;
void addq(int u, int v, int idx) {
	q[++cq].to = v;
	q[cq].nxt = head[u];
	q[cq].w = idx;
	headq[u] = cq;
}
int dep[N];
int stjump[N][20];

void dfs(int u, int f) {
	dep[u] = dep[f] + 1;
	stjump[u][0] = f;
	for (int i = 1; i <= power; i++) {
		stjump[u][i] = stjump[stjump[u][i - 1]][i - 1];
	}
	for (int i = head[u]; i; i = e[i].nxt) {
		if (e[i].to != f) {
			dfs(e[i].to, u);
		}
	}
}

int lca(int a, int b) {
	if (dep[a] < dep[b]) swap(a, b);  // 保证a在更深的位置
	// 2. 利用倍增把 a 提到和 b 相同的深度
	for (int i = power; i >= 0; i--) {
		if (dep[stjump[a][i]] >= dep[b]) {
			a = stjump[a][i];
		}
	}
	if (a == b) return a;
	for (int i = power; i >= 0; i--) {
		if (stjump[a][i] != stjump[b][i]) {
			a = stjump[a][i];
			b = stjump[b][i];
		}
	}

	return stjump[a][0];
}

bool vis[N];
int p[N];
int ans[M];
int find(int x) {
	if (p[x] == x)
		return x;
	else
		return p[x] = find(p[x]);
}
void tarjan(int u, int f) {
	vis[u] = true;
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		if (v != f) {
			tarjan(v, u);
			p[v] = u;
		}
	}
	for (int i = headq[u]; i; i = q[i].nxt) {
		int v = q[i].to;
		if (vis[v]) {
			int idx = q[i].w;
			ans[idx] = find(v);
		}
	}
}

int n;
vector<int> b;	   // 原始数据
vector<int> alls;  // 专门用来去重、排序的“查账本”

void f() {
	// 1. 把数据塞进账本
	alls = b;

	// 2. 账本负责排序、去重
	sort(alls.begin(), alls.end());
	alls.erase(unique(alls.begin(), alls.end()), alls.end());

	// 3. 拿着干净的账本，去修改原数组 b（用 alls.size() 或者 b.size()
	// 都可以，绝对安全）
	for (int i = 0; i < b.size(); i++) {
		b[i] = lower_bound(alls.begin(), alls.end(), b[i]) - alls.begin();
	}
}
// {30, 10, 20, 20, 30} 映射成 {2, 0, 1, 1, 2}

vector<int> get(string s) {
	vector<int> nxt;
	int m = s.length();
	nxt.resize(m);
	if (m == 1) return {-1};
	nxt[0] = -1;
	nxt[1] = 0;
	int i = 2;
	int cn = 0;
	while (i < m) {
		if (s[i - 1] == s[cn]) {
			nxt[i++] = ++cn;
		} else if (cn > 0) {
			cn = nxt[cn];
		} else {
			nxt[i++] = 0;
		}
	}
	return nxt;
}

int kmp(string s, string t) {
	int n = s.length();
	int m = t.length();
	if (m == 0) return true;
	vector<int> nxt = get(t);
	int i = 0, j = 0;
	while (i < n && j < m) {
		if (s[i] == t[j]) {
			i++, j++;
		} else if (j == 0) {
			i++;
		} else {
			j = nxt[j];
		}
	}
	return j == m ? (i - j) : -1;
}