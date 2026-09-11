#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 500005;

// 操作的左右端点
int X[MAXN], Y[MAXN];
// ops[u] 存储节点 u 参与的所有操作的编号（按时间顺序）
vector<int> ops[MAXN];

// 2-SAT 相关的图和 Tarjan 数据结构
vector<int> adj[MAXN * 2];
int dfn[MAXN * 2], low[MAXN * 2], scc[MAXN * 2];
bool in_stk[MAXN * 2];
int stk[MAXN * 2];
int timer_cnt, scc_cnt, top_idx;

// Tarjan 算法找强连通分量 (SCC)
void tarjan(int u)
{
    dfn[u] = low[u] = ++timer_cnt;
    stk[++top_idx] = u;
    in_stk[u] = true;
    for (int v : adj[u])
    {
        if (!dfn[v])
        {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        }
        else if (in_stk[v])
        {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u])
    {
        scc_cnt++;
        int v;
        do
        {
            v = stk[top_idx--];
            in_stk[v] = false;
            scc[v] = scc_cnt;
        } while (u != v);
    }
}

// 获取变量的节点编号：
// e 是操作编号，u 是节点。如果 u 是操作的左端点 X，则代表 u 赢的变量是 2*e
// 否则（u 是 Y），代表 u 赢的变量是 2*e + 1
int get_lit(int u, int e)
{
    if (u == X[e])
        return 2 * e;
    return 2 * e + 1;
}

// 添加 2-SAT 的 OR 条件 (u ∨ v)
// 等价于建两条推导边： ¬u -> v  和  ¬v -> u
// 注意：节点编号 ^ 1 就代表对该状态取反（比如 2*e 和 2*e+1 互为取反）
void add_or(int u, int v)
{
    adj[u ^ 1].push_back(v);
    adj[v ^ 1].push_back(u);
}

// 求解 2-SAT 并判断是否有解
bool solve_2sat(int M)
{
    // 初始化 Tarjan 状态
    timer_cnt = scc_cnt = top_idx = 0;
    for (int i = 0; i < 2 * M; i++)
    {
        dfn[i] = low[i] = scc[i] = 0;
        in_stk[i] = false;
    }

    // 跑 Tarjan
    for (int i = 0; i < 2 * M; i++)
    {
        if (!dfn[i])
            tarjan(i);
    }

    // 判断是否有逻辑悖论（u 和 ¬u 在同一个环里）
    for (int i = 0; i < M; i++)
    {
        if (scc[2 * i] == scc[2 * i + 1])
            return false;
    }
    return true;
}

void solve()
{
    int n;
    cin >> n;
    int M = n - 1; // 操作总数

    // 初始化 / 清空上一组测试数据
    for (int i = 1; i <= n; i++)
        ops[i].clear();

    // 读入操作，并记录每个节点参与的操作时间线
    for (int i = 0; i < M; i++)
    {
        cin >> X[i] >> Y[i];
        ops[X[i]].push_back(i);
        ops[Y[i]].push_back(i);
    }

    // ==========================================
    // 尝试构造 MEX = 1
    // ==========================================
    for (int i = 0; i < 2 * M; i++)
        adj[i].clear();

    for (int i = 1; i <= n; i++)
    {
        if (ops[i].size() == 1)
        {
            // 情况 A：只参与 1 次操作，绝对不能赢。 (¬W ∨ ¬W)
            int e = ops[i][0];
            int lit = get_lit(i, e);
            add_or(lit ^ 1, lit ^ 1);
        }
        else if (ops[i].size() >= 2)
        {
            // 情况 B：参与多次操作。若赢最后一次(L)，必赢倒数第二次(P)。 (¬L ∨ P)
            int L = ops[i].back();
            int P = ops[i][ops[i].size() - 2];
            add_or(get_lit(i, L) ^ 1, get_lit(i, P));
        }
    }

    if (solve_2sat(M))
    {
        cout << 1 << "\n";
        for (int i = 0; i < M; i++)
        {
            // 拓扑排序选值：SCC 编号小的排在逻辑链下游，赋 True 更安全
            if (scc[2 * i] < scc[2 * i + 1])
                cout << X[i] << (i == M - 1 ? "" : " ");
            else
                cout << Y[i] << (i == M - 1 ? "" : " ");
        }
        cout << "\n";
        return;
    }

    // ==========================================
    // 发生冲突退而求其次，构造 MEX = 2
    // ==========================================
    for (int i = 0; i < 2 * M; i++)
        adj[i].clear();

    for (int i = 1; i <= n; i++)
    {
        if (ops[i].size() >= 2)
        {
            // 不能同时赢下最后两次操作。 (¬L ∨ ¬P)
            int L = ops[i].back();
            int P = ops[i][ops[i].size() - 2];
            add_or(get_lit(i, L) ^ 1, get_lit(i, P) ^ 1);
        }
    }

    // 数学证明过 MEX=2 的图是 DAG（有向无环图），必然有解，所以直接跑即可
    solve_2sat(M);
    cout << 2 << "\n";
    for (int i = 0; i < M; i++)
    {
        if (scc[2 * i] < scc[2 * i + 1])
            cout << X[i] << (i == M - 1 ? "" : " ");
        else
            cout << Y[i] << (i == M - 1 ? "" : " ");
    }
    cout << "\n";
}

int main()
{
    // 极其关键的快读优化：关闭同步流，防止多组数据导致 TLE
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    if (cin >> T)
    {
        while (T--)
            solve();
    }
    return 0;
}