#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<char> op(n + 1);
    vector<int> x(n + 1);
    unordered_map<int, int> last_push;
    vector<int> need(n + 1, 0);//至少存活时长
    for (int i = 1; i <= n; ++i)
    {
        cin >> op[i] >> x[i];
        need[i] = i;
        if (op[i] == '+')
        {
            last_push[x[i]] = i;
        }
        else if (op[i] == 'T')
        {
            if (last_push.count(x[i]))
            {
                need[last_push[x[i]]] = i;
            }
        }
    }

    vector<int> st;
    string ans = "";

    for (int i = 1; i <= n; ++i)
    {
        if(op[i]=='+'){
            st.push_back(i);
            ans += "+";
        }
        else {
            ans += "?";
        }
        while(!st.empty()&&need[st.back()]<=i){
            st.pop_back();
            ans += "-";
        }
    }

    cout << ans << "\n";
}

// void solve()
// {
//     int n;
//     cin >> n;
//     vector<char> op(n + 1);
//     vector<int> x(n + 1);
//     unordered_map<int, int> last_push;
//     vector<int> need(n + 1, 0);
//     for (int i = 1; i <= n; ++i)
//     {
//         cin >> op[i] >> x[i];
//         need[i] = i;

//         if (op[i] == '+')
//         {
//             last_push[x[i]] = i;
//         }
//         else if (op[i] == 'T')
//         {
//             if (last_push.count(x[i]))
//             {
//                 need[last_push[x[i]]] = i;
//             }
//         }
//     }

//     vector<int> st;
//     string ans = "";

//     for (int i = 1; i <= n; ++i)
//     {
//         if (op[i] == '+')
//         {
//             ans += "+";
//             st.push_back(i);
//         }
//         else
//         {
//             ans += "?";
//         }
//         while (!st.empty() && need[st.back()] <= i)
//         {
//             ans += "-";
//             st.pop_back();
//         }
//     }

//     cout << ans << "\n";
// }
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;

    while (t--)
    {
        solve();
    }

    return 0;
}