#include <bits/stdc++.h>
using namespace std;

int T;

void solve()
{
    int n, m, k, q;
    cin >> n >> k >> m >> q;

    map<string, int> streak_count, total_count, first_pos;
    map<string, int> in_corpus;
    string prev_word;
    bool has_output = false;

    for (int i = 1; i <= n; i++)
    {
        string s;
        cin >> s;

        // 1. 判断当前句话是否可能由 indigo 说出
        // 条件：总次数没到 q，已经在语料库中，且距离首次说出的人(first_pos[s])之后已经过了 m 句话
        if (total_count[s] < q && in_corpus[s] == 1 && i - first_pos[s] - 1 >= m)
        {
            if (has_output)
                cout << ' ';
            cout << i;
            has_output = true;
        }

        // 2. 记录首次出现的位置
        if (total_count[s] == 0)
        {
            first_pos[s] = i;
        }

        // 3. 更新总出现次数
        total_count[s]++;

        // 4. 更新连续出现的次数
        if (prev_word == s)
        {
            streak_count[s]++;
        }
        else
        {
            streak_count[s] = 1;
        }

        // 5. 检查是否触发进入语料库的条件
        if (streak_count[s] >= k)
        {
            in_corpus[s] = 1;
        }

        // 6. 更新上一句话的内容
        prev_word = s;
    }

    if (!has_output)
        cout << "empty";
    cout << '\n';
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}