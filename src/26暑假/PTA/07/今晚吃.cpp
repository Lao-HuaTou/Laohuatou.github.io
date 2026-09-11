#include<iostream>
#include<vector>
using namespace std;
#define endl '\n'


void solve() {
	string s; cin >> s;
	vector<int> vis(4, 0);
	for (int i = 0; i < s.size() - 1; ++i) {
		if (s[i] == '0') {
			if (s[i + 1] == '0')vis[0]++;
			else vis[1]++;
		}
		else {
			if (s[i + 1] == '0')vis[2]++;
			else vis[3]++;
		}
	}
	int ans = 0;
	for (int i = 0; i < 4; ++i)if (vis[i])ans++;
	if (ans == 1) {
		cout << 2 << endl;
		return;
	}
	if (ans == 2) {
		if (vis[0] && vis[3]) {
			cout << 4 << endl;
			return;
		}
		cout << 3 << endl;
		return;
	}
	if (ans == 3) {
		cout << 4 << endl;
		return;
	}
	else {
		cout << 5 << endl;
		return;
	}
}

int main() {
	ios::sync_with_stdio(0); cin.tie(0);
	int t = 1; cin >> t;
	while (t--)solve();
}