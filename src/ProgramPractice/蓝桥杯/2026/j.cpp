#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAX = 300000;
// 仅记录每个数的质因数
vector<int> primes_of[MAX + 1];
// 记录某个质因数的奇数倍中，已经出现过哪些 SG 值
vector<bool> odd_seen[MAX + 1];
// 核心优化：全局维护每个质因数当前最小可用的 SG 值
int mex_val[MAX + 1];
int g[MAX + 1];

void precompute() {
	// 1. 预处理质因数（仅给奇数记录质因数）
	for (int i = 2; i <= MAX; ++i) {
		if (primes_of[i].empty()) {	 // i 是质数
			for (int j = i; j <= MAX; j += i) {
				if (j % 2 != 0) {
					primes_of[j].push_back(i);
				}
			}
		}
	}

	// 2. 极速计算 SG 值
	g[1] = 0;
	for (int x = 2; x <= MAX; ++x) {
		if (x % 2 == 0) {
			// 偶数的 SG 值依然直接套公式
			g[x] = x / 2 - 1;
		} else {
			// 核心优化：对于奇数，不需要从 0 开始暴力找！
			// 直接从它所有质因数的 mex_val 中的最大值开始起步
			int v = 0;
			for (int q : primes_of[x]) {
				v = max(v, mex_val[q]);
			}

			while (true) {
				bool achieved = false;
				for (int q : primes_of[x]) {
					// 条件 A：被该质因数之前的奇数倍占据
					if ((size_t)v < odd_seen[q].size() && odd_seen[q][v]) {
						achieved = true;
						break;
					}
					// 条件 B：被该质因数的偶数倍占据
					if ((v + 1) % q == 0) {
						achieved = true;
						break;
					}
				}
				if (!achieved) break;
				v++;  // 有了优化的起步值，这里最多只会 ++ 几次
			}
			g[x] = v;

			// 记录该奇数 x 占用的 SG 值，并同步推进全局 mex_val
			for (int q : primes_of[x]) {
				if ((size_t)v >= odd_seen[q].size()) {
					odd_seen[q].resize(v + 1, false);
				}
				odd_seen[q][v] = true;

				// 实时维护该质因数的最小可用值
				while (true) {
					if ((mex_val[q] + 1) % q == 0) {
						mex_val[q]++;
						continue;
					}
					if ((size_t)mex_val[q] < odd_seen[q].size() &&
						odd_seen[q][mex_val[q]]) {
						mex_val[q]++;
						continue;
					}
					break;
				}
			}
		}
	}
}

int main() {
	// 解除流同步，拉满输入输出速度
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	precompute();

	int T;
	if (cin >> T) {
		while (T--) {
			int n;
			cin >> n;
			int xor_sum = 0;
			for (int i = 0; i < n; ++i) {
				int a;
				cin >> a;
				xor_sum ^= g[a];
			}
			if (xor_sum > 0)
				cout << "Yes\n";
			else
				cout << "No\n";
		}
	}
	return 0;
}