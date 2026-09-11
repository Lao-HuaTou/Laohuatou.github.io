// 尤拉有 n 项家庭作业。每项作业的权重 a_i 已知，即尤拉完成作业后将获得的课程分数。
// 尤拉想选择一个作业子集，使总分最大化。但他有一个问题：有些作业太耗时。
// 如果尤拉在 i 和 j（i != j）这两个位置上完成两门功课，那么在这两门功课之间必须有足够多的其他功课；
// 否则，他就会分心，无法完成这两门功课。从形式上看，对于索引为 i 和 j 的任意两个作业，必须满足以下条件:
// abs(i - j) > max(a_i, a_j) 求尤拉选择满足此条件的作业子集所能获得的最大总权重。
// 输入(Input) 第一行包含一个整数  t 测试用例数。每个测试用例的第一行包含一个整数 n 数组的大小。
// 第二行包含 n 个整数 a_1, a_2, ...... , a_n）—— 数组的元素。
// 输出(Output) 对于每个测试用例，输出一个整数——所选任务的最大总权重。

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 树状数组 (Fenwick Tree) 用于查询前缀最大值
struct BIT
{
    int n;
    vector<long long> tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void update(int i, long long val)
    {
        for (; i <= n; i += i & -i)
        {
            tree[i] = max(tree[i], val);
        }
    }

    long long query(int i)
    {
        long long max_val = 0;
        for (; i > 0; i -= i & -i)
        {
            max_val = max(max_val, tree[i]);
        }
        return max_val;
    }
};

void solve()
{
    int n;
    cin >> n;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }

    vector<long long> dp(n + 1, 0);
    vector<vector<int>> activations(n + 2);
    BIT bit(n);
    long long max_ans = 0;

    for (int i = 1; i <= n; i++)
    {
        // 1. 激活那些“冷却时间” (k + a[k] < i) 已结束的元素
        if (i <= n + 1)
        {
            for (int k : activations[i])
            {
                bit.update(k, dp[k]);
            }
        }

        // 2. 查询合法的前置任务 (k < i - a[i]) 的最大 DP 值
        long long max_prev = 0;
        int limit = i - a[i] - 1;
        if (limit >= 1)
        {
            limit = min(limit, n); // 防止越界查询
            max_prev = bit.query(limit);
        }

        // 3. 计算当前的 DP 值
        dp[i] = a[i] + max_prev;
        max_ans = max(max_ans, dp[i]);

        // 4. 将当前索引加入计划，在未来的时间步 i + a[i] + 1 激活
        long long activation_time = (long long)i + a[i] + 1;
        if (activation_time <= n)
        {
            activations[activation_time].push_back(i);
        }
    }

    cout << max_ans << "\n";
}

int main()
{
    // 开启快速 I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
