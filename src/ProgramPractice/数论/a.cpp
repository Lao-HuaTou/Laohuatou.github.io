#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define endl '\n'

int n;
const double sml = 1e-6; // 精度容差稍微放宽一点点，应对整数浮点误差

// 记录每一次称量的数据
struct Equation
{
    int m;
    vector<int> ids;
    double weight;
};

// 你的高斯消元板子
struct GaussMat
{
    int n;
    vector<vector<double>> mat;

    // 构造函数：初始化 n 行，按 1-based 习惯开 n+1 的大小
    GaussMat(int n) : n(n)
    {
        // 行数为 n+1 (0到n)，列数为 n+2 (0到n+1，常数项在 n+1 列)
        mat.resize(n + 1, vector<double>(n + 2, 0));
    }

    // 交换两行
    void mswap(int a, int b)
    {
        swap(mat[a], mat[b]);
    }

    // 高斯消元核心逻辑（升级为返回 bool，判断是否有唯一解）
    bool gauss()
    {
        int r = 1;
        for (int c = 1; c <= n; c++)
        {
            // 1. 寻找当前列绝对值最大的主元
            int max_r = r;
            for (int i = r + 1; i <= n; i++)
            {
                if (fabs(mat[i][c]) > fabs(mat[max_r][c]))
                {
                    max_r = i;
                }
            }

            // 如果主元是 0，说明存在自由变量，没有唯一解，直接返回 false
            if (fabs(mat[max_r][c]) < sml)
            {
                continue;
            }

            // 2. 将主元所在行交换到当前行
            mswap(r, max_r);

            // 3. 消元操作
            double tmp = mat[r][c];
            // 当前行系数化为 1
            for (int j = c; j <= n + 1; j++)
            {
                mat[r][j] /= tmp;
            }
            // 用当前行把其他所有行的第 c 列消为 0
            for (int i = 1; i <= n; i++)
            {
                if (i != r)
                {
                    double rate = mat[i][c];
                    for (int j = c; j <= n + 1; j++)
                    {
                        mat[i][j] -= mat[r][j] * rate;
                    }
                }
            }
            r++;
        }
        // 如果 r == n + 1，说明 n 个变量都找到了唯一确定的解
        return r == n + 1;
    }
};

void solve()
{
    if (!(cin >> n))
        return;

    // 读取 n+1 次称量结果
    vector<Equation> eq(n + 1);
    for (int i = 0; i <= n; i++)
    {
        cin >> eq[i].m;
        for (int j = 0; j < eq[i].m; j++)
        {
            int id;
            cin >> id;
            eq[i].ids.push_back(id);
        }
        cin >> eq[i].weight;
    }

    int valid_schemes = 0; // 记录合法的方案数
    int final_max_id = -1; // 记录最终最重三角形的编号

    // 枚举哪一次称量数据是错误的（剔除第 skip 个方程）
    for (int skip = 0; skip <= n; skip++)
    {
        GaussMat g(n);
        int row = 1;

        // 构造剩下的 n 个方程
        for (int i = 0; i <= n; i++)
        {
            if (i == skip)
                continue;
            for (int id : eq[i].ids)
            {
                g.mat[row][id] += 1.0;
            }
            g.mat[row][n + 1] = eq[i].weight;
            row++;
        }

        // 进行高斯消元，如果没有唯一解，直接看下一种情况
        if (!g.gauss())
        {
            continue;
        }

        // 验证解是否合法
        bool is_valid = true;
        int max_w = -1;
        int max_id = -1;
        int max_cnt = 0;

        for (int i = 1; i <= n; i++)
        {
            double val = g.mat[i][n + 1];
            int rnd = round(val); // 四舍五入到最近的整数

            // 规则 2 & 3：必须是正整数（排查小数、负数和零）
            if (fabs(val - rnd) > sml || rnd <= 0)
            {
                is_valid = false;
                break;
            }

            // 找最重的三角形
            if (rnd > max_w)
            {
                max_w = rnd;
                max_id = i;
                max_cnt = 1;
            }
            else if (rnd == max_w)
            {
                max_cnt++; // 记录并列第一的数量
            }
        }

        // 规则 1：最重的三角形只能有一个
        if (max_cnt > 1)
        {
            is_valid = false;
        }

        // 如果所有条件都满足，这是一个合法的方案
        if (is_valid)
        {
            valid_schemes++;
            final_max_id = max_id;
        }
    }

    // 题目要求：有且仅有一种假设能得出合法解，才算输入合法
    if (valid_schemes == 1)
    {
        cout << final_max_id << endl;
    }
    else
    {
        cout << "illegal" << endl;
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    // cin >> tt; // 这题可能是单组测试数据，也可能是多组，视具体要求而定
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}