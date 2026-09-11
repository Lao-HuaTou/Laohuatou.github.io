#include <bits/stdc++.h>
using namespace std;
#define int long long

bool isPrime(int n)
{
    if (n < 2)
        return 0;
    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

signed main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int n, k, ans = 1;
        cin >> n >> k;
        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
            {
                int cnt = 0;
                while (n % i == 0)
                {
                    n /= i;
                    cnt++;
                }
                if (cnt >= k)
                    ans *= pow(i, cnt);
            }
        }
        if (n > 1)
        {
            if (1 >= k)
                ans *= n;
        }
        cout << ans << endl;
    }
    return 0;
}
