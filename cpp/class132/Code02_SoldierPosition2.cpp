// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code02_SoldierPosition2
// 题目：炮兵阵地（空间压缩优化）
//   n * m 的 01 网格，1 表示可以摆炮兵；炮兵的十字攻击范围是上下左右各 2 格。
//   求最多能摆几个互不攻击的炮兵。
// 题目链接：https://www.luogu.com.cn/problem/P2704
//           http://poj.org/problem?id=1185
// 原文件  ：src/class132/Code02_SoldierPosition2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SoldierPosition2.cpp -o Code02
// 提交洛谷时把结构体名改成 Main（原 java 注释也是这么写的）
// 说明：与 Code02_SoldierPosition1 同一道题，这里只保留两行状态滚动更新。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SoldierPosition2 {

	static const int MAXN = 100;
	static const int MAXM = 10;
	static const int MAXS = 60;

	inline static int grid[MAXN][MAXM];
	inline static int memo[MAXS][MAXS];
	inline static int dp[MAXS][MAXS];
	inline static int sta[MAXS];
	inline static int n, m, k;

	// 递归预处理所有「同一行内合法」的状态
	static void prepare(int j, int s) {
		if (j >= m) {
			sta[k++] = s;
		} else {
			prepare(j + 1, s);
			prepare(j + 3, s | (1 << j));
		}
	}

	static int compute() {
		for (int a = 0, cnt; a < k; a++) {
			cnt = Code02_SoldierPosition2::cnt(0, sta[a]);
			memo[a][0] = cnt;
		}
		for (int i = 1; i < n; i++) {
			for (int a = 0, cnt; a < k; a++) {
				cnt = Code02_SoldierPosition2::cnt(i, sta[a]);
				for (int b = 0; b < k; b++) {
					dp[a][b] = 0;
					if ((sta[a] & sta[b]) == 0) {
						for (int c = 0; c < k; c++) {
							if ((sta[b] & sta[c]) == 0 && (sta[a] & sta[c]) == 0) {
								dp[a][b] = std::max(dp[a][b], memo[b][c] + cnt);
							}
						}
					}
				}
			}
			swap(memo, dp);
		}
		int ans = 0;
		for (int a = 0; a < k; a++) {
			for (int b = 0; b < k; b++) {
				ans = std::max(ans, memo[a][b]);
			}
		}
		return ans;
	}

	static int cnt(int i, int s) {
		int ans = 0;
		for (int j = 0; j < m; j++) {
			if (((s >> j) & 1) == 1 && grid[i][j] == 1) {
				ans++;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string line;
	cin >> Code02_SoldierPosition2::n >> Code02_SoldierPosition2::m;
	Code02_SoldierPosition2::k = 0;
	for (int i = 0; i < Code02_SoldierPosition2::n; i++) {
		cin >> line;
		for (int j = 0; j < Code02_SoldierPosition2::m; j++) {
			Code02_SoldierPosition2::grid[i][j] = line[j] == 'H' ? 0 : 1;
		}
	}
	Code02_SoldierPosition2::prepare(0, 0);
	cout << Code02_SoldierPosition2::compute() << "\n";
	return 0;
}
#endif