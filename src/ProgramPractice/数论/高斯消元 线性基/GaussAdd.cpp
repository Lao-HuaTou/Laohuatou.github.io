#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define endl '\n'

struct GaussMat
{
    int n;
    vector<vector<double>> mat;
    const double sml = 1e-7; // 精度容差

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

    // 高斯消元核心逻辑
    void gauss()
    {
        for (int i = 1; i <= n; i++)
        {
            // 1. 寻找当前列绝对值最大的主元
            int max_r = i;
            for (int j = 1; j <= n; j++)
            {
                if (j < i && fabs(mat[j][j]) >= sml)
                {
                    continue;
                }
                if (fabs(mat[j][i]) > fabs(mat[max_r][i]))
                {
                    max_r = j;
                }
            }

            // 2. 将主元所在行交换到当前行
            mswap(i, max_r);

            // 3. 消元操作
            if (fabs(mat[i][i]) >= sml)
            {
                double tmp = mat[i][i];
                // 当前行系数化为 1
                for (int j = i; j <= n + 1; j++)
                {
                    mat[i][j] /= tmp;
                }
                // 用当前行把其他所有行的第 i 列消为 0
                for (int j = 1; j <= n; j++)
                {
                    if (i != j)
                    {
                        double rate = mat[j][i] / mat[i][i]; // 此时 mat[i][i] 已经是 1 了
                        for (int k = i; k <= n + 1; k++)
                        {
                            mat[j][k] -= mat[i][k] * rate;
                        }
                    }
                }
            }
        }
    }

    void print()
    {
        // 控制输出精度，避免出现 -0.00
        cout << fixed << setprecision(2);
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= n + 1; j++)
            {
                cout << mat[i][j] << (j == n + 1 ? "" : " ");
            }
            cout << endl;
        }
    }
};

void solve()
{
    // 这里可以编写具体的题目输入和调用逻辑
    // 例如：
    // int n; cin >> n;
    // GaussMat gm(n);
    // ... 读取矩阵 ...
    // gm.gauss();
    // gm.print();
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    // cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}