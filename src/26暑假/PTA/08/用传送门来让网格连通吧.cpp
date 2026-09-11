#include <iostream>
#include <vector>
#include <bitset>
#include <queue>
using namespace std;
// #define int long long
#define endl '\n'

const int maxn = 50000 + 5;
int n, m, k, q;
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

void solve()
{
    cin >> n >> m >> k >> q;
    vector<string> mp(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> mp[i];
        mp[i] = " " + mp[i];
    }
    auto id = [&](int x, int y)
    { return x * m + y; };
    // bfs找连通块
    vector<int> scc((n + 1) * (m + 1), -1);
    int block_cnt = 0;
    queue<pair<int, int>> qu;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (mp[i][j] == '.' && scc[id(i, j)] == -1)
            {
                scc[id(i, j)] = block_cnt;
                qu.push({i, j});
                while (!qu.empty())
                {
                    auto [x, y] = qu.front();
                    qu.pop();
                    for (int d = 0; d < 4; ++d)
                    {
                        int nx = x + dx[d], ny = y + dy[d];
                        if (nx < 1 || nx > n || ny < 1 || ny > m)
                            continue;
                        if (mp[nx][ny] == '#' || scc[id(nx, ny)] != -1)
                            continue;
                        scc[id(nx, ny)] = block_cnt;
                        qu.push({nx, ny});
                    }
                }
                block_cnt++;
            }
        }
    }

    vector<pair<int, int>> good;
    vector<bool> is(block_cnt, 0);
    for (int i = 0; i < k; ++i)
    {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        int u = scc[id(x1, y1)];
        int v = scc[id(x2, y2)];
        good.push_back({u, v});
        is[u] = is[v] = 1;
    }

    vector<int> Id(block_cnt, -1);
    int V = 0;
    for (int b = 0; b < block_cnt; ++b)
        if (is[b])
            Id[b] = V++;

    vector<vector<int>> edge(V);
    for (auto [u, v] : good)
    {
        if (u == v)
            continue; // 自环
        edge[Id[u]].push_back(Id[v]);
    }

    const int MAXV = 205;
    vector<bitset<MAXV>> reach(V);
    for (int i = 0; i < V; ++i)
        reach[i].set(i);
    for (int u = 0; u < V; ++u)
        for (int v : edge[u])
            reach[u].set(v);
    // Floyd,压一下
    for (int mid = 0; mid < V; ++mid)
        for (int i = 0; i < V; ++i)
            if (reach[i][mid])
                reach[i] |= reach[mid];

    for (int i = 0; i < q; ++i)
    {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        int u = scc[id(x1, y1)];
        int v = scc[id(x2, y2)];
        if (u == v)
        {
            cout << 1 << endl;
        }
        else if (!is[u] || !is[v])
        {
            cout << 0 << endl;
        }
        else
        {
            cout << (reach[Id[u]][Id[v]] ? 1 : 0) << endl;
        }
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}