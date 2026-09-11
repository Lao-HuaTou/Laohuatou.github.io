#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string s;
    int dp[35][2]; // i  pre

    int dfs(int i, int p, int limit)
    {
        if (i == s.length())
        {
            return 1;
        }
        if (!limit && dp[i][p] != -1)
        {
            return dp[i][p];
        }
        int res = 0;
        int up = limit ? s[i] - '0' : 1;
        for (int k = 0; k <= up; k++)
        {
            if (k == 1 && p == 1)
                continue;
            res += dfs(i + 1, k, limit && (k == up));
        }
        if (!limit)
        {
            dp[i][p] = res;
        }
        return res;
    }
    int findIntegers(int n)
    {
        if (n == 0)
            return 1;
        s = "";
        int temp = n;
        while (temp)
        {
            s = to_string(temp & 1) + s;
            temp >>= 1;
        }
        memset(dp, -1, sizeof(dp));
        return dfs(0, 0, true);
    }
};