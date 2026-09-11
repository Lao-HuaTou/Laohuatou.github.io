#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve()
{
    int n, m;
    cin >> n >> m;

    // 动态分配内存，防止 n, m 差距过大时开静态二维大数组导致爆内存 (MLE)
    // 下标从 1 开始，所以开 n+2 和 m+2
    vector<vector<long long>> a(n + 2, vector<long long>(m + 2, 0));
    vector<long long> diag_sum(n + m + 2, 0); // 记录每条对角线的原始总和
    vector<long long> diag_cnt(n + m + 2, 0); // 记录每条对角线有多少个格子

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cin >> a[i][j];
            diag_sum[i + j] += a[i][j];
            diag_cnt[i + j]++;
        }
    }

    // ==========================================
    // 特判：只有一行或一列的情况（没有分叉路，只能直走）
    // ==========================================
    if (n == 1 || m == 1)
    {
        bool ok = true;
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                if (a[i][j] != a[1][1])
                    ok = false; // 必须所有数字一开始就相等
            }
        }
        if (ok)
            cout << 0 << "\n";
        else
            cout << -1 << "\n";
        return;
    }

    // ==========================================
    // 铁律一：看起点，定终局
    // ==========================================
    // diag_sum[3] 就是 a[1][2] + a[2][1] 的和
    // 总操作数 K = a[1][2] + a[2][1] - 2 * a[1][1]
    long long K = diag_sum[3] - 2 * a[1][1];

    // 如果算出来的操作数是负的，说明一开始起点数字就太大了，无解
    if (K < 0)
    {
        cout << -1 << "\n";
        return;
    }

    // 目标值 X = a[1][1] + K
    long long X = a[1][1] + K;

    // ==========================================
    // 铁律二 & 铁律三：算饥渴度，查对角线总量
    // ==========================================
    // 这里我们不仅检查了对角线总量，顺便把 a 数组变成了 "饥渴度" 数组
    vector<vector<long long>> in_need = a; // 记录每个格子【还需要吸入多少水】
    vector<vector<long long>> out_cap = a; // 记录每个格子【还能提供多少水】

    for (int c = 2; c <= n + m; c++)
    {
        // 检查：操作后，这条对角线的总和必须是 X * 格子数
        // 原始总和 + 每次操作经过一次 (+K) 必须等于目标总和
        if (diag_sum[c] + K != X * diag_cnt[c])
        {
            cout << -1 << "\n";
            return;
        }

        // 把这条对角线上的格子全转换成 "饥渴度" (需要被经过的次数)
        for (int i = max(1, c - m); i <= min(n, c - 1); i++)
        {
            int j = c - i;
            long long need = X - a[i][j];

            // 如果原本的值已经大于目标值了，无解
            if (need < 0)
            {
                cout << -1 << "\n";
                return;
            }

            // 初始化：每个格子既需要吸入 need 这么多水，也将对外排出 need 这么多水
            in_need[i][j] = need;
            out_cap[i][j] = need;
        }
    }

    // ==========================================
    // 铁律四：强制引流，验证水流连通性
    // ==========================================
    // 像切面包一样，一条一条对角线往下扫（右上到左下）
    for (int c = 2; c <= n + m; c++)
    {
        for (int i = max(1, c - m); i <= min(n, c - 1); i++)
        {
            int j = c - i;

            // 源头 (1,1) 自己产水，不需要去吸别人的水
            if (i == 1 && j == 1)
                continue;

            // 第一步：无路可退，强制吃掉上方格子的所有剩水
            long long from_top = min(in_need[i][j], out_cap[i - 1][j]);
            in_need[i][j] -= from_top;     // 我吃饱了 from_top 这么多
            out_cap[i - 1][j] -= from_top; // 上方格子成功排出了 from_top 这么多

            // 第二步：如果我还没吃饱，继续吃左边格子的剩水
            long long from_left = min(in_need[i][j], out_cap[i][j - 1]);
            in_need[i][j] -= from_left;     // 我又吃饱了 from_left 这么多
            out_cap[i][j - 1] -= from_left; // 左方格子成功排出了 from_left 这么多
        }
    }

    // ==========================================
    // 最终清算：首尾相顾
    // ==========================================
    // 源头没法向任何人吸水，所以它的 in_need 肯定没动过，手动清零
    in_need[1][1] = 0;
    // 终点没法向任何人排水，所以它的 out_cap 肯定没动过，手动清零
    out_cap[n][m] = 0;

    // 检查是否完美连通：所有格子的输入和输出必须完美降到 0
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            // 只要有一个格子没吃饱，或者有水排不出去，说明半路堵死了，无解
            if (in_need[i][j] > 0 || out_cap[i][j] > 0)
            {
                cout << -1 << "\n";
                return;
            }
        }
    }

    // 一切完美，输出操作数
    cout << K << "\n";
}

int main()
{
    // 提升 cin/cout 读写速度的玄学两行
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (cin >> t)
    {
        while (t--)
        {
            solve();
        }
    }
    return 0;
}