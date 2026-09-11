#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;	// 节点数
const int M = 1e6 + 5;	// 边数（双向树边乘以 2）
const int power = 19;	// 2^19 = 524288 > N，足够应付 50 万节点

// 链式前向星存树边
int head[N], to[M], nxt[M], edge_cnt;
int deep[N];
int stjump[N][power + 1];
int n, m, s;  // n个点，m次询问，s为根节点

void addEdge(int u, int v) {
	to[++edge_cnt] = v;
	nxt[edge_cnt] = head[u];
	head[u] = edge_cnt;
}

// 补全后的 DFS 预处理
void dfs(int u, int f) {
	deep[u] = deep[f] + 1;
	stjump[u][0] = f;

	// 动态规划转移：u 向上跳 2^p 次方等于先跳 2^(p-1) 次方，再跳 2^(p-1) 次方
	for (int p = 1; p <= power; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}

	// 遍历邻接表
	for (int e = head[u]; e != 0; e = nxt[e]) {
		if (to[e] != f) {
			dfs(to[e], u);
		}
	}
}

// 补全后的 LCA 查询
int lca(int a, int b) {
	// 1. 始终让 a 位于更深的位置
	if (deep[a] < deep[b]) swap(a, b);

	// 2. 利用倍增把 a 提到和 b 相同的深度
	for (int p = power; p >= 0; p--) {
		if (deep[stjump[a][p]] >= deep[b]) {
			a = stjump[a][p];
		}
	}

	// 如果提到同深度时已经相遇，说明 b 就是 a 的祖先
	if (a == b) return a;

	// 3. a 和 b 一起向上翻倍跳，直到跳到 LCA 的下一层
	for (int p = power; p >= 0; p--) {
		if (stjump[a][p] != stjump[b][p]) {
			a = stjump[a][p];
			b = stjump[b][p];
		}
	}

	// 返回他们的父节点即为 LCA
	return stjump[a][0];
}

void solve() {
	cin >> n >> m >> s;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}

	// 预处理，根节点的父亲设为 0，deep[0] 默认为 0
	dfs(s, 0);

	while (m--) {
		int a, b;
		cin >> a >> b;
		cout << lca(a, b) << "\n";
	}
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	solve();
	return 0;
}