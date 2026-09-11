#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

typedef unsigned int uint;

// 计算 Z 数组
vector<int> get_z(const string &s)
{
    int n = s.length();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; ++i)
    {
        if (i <= r)
            z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            ++z[i];
        if (i + z[i] - 1 > r)
        {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    if (!(cin >> s))
        return 0;

    int n = s.length();
    vector<int> z = get_z(s);

    // 1. 离散化字符
    vector<int> char_map(26, -1);
    int c = 0;
    for (char ch : s)
    {
        if (char_map[ch - 'a'] == -1)
        {
            char_map[ch - 'a'] = c++;
        }
    }

    // 2. 建图
    vector<uint> out_mask(c, 0);
    vector<int> in_degree(c, 0);

    for (int i = 1; i < n; ++i)
    {
        int k = z[i];
        if (i + k == n)
        {
            // 后缀是 s 的真前缀，不可能成为 Lyndon 串
            cout << 0 << "\n";
            return 0;
        }
        int u = char_map[s[k] - 'a'];
        int v = char_map[s[k + i] - 'a'];
        if (u != v)
        {
            if (!((out_mask[u] >> v) & 1))
            {
                out_mask[u] |= (1U << v);
                in_degree[v]++;
            }
        }
    }

    // 3. 状压 DP 计算拓扑序数量
    int total_states = 1 << c;
    vector<uint> dp(total_states, 0);
    dp[0] = 1;

    for (int mask = 1; mask < total_states; ++mask)
    {
        uint sum = 0;
        for (int u = 0; u < c; ++u)
        {
            if ((mask >> u) & 1)
            {
                // 判断 u 是否没有连向 mask 内其他节点的边
                if ((out_mask[u] & mask) == 0)
                {
                    sum += dp[mask ^ (1 << u)];
                }
            }
        }
        dp[mask] = sum;
    }

    uint W = dp[total_states - 1];

    // 4. 计算 W * (26! / c!) mod 2^32
    uint factor = 1;
    for (int i = c + 1; i <= 26; ++i)
    {
        factor *= i;
    }

    uint ans = W * factor;
    cout << ans << "\n";

    return 0;
}