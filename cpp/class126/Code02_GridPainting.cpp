// ============================================================
// 第 126 集【扩展】三进制状压dp  ·  Code02_GridPainting
// 题目：用三种不同颜色为网格涂色（Painting a Grid With Three Different Colors，LeetCode 1931）
//   m*n 的网格每个格子涂红/绿/蓝之一，要求四邻颜色都不同，所有格子必须涂。
//   返回涂色方案数对 1000000007 取模。
// 题目链接：https://leetcode.cn/problems/painting-a-grid-with-three-different-colors/
// 原文件  ：src/class126/Code02_GridPainting.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_GridPainting.cpp -o Code02
// 提交 LeetCode 时把结构体名改成 Solution，并删掉下面的 main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_GridPainting {

	static const int MAXN = 1001;
	static const int MAXM = 5;
	// 原版写 (int)Math.pow(3, MAXM)，常量折叠后就是 3^5 = 243
	static const int MAXS = 243;
	static const int MOD = 1000000007;

	inline static int n;
	inline static int m;
	inline static int maxs;

	// dp[i][j][s]：来到格子 (i,j)、轮廓线状态为 s 时，往后涂的方案数
	inline static int dp[MAXN][MAXM][MAXS];

	// 所有第一行的合法状态（相邻不同色）
	inline static int first[MAXS];

	inline static int size;

	static int colorTheGrid(int rows, int cols) {
		build(rows, cols);
		int ans = 0;
		for (int i = 0; i < size; i++) {
			ans = (ans + f(1, 0, first[i], 1)) % MOD;
		}
		return ans;
	}

	static void build(int rows, int cols) {
		n = max(rows, cols);
		m = min(rows, cols);
		maxs = (int) pow(3, m);
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				for (int s = 0; s < maxs; s++) {
					dp[i][j][s] = -1;
				}
			}
		}
		size = 0;
		dfs(0, 0, 1);
	}

	// 取得所有第一行的有效状态
	static void dfs(int j, int s, int bit) {
		if (j == m) {
			first[size++] = s;
		} else {
			int left = j == 0 ? -1 : get(s, bit / 3);
			if (left != 0) {
				dfs(j + 1, set(s, bit, 0), bit * 3);
			}
			if (left != 1) {
				dfs(j + 1, set(s, bit, 1), bit * 3);
			}
			if (left != 2) {
				dfs(j + 1, set(s, bit, 2), bit * 3);
			}
		}
	}

	static int f(int i, int j, int s, int bit) {
		if (i == n) {
			return 1;
		}
		if (j == m) {
			return f(i + 1, 0, s, 1);
		}
		if (dp[i][j][s] != -1) {
			return dp[i][j][s];
		}
		// 上方的颜色
		int up = get(s, bit);
		// 左侧的颜色，-1代表左侧没有格子
		int left = j == 0 ? -1 : get(s, bit / 3);
		int ans = 0;
		if (up != 0 && left != 0) {
			ans = (ans + f(i, j + 1, set(s, bit, 0), bit * 3)) % MOD;
		}
		if (up != 1 && left != 1) {
			ans = (ans + f(i, j + 1, set(s, bit, 1), bit * 3)) % MOD;
		}
		if (up != 2 && left != 2) {
			ans = (ans + f(i, j + 1, set(s, bit, 2), bit * 3)) % MOD;
		}
		dp[i][j][s] = ans;
		return ans;
	}

	static int get(int s, int bit) {
		return s / bit % 3;
	}

	static int set(int s, int bit, int v) {
		return s - get(s, bit) * bit + v * bit;
	}
};

#ifndef NO_MAIN
int main() {
	// 本地测试用：rows cols
	int rows, cols;
	while (cin >> rows >> cols) {
		cout << Code02_GridPainting::colorTheGrid(rows, cols) << "\n";
	}
	return 0;
}
#endif