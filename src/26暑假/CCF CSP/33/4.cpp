#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int mod = 998244353;
using namespace std;

struct Drop
{
    long long x; // 真实坐标
    int w;       // 水滴数

    bool operator<(const Drop &other) const
    {
        return x < other.x;
    }
};

const int MAXM = 300005;
int w[MAXM];     // 记录每个离散化后格子的水滴数
int L[MAXM];     // 双向链表：左指针
int R[MAXM];     // 双向链表：右指针
bool in_q[MAXM]; // 防止同一个格子在爆开前被多次加入队列
priority_queue<int, vector<int>, greater<int>> q;
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long c;
    int m, n;
    if (!(cin >> c >> m >> n))
        return 0;
    vector<Drop> drops(m);
    for (int i = 0; i < m; ++i)
    {
        cin >> drops[i].x >> drops[i].w;
    }

    sort(drops.begin(), drops.end());
    for (int i = 1; i <= m; i++)
    {
        w[i] = drops[i - 1].w;
        L[i] = i - 1;
        R[i] = i + 1;
    }
    int p;
    int ans = m;
    for (int i = 0; i < n; i++)
    {
        cin >> p;
        Drop d;
        d.x = p;
        // int pos = lower_bound(drops.begin(), drops.end(), p)-drops.begin();
        auto pos = lower_bound(drops.begin(), drops.end(), d);
        int idx = distance(drops.begin(), pos) + 1;
        w[idx]++;
        if (w[idx] >= 5)
        {
            q.push(idx);
            in_q[idx] = 1;
        }
        while (!q.empty())
        {
            int cur = q.top();
            q.pop();
            in_q[cur] = 0;
            ans--;
            int ln = L[cur];
            int rn = R[cur];
            L[rn] = ln;
            R[ln] = rn;
            if (ln >= 1)
            {
                w[ln]++;
                if (w[ln] >= 5 && !in_q[ln])
                {
                    q.push(ln);
                    in_q[ln] = 1;
                }
            }
            if (rn <= m)
            {
                w[rn]++;
                if (w[rn] >= 5 && !in_q[rn])
                {
                    q.push(rn);
                    in_q[rn] = 1;
                }
            }
        }
        cout << ans << endl;
    }

    return 0;
}