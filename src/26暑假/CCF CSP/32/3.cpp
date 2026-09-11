#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e3 + 5;
int n, m;
int w[N], p[N], head[N], c;
int in[N][N], s[N];
vector<int> anc_path;
struct edge
{
    int to, nxt;
} e[N << 1];
void add(int u, int v)
{
    e[++c] = {v, head[u]};
    head[u] = c;
}
void dfs(int u, int f)
{
    s[u] = w[u];
    in[u][u] = 1;
    for (int anc : anc_path)
    {
        in[u][anc] = 1;
    }
    anc_path.push_back(u);

    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].to;
        if (v == f)
            continue;
        dfs(v, u);
        s[u] += s[v];
    }
    anc_path.pop_back();
}

void solve()
{
    cin >> n >> m;
    int sum = 0;
    for (int i = 1; i <= n; i++)
    {
        cin >> w[i];
        sum += w[i];
    }
    for (int i = 2; i <= n; i++)
    {
        cin >> p[i];
        add(p[i], i);
    }
    w[0] = s[0] = 0;
    dfs(1, 0);
    for (int i = 1; i <= m; i++)
    {
        int x;
        cin >> x;

        vector<int> valid(n + 1, 1);
        vector<int> cur_s(s, s + n + 1);
        int cur_sum = sum;
        int tem = n;
        while (true)
        {
            int best_id = -1;
            int min_delta = 2e18;
  
            for (int j = 1; j <= n; j++)
            {
                if (!valid[j])
                    continue;
                int delta = abs(cur_sum - 2 * cur_s[j]);
                if (delta < min_delta || (delta == min_delta && j < best_id))
                {
                    min_delta = delta;
                    best_id = j;
                }
            }
            if (tem == 1)
                break;
            cout << best_id << ' ';
   


            if (in[x][best_id])
            {
                cur_sum = cur_s[best_id];
                for (int j = 1; j <= n; j++)
                {
                    if (valid[j] && !in[j][best_id])
                    {
                        valid[j] = 0;
                        tem--;
                    }
                }
            }
            else
            {
                cur_sum -= cur_s[best_id];
                for (int j = 1; j <= n; j++)
                {
                    if (!valid[j])
                        continue;

                    if (in[j][best_id])
                    {
                        valid[j] = 0;
                        tem--;
                    }
                    else if (in[best_id][j])
                    {
                        cur_s[j] -= cur_s[best_id];
                    }
                }
            }
        }
        cout << '\n';
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}