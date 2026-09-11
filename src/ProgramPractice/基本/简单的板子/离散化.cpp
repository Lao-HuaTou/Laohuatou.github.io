#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// 查询函数：找到第一个大于等于 x 的位置，返回离散化后的新下标
// 默认返回 0-indexed (0 ~ m-1)。如果需要 1-indexed，最后加 1 即可
// 复制、排序、去重
int get_id(const vector<int>& alls, int x) {
	return lower_bound(alls.begin(), alls.end(), x) - alls.begin();
}

void solve() {
	int n;
	cin >> n;

	vector<int> a(n);  // 原始数组
	vector<int> alls;  // 离散化辅助 vector

	for (int i = 0; i < n; i++) {
		cin >> a[i];
		alls.push_back(a[i]);  // 把需要离散化的值全丢进去
	}

	// 核心三步走：排序、去重、删除多余空间
	sort(alls.begin(), alls.end());
	alls.erase(unique(alls.begin(), alls.end()), alls.end());

	// 此时 alls.size() 就是去重后独特元素的个数

	// 举例：把原数组 a 全部替换为离散化后的新下标
	for (int i = 0; i < n; i++) {
		a[i] = get_id(alls, a[i]);
	}

	// 输出替换后的结果查看效果
	for (int i = 0; i < n; i++) {
		cout << a[i] << " ";
	}
	cout << "\n";
}
