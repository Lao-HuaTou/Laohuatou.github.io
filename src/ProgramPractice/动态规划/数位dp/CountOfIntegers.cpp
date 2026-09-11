// 统计整数数目
// 给你两个数字字符串 num1 和 num2 ，以及两个整数max_sum和min_sum
// 如果一个整数 x 满足以下条件，我们称它是一个好整数
// num1 <= x <= num2
// min_sum <= digit_sum(x) <= max_sum
// 请你返回好整数的数目
// 答案可能很大，答案对 1000000007 取模
// 注意，digit_sum(x)表示x各位数字之和
// 测试链接 : https://leetcode.cn/problems/count-of-integers/
#include <string>
#include <cstring>
using namespace std;

class Solution
{
public:
    int Max, Min;
    int len;
    int dp[30][450][2];
    string num;
    int MOD = 1000000007;

    void build()
    {
        memset(dp, -1, sizeof(dp));
    }

    int count(string num1, string num2, int min_sum, int max_sum)
    {
        Max = max_sum;
        Min = min_sum;

        len = num2.length();
        num = num2;
        build();
        long long ans = f(0, 0, 0);

        len = num1.length();
        num = num1;
        build();
        ans -= f(0, 0, 0);

        ans = (ans % MOD + MOD) % MOD;

        if (check())
        {
            ans = (ans + 1) % MOD;
        }
        return ans;
    }
    // 从num的高位出发，当前来到i位上
    // 之前决定的数字累加和是sum
    // 之前的决定已经比num小，后续可以自由选择数字，那么free == 1
    // 之前的决定和num一样，后续不可以自由选择数字，那么free == 0
    // 返回有多少种可能性
    int f(int i, int sum, int free)
    {
        if (sum > Max)
        {
            return 0;
        }
        if (sum + (len - i) * 9 < Min)
        {
            return 0;
        }
        if (i == len)
        {
            return 1;
        }
        if (dp[i][sum][free] != -1)
        {
            return dp[i][sum][free];
        }

        int res = 0;
        int cur = num[i] - '0';
        if (free == 0)
        {
            for (int j = 0; j < cur; j++)
            {
                res = (res + f(i + 1, sum + j, 1)) % MOD;
            }
            res = (res + f(i + 1, sum + cur, 0)) % MOD;
        }
        else
        {
            for (int j = 0; j <= 9; j++)
            {
                res = (res + f(i + 1, sum + j, 1)) % MOD;
            }
        }
        dp[i][sum][free] = res;
        return res;
    }

    bool check()
    {
        int sum = 0;
        for (char cha : num)
        {
            sum += cha - '0';
        }
        return sum >= Min && sum <= Max;
    }
};
