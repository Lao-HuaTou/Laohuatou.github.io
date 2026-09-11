#include <bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;

const int N = 5e5 + 5;
int a[N];
int n, m;
int get1()
{
    int res = 0;
    int cur = a[1] + m;
    if (a[2] > cur)
    {
        res++;
    }
    for (int i = 3; i <= 2 * n; i += 2)
    {
        int x = a[i];
        int y = a[i + 1];
        if (x > y)
            swap(x, y);

        if (x > cur)
        {
            res += 2;
        }
        else if (y > cur)
        {
            res += 1;
        }
        else
        {
            if (x + y + m > 2 * cur)
            {
                res += 1;
            }
        }
    }
    return res;
}

int get2()
{
    int res = 0;
    int cur = a[1];
    if (a[2] + m > cur)
    {
        res++;
    }
    for (int i = 3; i <= 2 * n; i += 2)
    {
        int x = a[i];
        int y = a[i + 1];
        if (x > y)
            swap(x, y);

        if (x > cur)
        {
            res += 2;
        }
        else if (y > cur)
        {
            if (x + m > cur)
            {
                res += 2;
            }
            else
            {
                res += 1;
            }
        }
        else
        {
            if (x + y + m > 2 * cur)
            {
                res += 2;
            }
            else if (y + m > cur)
            {
                res += 1;
            }
        }
    }
    return res;
}

void solve()
{
    cin >> n >> m;
    for (int i = 1; i <= 2 * n; i++)
    {
        cin >> a[i];
    }
    cout << get1() << " " << get2() << endl;
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int tt = 1;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}