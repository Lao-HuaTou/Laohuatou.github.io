#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
const int mod = 998244353;

int n, m;
int leaf[N];
int p[N];
int head[N];
int to[N << 1], nxt[N << 1];
int cnt = 0;

int ok=1;
void add(int u, int v)
{
    nxt[++cnt] = head[u];
    to[cnt] = v;
    head[u] = cnt;
}
pair<int,int> dfs(int u,int f){
    if(!ok){
        return {0, 0};
    }
    if(leaf[u]){
        for (int i = head[u]; i;i=nxt[i]){
            if(to[i]!=f){
                ok = 0;
                return {0, 0};
            }
        }
        return {leaf[u], leaf[u]};
    }
    vector<pair<int, int>> mat;
    for (int i = head[u]; i;i=nxt[i]){
        int v = to[i];
        if(v!=f){
            mat.push_back(dfs(v, u));
            if (!ok)
                return {0, 0};
        }
    }
    if (mat.empty())
    {
        ok = false;
        return {0, 0};
    }
    vector<pair<int, int>> s_mat=mat;
    sort(s_mat.begin(), s_mat.end());
    for (int i = 0; i < s_mat.size()-1;i++){
        if(s_mat[i].second+1!=s_mat[i+1].first){
            ok = 0;
            return {0, 0};
        }
    }

    int start_pos = -1;
    for (size_t i = 0; i < mat.size(); ++i)
    {
        if (mat[i] == s_mat[0])
        {
            start_pos = i;
            break;
        }
    }

    if (start_pos == -1)
    {
        ok = false;
        return {0, 0};
    }
    // 环形比对检测
    for (size_t i = 0; i < mat.size(); ++i)
    {
        if (mat[(start_pos + i) % mat.size()] != s_mat[i])
        {
            ok = false;
            return {0, 0};
        }
    }
    return {s_mat.front().first, s_mat.back().second};
    
}
void solve()
{
    cin >> n;
    cnt = 0;
    ok = 1;
    for (int i = 1; i <= n; i++)
    {
        head[i] = 0;
    }
    for (int i = 2; i <= n; i++)
    {
        cin >> p[i];
    }
    for (int i = n ; i >= 2;i--){
        add(i, p[i]);
        add(p[i], i);
    }
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> leaf[i];
        if (leaf[i] > k)
            k = leaf[i]; // 顺手找出最大值 k
    }
    pair<int, int> res = dfs(1, 0);
    //cout << ok << " " << res.first << " " << res.second << endl;
    if (ok && res.first == 1 && res.second == k)
    {
        cout << "YES\n";
    }
    else
    {
        cout << "NO\n";
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt = 1;
    cin >> tt;
    for (int i = 1; i <= tt; i++)
    {
        solve();
    }
    return 0;
}
