#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, n) for (int i = 0; i < ll(n); i++)
const int N = 2e5 + 5;
const int mod = 998244353;
using namespace std;

int n, q;
const int MAXN = 1e5 + 5;
const int BIT = 60;

struct LinearBasis
{
    int n;
    int arr[MAXN];

    // 普通消元变量
    int basis1[BIT + 1];
    bool zero1;

    // 高斯消元变量
    int basis2[MAXN];
    int len = 0;
    bool zero2;

    void clean()
    {
        zero1 = false;
        zero2 = false;
        len = 0;

        for (int i = 0; i <= BIT; i++)
        {
            basis1[i] = 0;
        }
        for (int i = 0; i <= n; i++)
        {
            arr[i] = 0;
            basis2[i] = 0;
        }
    }
    // 插入num 成功返回true else false
    bool insert(int x)
    {
        for (int i = BIT; i >= 0; i--)
        {
            if (x >> i & 1)
            {
                if (!basis1[i])
                {
                    basis1[i] = x;
                    return true;
                }
                x ^= basis1[i];
            }
        }
        return false;
    }

    // 普通消元计算
    void compute1()
    {
        zero1 = 0;
        for (int i = 1; i <= n; i++)
        {
            if (!insert(arr[i]))
                zero1 = 1; // 原数组可以得到0
        }
    }

    // 高斯消元
    // 因为不需要维护主元和自由元的依赖关系
    // 所以高斯消元的写法可以得到简化
    void compute2()
    {
        zero2 = 0;
        for (int i = 1; i <= n; i++)
        {
            basis2[i] = arr[i];
        }

        len = 1;
        for (int i = BIT; i >= 0; i--)
        {
            for (int j = len; j <= n; j++)
            {
                if ((basis2[j] & (1ll << i)) != 0)
                {
                    swap(basis2[j], basis2[len]);
                    break;
                }
            }
            if ((basis2[len] & (1ll << i)) != 0)
            {
                for (int j = 1; j <= n; j++)
                {
                    if (j != len && (basis2[j] & (1ll << i)) != 0)
                    {
                        basis2[j] ^= basis2[len];
                    }
                }
                len++;
            }
        }
        len--;
        zero2 = (len != n);
    }
    int query_max()
    {
        int res = 0;
        for (int i = BIT; i >= 0; i--)
        {
            if ((res ^ basis1[i]) > res)
            {
                res ^= basis1[i];
            }
        }
        return res;
    }
};
LinearBasis ls;
void solve()
{
    cin >> n;
    ls.n = n;
    for (int i = 1; i <= n; i++)
    {
        cin >> ls.arr[i];
    }
    ls.compute2();
    vector<int> p;

    // ls.len 是基底的个数，且 compute2 后 basis2[1...len] 是从大到小排列的
    for (int i = ls.len; i >= 1; i--)
    {
        p.push_back(ls.basis2[i]);
    }
    int m = 0;
    cin >> m;

    while (m--)
    {
        int k;
        cin >> k;
        if (ls.zero2)
        {
            k--;
        }
        if (k == 0)
        {
            cout << 0 << endl;
            continue;
        }
        if (k >= (1ULL << p.size()))
        {
            cout << -1 << endl;
            continue;
        }
        int ans = 0;
        for (int i = 0; i < p.size(); i++)
        {
            if (k & (1ll << i))
            {
                ans ^= p[i];
            }
        }
        cout << ans << endl;
    }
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