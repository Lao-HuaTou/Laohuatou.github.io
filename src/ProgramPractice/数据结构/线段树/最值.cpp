#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
const int INF = 2e18; // long long 级别的无穷大

struct SegTreeMaxMin
{
	struct Node
	{
		int l, r;
		int mx, mn; // 最大值和最小值
		int ad;		// 加法懒标记
	} tr[N << 2];

	// 向上传递：维护最值
	void up(int u)
	{
		tr[u].mx = max(tr[u << 1].mx, tr[u << 1 | 1].mx);
		tr[u].mn = min(tr[u << 1].mn, tr[u << 1 | 1].mn);
	}

	// 懒标记逻辑：所有元素加 v，最值也加 v
	void lazy(int u, int v)
	{
		tr[u].mx += v;
		tr[u].mn += v;
		tr[u].ad += v;
	}

	void down(int u)
	{
		if (tr[u].ad)
		{
			lazy(u << 1, tr[u].ad);
			lazy(u << 1 | 1, tr[u].ad);
			tr[u].ad = 0;
		}
	}

	void build(int l, int r, int u, int ar[])
	{
		tr[u] = {l, r, -INF, INF, 0};
		if (l == r)
		{
			tr[u].mx = tr[u].mn = ar[l];
			return;
		}
		int mid = (l + r) >> 1;
		build(l, mid, u << 1, ar);
		build(mid + 1, r, u << 1 | 1, ar);
		up(u);
	}

	// 区间加法
	void add(int jl, int jr, int v, int u = 1)
	{
		if (jl <= tr[u].l && tr[u].r <= jr)
		{
			lazy(u, v);
			return;
		}
		down(u);
		int mid = (tr[u].l + tr[u].r) >> 1;
		if (jl <= mid)
			add(jl, jr, v, u << 1);
		if (jr > mid)
			add(jl, jr, v, u << 1 | 1);
		up(u);
	}

	// 查询区间最大值
	int query_max(int jl, int jr, int u = 1)
	{
		if (jl <= tr[u].l && tr[u].r <= jr)
			return tr[u].mx;
		down(u);
		int mid = (tr[u].l + tr[u].r) >> 1;
		int res = -INF;
		if (jl <= mid)
			res = max(res, query_max(jl, jr, u << 1));
		if (jr > mid)
			res = max(res, query_max(jl, jr, u << 1 | 1));
		return res;
	}

	// 查询区间最小值
	int query_min(int jl, int jr, int u = 1)
	{
		if (jl <= tr[u].l && tr[u].r <= jr)
			return tr[u].mn;
		down(u);
		int mid = (tr[u].l + tr[u].r) >> 1;
		int res = INF;
		if (jl <= mid)
			res = min(res, query_min(jl, jr, u << 1));
		if (jr > mid)
			res = min(res, query_min(jl, jr, u << 1 | 1));
		return res;
	}
} seg_maxmin;