#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;
const int M = 1e6 + 5;	// 树边双向
const int Q = 1e6 + 5;	// 询问边双向

// 树边的链式前向星
int headEdge[N], edgeTo[M], edgeNext[M], edge_tot;
// 询问边的链式前向星（Tarjan 核心：把询问当成图的边存起来）
int headQuery[N], queryTo[Q], queryNext[Q], queryIndex[Q], query_tot;

bool visited[N];
int father[N];
int ans[Q];	 // 存储第 i 个询问的最终答案
int n, m, s;

void addTreeEdge(int u, int v) {
	edgeTo[++edge_tot] = v;
	edgeNext[edge_tot] = headEdge[u];
	headEdge[u] = edge_tot;
}

void addQueryEdge(int u, int v, int idx) {
	queryTo[++query_tot] = v;
	queryNext[query_tot] = headQuery[u];
	queryIndex[query_tot] = idx;  // 记录这是第几个询问
	headQuery[u] = query_tot;
}

// 核心补全：并查集路径压缩查找函数
int find(int x) {
	if (father[x] == x) return x;
	return father[x] = find(father[x]);	 // 路径压缩
}

// 补全后的 Tarjan 离线算法
void tarjan(int u, int f) {
	visited[u] = true;

	// 1. 先向下递归子树
	for (int e = headEdge[u]; e != 0; e = edgeNext[e]) {
		int v = edgeTo[e];
		if (v != f) {
			tarjan(v, u);
			// 关键：子树处理完后，将子树根节点的并查集父亲指向当前父节点
			father[v] = u;
		}
	}

	// 2. 子树全部回溯完后，处理与当前节点 u 相关的所有离线询问
	for (int e = headQuery[u]; e != 0; e = queryNext[e]) {
		int v = queryTo[e];
		if (visited[v]) {
			// 如果查询的另一个节点 v 已经访问过并回溯到了某个祖先
			// 那么 u 和 v 的 LCA 就是 v 在并查集中的最远代表元
			ans[queryIndex[e]] = find(v);
		}
	}
}

void solve() {
	cin >> n >> m >> s;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		addTreeEdge(u, v);
		addTreeEdge(v, u);
	}

	// 读取询问并双向建询问边
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		addQueryEdge(u, v, i);
		addQueryEdge(v, u, i);
	}

	// 核心初始化：并查集初始化，每个节点的父亲起初是自己
	for (int i = 1; i <= n; i++) {
		father[i] = i;
	}

	// 从根节点开始单次 DFS 搞定一切
	tarjan(s, 0);

	// 顺次输出离线保存的答案
	for (int i = 1; i <= m; i++) {
		cout << ans[i] << "\n";
	}
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	solve();
	return 0;
}