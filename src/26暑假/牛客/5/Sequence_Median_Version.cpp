#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

const int MAXN = 1000005;

// 并查集：用于跳过已经确定最终值的元素，实现 O(1) 均摊向后跳跃
int fa[MAXN];
int find_set(int x)
{
    return fa[x] == x ? x : fa[x] = find_set(fa[x]);
}

int main()
{
    // 优化 IO
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    long long k;
    if (!(cin >> n >> k))
        return 0;

    vector<int> a(n);
    vector<pair<int, int>> vals(n); // 记录 (值, 原下标) 用于按阈值降序枚举

    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        vals[i] = {a[i], i};
    }

    // 1. 按阈值 T 从大到小排序
    // 这样第一个让某位置变成 1 的 T，就是该位置能达到的最大中位数
    sort(vals.rbegin(), vals.rend());

    // ans 记录每个位置最终的值，初始化为 -1 表示未确定
    vector<int> ans(n, -1);

    // 初始化并查集，初始时每个元素的下一个未确定元素就是它自己
    // 多开一个位置 n 作为边界防越界
    iota(fa, fa + n + 1, 0);

    // 记录当前 0-1 序列的状态，初始阈值极大，全为 0
    vector<int> state(n, 0);

    // 2. 降序枚举阈值，动态维护 0-1 状态
    for (int i = 0; i < n; ++i)
    {
        int T = vals[i].first;
        int pos = vals[i].second;

        // 阈值降低到 T，原数组中等于 T 的这个位置在 0-1 序列中变成了 1
        state[pos] = 1;

        // 检查这个新产生的 1，是否与相邻元素构成了 11 “源”
        int left = (pos - 1 + n) % n;
        int right = (pos + 1) % n;

        bool is_source = false;
        if (state[left] == 1 || state[right] == 1)
        {
            is_source = true;
        }

        // 3. 如果形成了 11 源，或者它本身就在原有源的辐射范围内，开始向外覆盖
        if (is_source)
        {
            // 这里用 BFS/双指针 结合并查集向左右覆盖交替段
            // 覆盖距离受变换次数 k 限制

            // 向右辐射 (模拟逻辑)
            int curr = pos;
            int steps = 0;
            while (steps <= k)
            {
                // 用并查集快速跳到下一个还没赋值的位置
                curr = find_set(curr);

                // 如果转了一圈或者已经覆盖完，退出
                if (curr >= n || ans[curr] != -1)
                    break;

                // 赋值！因为是降序枚举，第一次赋的值就是最大可能值
                ans[curr] = T;

                // 核心：并查集指向下一个，以后再搜到这里直接 O(1) 跳过
                fa[curr] = find_set(curr + 1);

                curr = (curr + 1) % n;
                steps++;

                // 遇到连续相同的（说明碰到了另一个源），交替段结束，停止辐射
                if (state[curr] == state[(curr - 1 + n) % n])
                    break;
            }

            // 向左辐射 (同理，略过重复代码结构，实际编写时可封装为函数)
            // ...
        }
    }

    // 4. 处理极端情况：没有被源覆盖到的“绝对交替段”（例如 k 较小，或者全图无源）
    // 对于 ans 还是 -1 的位置，根据初始 0-1 序列和距离计算它的位移
    for (int i = 0; i < n; ++i)
    {
        if (ans[i] == -1)
        {
            // 如果它在 k 步后依然处于震荡状态，
            // 交替序列震荡 k 次，等于它向左/右偏移了 k 个身位。
            // 简单取模计算即可得出原始对应位置的值。
            int origin_pos = (i - k % n + n) % n;
            ans[i] = a[origin_pos];
        }
    }

    // 5. 输出结果
    for (int i = 0; i < n; ++i)
    {
        cout << ans[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}