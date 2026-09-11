#include <bits/stdc++.h>
using namespace std;

// ==========================================
// 1. 后缀数组 (Suffix Array) 与 LCP 模板
// 用于在 O(N log N) 的时间内给所有子串按字典序打上排名
// ==========================================
struct SA
{
    int n;
    // sa[i]: 排名为 i 的后缀的起始位置
    // rk[i]: 起始位置为 i 的后缀的排名
    // ht[i]: 排名为 i 和 i-1 的两个相邻后缀的最长公共前缀 (LCP)
    vector<int> sa, rk, ht;

    SA(const string &s) : n(s.size()), sa(n), rk(n), ht(n)
    {
        // x, y 用于倍增法交替存储排名，c 是基数排序的桶
        vector<int> x(n), y(n), c(max(n, 256) + 1);
        iota(sa.begin(), sa.end(), 0);

        // 初始第一轮：按单个字符的 ASCII 码进行排名
        for (int i = 0; i < n; i++)
            rk[i] = (unsigned char)s[i] + 1;

        // 倍增法求解后缀数组，w 是当前比较的长度 (1, 2, 4, 8...)
        for (int w = 1;; w <<= 1)
        {
            int m = max(n, 256) + 1;

            // 对第二关键字进行基数排序
            fill(c.begin(), c.begin() + m, 0);
            for (int p : sa)
                c[p + w < n ? rk[p + w] : 0]++;
            for (int i = 1; i < m; i++)
                c[i] += c[i - 1];
            for (int i = n - 1; i >= 0; i--)
            {
                int p = sa[i];
                y[--c[p + w < n ? rk[p + w] : 0]] = p;
            }

            // 对第一关键字进行基数排序
            fill(c.begin(), c.begin() + m, 0);
            for (int p : y)
                c[rk[p]]++;
            for (int i = 1; i < m; i++)
                c[i] += c[i - 1];
            for (int i = n - 1; i >= 0; i--)
            {
                int p = y[i];
                sa[--c[rk[p]]] = p;
            }

            // 重新计算排名 (rk)
            int tot = 1;
            x[sa[0]] = tot;
            for (int i = 1; i < n; i++)
            {
                int p = sa[i - 1], q = sa[i];
                // 如果两个后缀的第一关键字和第二关键字都相同，则排名相同，否则排名 +1
                if (rk[p] != rk[q] ||
                    (p + w < n ? rk[p + w] : 0) != (q + w < n ? rk[q + w] : 0))
                    tot++;
                x[q] = tot;
            }
            rk.swap(x); // 更新 rk 数组
            if (tot == n)
                break; // 如果所有后缀排名都不一样了，提前结束
        }

        // 把排名转换为从 0 开始的索引，方便后续作为数组下标
        for (int i = 0; i < n; i++)
            rk[sa[i]] = i;

        // 求解 ht 数组 (Height Array / LCP)
        // 核心性质：ht[rk[i]] >= ht[rk[i-1]] - 1
        for (int i = 0, k = 0; i < n; i++)
        {
            int r = rk[i];
            if (!r)
                continue;      // 排名第一的后缀没有前驱，跳过
            int j = sa[r - 1]; // 找到排名在它前一位的后缀的起始位置 j
            // 暴力往后匹配相同的字符
            while (i + k < n && j + k < n && s[i + k] == s[j + k])
                k++;
            ht[r] = k;
            if (k)
                k--; // 依据性质，计算下一个后缀时，前面匹配好的 k 个字符至少可以保留 k-1 个
        }
    }
};

// ==========================================
// 2. 树状数组 (Binary Indexed Tree / Fenwick Tree)
// 用于在 O(log N) 时间内查询和更新前缀最大值
// ==========================================
struct BIT
{
    int n;
    vector<uint16_t> t; // 极致内存优化：最大序列长度不会超过 450，所以 uint16_t (上限 65535) 足够了

    BIT(int _n) : n(_n), t(_n + 1) {}

    void clear() { fill(t.begin(), t.end(), 0); }

    // 在位置 x 插入一个值 v，更新所有覆盖该位置的区间最大值
    void add(int x, uint16_t v)
    {
        for (; x <= n; x += x & -x)
        {
            if (t[x] >= v)
                break; // 剪枝：如果当前节点记录的最大值已经比 v 大了，不用再往上更新了
            t[x] = v;
        }
    }

    // 查询 [1, x] 区间的历史最大值
    uint16_t ask(int x)
    {
        uint16_t res = 0;
        for (; x; x -= x & -x)
            if (res < t[x])
                res = t[x];
        return res;
    }
};

// ==========================================
// 3. 核心解题逻辑 (逆向 DP)
// ==========================================
int solve(const string &s)
{
    int n = s.size(), lim = 0;
    // 估算单个数字可能达到的最大长度 lim
    // 假设切出的数字长度分别是 1, 2, 3... lim，那么总长度为 lim*(lim+1)/2 <= n
    while (1LL * (lim + 1) * (lim + 2) / 2 <= n)
        lim++;

    SA suf(s);
    BIT bit(n);
    // dp[i]: 以 i 为起始位置，且当前数字长度为 len 时的最大子序列长度
    // nxt[i]: 以 i 为起始位置，且数字长度 > 当前 len 时的最大子序列长度 (跨层转移使用)
    vector<uint16_t> dp(n), nxt(n + 1), cur(n + 1);

    // 核心思维反转：从最长的数字往最短的数字倒推 (Backwards DP)
    for (int len = lim; len; len--)
    {
        bit.clear();

        // r 和 l 用于圈出“值完全一样”的子串区间
        // 遍历后缀数组（按字典序从大到小），这样能保证字典序大的数字先被处理
        for (int r = n - 1; r >= 0;)
        {
            int l = r;
            // 如果相邻排名的后缀，它们的公共前缀长度 >= len，说明它们截取 len 长度后的数字是一模一样的
            while (l && suf.ht[l] >= len)
                l--;

            // 如果这个区间只有一个字符串 (即没有别的字串和它值相等)
            if (l == r)
            {
                int p = suf.sa[l]; // p 是这个数字在原串中的起始位置
                // 确保截出来的数字没有越界，且没有前导零（'0' 不可以作为数字开头，除非它本身就是长度为1的0，但这题为了贪心递增，单独的0也可以直接过滤掉，最后特判即可）
                if (p + len <= n && s[p] != '0')
                {
                    // 状态转移方程的核心：
                    // 1. nxt[p + len]: 下一个数字比我长 (>len)，它放在我后面一定合法，无视字典序
                    // 2. bit.ask(n - p - len): 下一个数字和我一样长 (==len)。
                    //    为什么要用 n - p - len？
                    //    因为我们是按字典序从大到小遍历的。当前处理的数字，去查树状数组里之前插入的（即字典序严格比我大的），
                    //    要求它们的起始位置 pos >= p + len (不重叠)。
                    //    不等式 pos >= p + len 等价于 n - pos <= n - p - len。
                    //    所以用 n - pos 作为下标插入，用 n - p - len 查询前缀最大值，巧妙地把后缀查询变成了前缀查询！
                    uint16_t v = max(nxt[p + len], bit.ask(n - p - len));
                    dp[p] = v + 1;         // 加上当前数字自己 (长度+1)
                    bit.add(n - p, dp[p]); // 算出自己的 dp 值后，扔进树状数组，供后续字典序比我小的数字查询
                }
                r = l - 1;
                continue;
            }

            // 如果区间内有多个值完全相等的字符串 [l, r]
            // 为了防止它们“自己转移给自己”（相等的值不能排成严格递增序列）
            // 必须：先集体查询它们能接上什么数字
            for (int i = l; i <= r; i++)
            {
                int p = suf.sa[i];
                if (p + len <= n && s[p] != '0')
                    dp[p] = max(nxt[p + len], bit.ask(n - p - len)) + 1;
            }
            // 然后：再集体插入树状数组，供后续字典序严格更小的数字查询
            for (int i = l; i <= r; i++)
            {
                int p = suf.sa[i];
                if (p + len <= n && s[p] != '0')
                    bit.add(n - p, dp[p]);
            }
            r = l - 1; // 跳过这整段相同的区间
        }

        // 把这一层 (长度为 len) 算出的 dp 值，合并到 cur 数组里
        // cur[i] 表示从位置 i 开始往后，所有合法情况的最优解
        cur[n] = 0;
        for (int i = n - 1; i >= 0; i--)
            cur[i] = max(cur[i + 1], dp[i]);

        // 滚动数组思想：当前的 cur 变成下一轮 (长度为 len-1) 所需要的 nxt 数组
        nxt.swap(cur);
    }

    // 最终答案：扫一遍所有的起始位置 0
    int ans = nxt[0];

    // 特判：如果字符串里有单字符 '0'，它可以作为序列的第一个数字（因为值最小，且不是前导零的一部分）
    // 所以如果 s[i] == '0'，它可以接上从 i+1 开始的最优解
    for (int i = 0; i < n; i++)
        if (s[i] == '0')
            ans = max(ans, 1 + (int)nxt[i + 1]);

    return ans;
}

int main()
{
    // 提升 IO 速度，对大数据题很关键
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--)
    {
        string s;
        cin >> s;
        cout << solve(s) << '\n';
    }
    return 0;
}