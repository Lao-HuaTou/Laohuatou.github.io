#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// class Solution
// {
// public:
//     vector<int> cnt;
//     int countSpecialNumbers(int n)
//     {
//         int len = 1;
//         int offset = 1;
//         int temp = n / 10;
//         while (temp > 0)
//         {
//             len++;
//             offset *= 10;
//             temp /= 10;
//         }
//         cnt.assign(len, 0);
//         cnt[0] = 1;
//         for (int i = 1, k = 10 - len + 1; i < len; i++, k++)
//         {
//             cnt[i] = cnt[i - 1] * k;
//         }

//         int ans = 0;
//         if (len >= 2)
//         {
//             ans = 9;
//             for (int i = 2, a = 9, b = 9; i < len; i++, b--)
//             {
//                 a *= b;
//                 ans += a;
//             }
//         }

//         int first = n / offset;
//         ans += (first - 1) * cnt[len - 1];
//         ans += f(n, len - 1, offset / 10, 1 << first);

//         return ans;
//     }

//     // 递归函数：处理前缀和 num 完全一致的情况
//     // num: 原始的 n
//     // cur_len: 当前还有多少位没有填
//     // offset: 用来提取 num 当前位上的数字
//     // status: 二进制状态压缩，记录 0~9 哪些数字已经被前缀用过了
//     int f(int num, int cur_len, int offset, int status)
//     {
//         if(cur_len==0){
//             return 1;
//         }
//         int ans = 0;
//         int cur = num / offset;
//         cur %= 10;
//         for (int i = 0; i < cur;i++){
//             if(((1<<i)&status)==0){
//                 ans += cnt[cur_len - 1];
//             }
//         }
//         if(((1<<cur)&status)==0){
//             ans += f(num, cur_len - 1, offset / 10, status | (1 << cur));
//         }
//         return ans;
//     }
// };
class Solution
{
public:
    string s;
    int dp[10][1024]; // 记忆化数组：[当前到了第几位][数字使用状态(二进制mask)]

    // i        : 当前填到字符串的第几位
    // mask     : 二进制状态压缩，记录 0~9 哪些数字用过了 (1表示用了，0表示没用)
    // is_limit : 当前位是否受到上限限制（比如 n=234，第一位填2时，第二位最大只能填3）
    // is_num   : 前面是否已经填过数字（用于处理前导零的问题）
    int dfs(int i, int mask, bool is_limit, bool is_num)
    {
        // 如果填到了最后一位的后面，说明找到了一个合法数字（前提是它不是全0的前导零）
        if (i == s.length())
            return is_num ? 1 : 0;

        if (!is_limit && is_num && dp[i][mask] != -1)
        {
            return dp[i][mask];
        }
        int res = 0;

        if (!is_num)
        {
            res += dfs(i + 1, mask, false, false);
        }

        int up = is_limit ? s[i] - '0' : 9; // 受限最大就是 s[i]，不受限最大就是 9
        int start = is_num ? 0 : 1;         // 如果前面全是前导零，当前位不能填 0（必须从 1 填起）

        for (int d = start; d <= up; d++)
        {
            if ((mask & (1 << d)) == 0)
            {
                res += dfs(i + 1, mask | (1 << d), is_limit && (d == up), true);
            }
        }
        dp[i][mask] = res;

        return res;
    }

    int countSpecialNumbers(int n)
    {
        s = to_string(n);
        memset(dp, -1, sizeof(dp));
        return dfs(0, 0, true, false);
    }
};