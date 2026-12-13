// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code05_DiggingBricks1
// 题目：从上到下挖砖块（洛谷 P1437，展示动态规划思路，不优化枚举，不进行空间压缩）
//   倒三角的砖堆共 n 层，第 1 层 n 块、每层递减；第 1 层的砖可以随意挖，
//   想挖 i 层的 j 号砖，需要确保 i-1 层的 j、j+1 块砖已经被挖开。
//   最多挖 m 块砖，返回最大收益。
// 题目链接：https://www.luogu.com.cn/problem/P1437
// 原文件  ：src/class132/Code05_DiggingBricks1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DiggingBricks1.cpp -o Code05
// 提交洛谷时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_DiggingBricks1 {

	static const int MAXN = 51;
	static const int MAXM = 1301;

	inline static int grid[MAXN][MAXN];
	inline static int dp[MAXN][MAXN][MAXM];

	inline static int n, m;

	// 只展示核心思路，不优化枚举，不做空间压缩
	// 时间复杂度O(n^3 * m)
	static int compute() {
		int ans = 0;
		// 注意：这里局部变量名 max 与原 java 一致，调用函数一律写成 std::max
		for (int i = 1, cur, max; i <= n; i++) {
			// cur是当前行的收益
			cur = 0;
			for (int j = 0; j <= i; j++) {
				cur += grid[i][j];
				// 想挖到j号砖，总共挖的数量一定不少于
				// (j + 1) * j / 2，也就是等差数列
				// 如果k小于这个值无意义，认为收益是0
				for (int k = (j + 1) * j / 2; k <= m; k++) {
					max = 0;
					for (int p = std::max(0, j - 1); p <= i - 1; p++) {
						max = std::max(max, dp[i - 1][p][k - j]);
					}
					dp[i][j][k] = max + cur;
					ans = std::max(ans, dp[i][j][k]);
				}
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code05_DiggingBricks1::n >> Code05_DiggingBricks1::m;
	for (int j = 1; j <= Code05_DiggingBricks1::n; j++) {
		for (int i = Code05_DiggingBricks1::n; i >= j; i--) {
			cin >> Code05_DiggingBricks1::grid[i][j];
		}
	}
	cout << Code05_DiggingBricks1::compute() << "\n";
	return 0;
}
#endif