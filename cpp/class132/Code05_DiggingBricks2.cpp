// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code05_DiggingBricks2
// 题目：从上到下挖砖块（洛谷 P1437，优化枚举 + 空间压缩）
//   倒三角的砖堆共 n 层，第 1 层 n 块、每层递减；第 1 层的砖可以随意挖，
//   想挖 i 层的 j 号砖，需要确保 i-1 层的 j、j+1 块砖已经被挖开。
//   最多挖 m 块砖，返回最大收益。
// 题目链接：https://www.luogu.com.cn/problem/P1437
// 原文件  ：src/class132/Code05_DiggingBricks2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DiggingBricks2.cpp -o Code05
// 提交洛谷时把结构体名改成 Main（原 java 注释也是这么写的）
// 说明：与 Code05_DiggingBricks1 同一道题，max[row][col] 是「后缀最大值表」，
//       把内层对 p 的枚举压成 O(1)。数组名 max 与原 java 一致，
//       因此所有取最大值的函数调用都显式写成 std::max。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_DiggingBricks2 {

	static const int MAXN = 51;
	static const int MAXM = 1301;

	inline static int grid[MAXN][MAXN];
	inline static int dp[MAXN][MAXM];
	inline static int max[MAXN][MAXM];

	inline static int n, m;

	// 优化枚举 + 空间压缩
	// 时间复杂度O(n^2 * m)
	static int compute() {
		int ans = 0;
		for (int i = 1, cur; i <= n; i++) {
			prepare(i - 1);
			cur = 0;
			for (int j = 0; j <= i; j++) {
				cur += grid[i][j];
				for (int k = (j + 1) * j / 2; k <= m; k++) {
					dp[j][k] = max[std::max(0, j - 1)][k - j] + cur;
					ans = std::max(ans, dp[j][k]);
				}
			}
		}
		return ans;
	}

	// 预处理结构优化枚举
	static void prepare(int rowLimit) {
		for (int col = 0; col <= m; col++) {
			for (int row = rowLimit, suf = 0; row >= 0; row--) {
				suf = std::max(suf, dp[row][col]);
				max[row][col] = suf;
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code05_DiggingBricks2::n >> Code05_DiggingBricks2::m;
	for (int j = 1; j <= Code05_DiggingBricks2::n; j++) {
		for (int i = Code05_DiggingBricks2::n; i >= j; i--) {
			cin >> Code05_DiggingBricks2::grid[i][j];
		}
	}
	cout << Code05_DiggingBricks2::compute() << "\n";
	return 0;
}
#endif