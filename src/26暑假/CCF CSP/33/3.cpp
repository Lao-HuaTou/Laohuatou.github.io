#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define endl '\n'
#define rep(i, a, b) for (int i = (a); i < ll(b); i++)
const int N = 100;
const int mod = 998244353;
const double eps = 1e-8;
using namespace std;
using mat = double[N][N];
using vect = array<double, N>;


int row[N], var[N];

int mm;

int f(mat A, vect &ans, int n, int m)
{
    memset(row, -1, sizeof(row));
    int r = 0;
    for (int c = 0; c < m && r < n; c++)
    {
        int x = r;
        for (int i = x + 1; i < n; i++)
        {
            if (fabs(A[i][c]) > fabs(A[x][c]))
            {
                x = i;
            }
        }
        if (x != r)
        {
            for (int j = 0; j <= m; j++)
            {
                swap(A[x][j], A[r][j]);
            }
        }
        if (fabs(A[r][c]) < eps)
        {
            continue;
        }
        for (int k = r + 1; k < n; k++)
        {
            for (int j = m; j >= c; j--)
            {
                A[k][j] -= A[k][c] / A[r][c] * A[r][j];
            }
        }
        row[c] = r++;
    }
    for (int i = r; i < n; i++)
        if (fabs(A[i][m]) > eps)
            return -1;
    for (int c = m - 1; c >= 0; c--)
    {
        int x = row[c];
        if (x < 0)
        {
            ans[c] = 0;
        }
        else
        {
            for (int i = x - 1; i >= 0; --i)
            {
                A[i][m] -= A[i][c] / A[x][c] * A[x][m];
            }
            ans[c] = A[x][m] / A[x][c];
        }
    }
    return r ;
}
mat A;
string s[N];
char tem[10];
string el[N];
int cel = 0;
void d(string &t, int lie)
{
    int i = 0;
    int len = 0;
    int n = t.length();
    while (i < n)
    {
        len = 0;
        while (i < n && islower(t[i]))
        {
            tem[len++] = t[i++];
        }
        tem[len] = 0;
        int pos = -1;
        string e(tem);
        for (int i = 0; i < cel; i++)
        {
            if (el[i] == e)
            {
                pos = i;
                break;
            }
        }
        if (pos == -1)
        {
            pos = cel;
            el[cel++] = e;
        }
        int num = 0;
        while (i < n && isdigit(t[i]))
        {
            num = num * 10 + t[i++] - '0';
        }
        A[lie][pos] = num;
    }
}
void solve()
{
    memset(A, 0, sizeof(A));
    cin >> mm;
    cel = 0;
    for (int i = 0; i < mm; i++)
    {
        cin >> s[i];
        d(s[i], i);
    }
    vect ans;
    int anss = f(A, ans, mm, cel);
    if (anss<mm)
        cout << "Y\n";
    else
        cout << "N\n";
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