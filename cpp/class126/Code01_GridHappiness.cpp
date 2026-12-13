// ============================================================
// 第 126 集【扩展】三进制状压dp  ·  Code01_GridHappiness
// 题目：最大化网格幸福感（Maximize Grid Happiness，LeetCode 1655）
//   m*n 的网格里最多安置 in 个内向的人、ex 个外向的人（可以空着不安排）。
//   内向的人初始 120 幸福感，每有一个已安置的四邻邻居就 -30；
//   外向的人初始 40 幸福感，每有一个已安置的四邻邻居就 +20。
//   求所有人幸福感之和的最大值。
// 题目链接：https://leetcode.cn/problems/maximize-grid-happiness/
// 原文件  ：src/class126/Code01_GridHappiness.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_GridHappiness.cpp -o Code01
// 提交 LeetCode 时把结构体名改成 Solution，并删掉下面的 main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_GridHappiness {

	static const int MAXN = 5;
	static const int MAXM = 5;
	static const int MAXP = 7;
	// 原版写 (int)Math.pow(3, MAXM)，常量折叠后就是 3^5 = 243
	static const int MAXS = 243;

	inline static int n;
	inline static int m;
	inline static int maxs;

	// dp[i][j][s][a][b]：来到格子 (i,j)、轮廓线状态为 s、
	// 还剩 a 个内向的人、b 个外向的人时，往后填能得到的最大幸福感
	inline static int dp[MAXN][MAXM][MAXS][MAXP][MAXP];

	static int getMaxGridHappiness(int rows, int cols, int in, int ex) {
		n = max(rows, cols);
		m = min(rows, cols);
		maxs = (int) pow(3, m);
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				for (int s = 0; s < maxs; s++) {
					for (int a = 0; a <= in; a++) {
						for (int b = 0; b <= ex; b++) {
							dp[i][j][s][a][b] = -1;
						}
					}
				}
			}
		}
		return f(0, 0, 0, in, ex, 1);
	}

	// 当前来到i行j列的格子
	// s表示轮廓线的状态，可以得到左侧格子放了什么人，上侧格子放了什么人
	// 内向的人还有a个，外向的人还有b个
	// 返回最大的幸福感
	// 注意 : bit等于3的j次方，bit不是关键可变参数，因为bit的值被j的值决定
	static int f(int i, int j, int s, int a, int b, int bit) {
		if (i == n) {
			return 0;
		}
		if (j == m) {
			return f(i + 1, 0, s, a, b, 1);
		}
		if (dp[i][j][s][a][b] != -1) {
			return dp[i][j][s][a][b];
		}
		// 当前格子不安置人
		int ans = f(i, j + 1, set(s, bit, 0), a, b, bit * 3);
		// 上方邻居的状态
		int up = get(s, bit);
		// 左方邻居的状态
		int left = j == 0 ? 0 : get(s, bit / 3);
		// 邻居人数
		int neighbor = 0;
		// 如果放置人，之前得到的幸福感要如何变化
		int pre = 0;
		if (up != 0) {
			neighbor++;
			// 上邻居是内向的人，幸福感要减30；是外向的人，幸福感要加20
			pre += up == 1 ? -30 : 20;
		}
		if (left != 0) {
			neighbor++;
			// 左邻居是内向的人，幸福感要减30；是外向的人，幸福感要加20
			pre += left == 1 ? -30 : 20;
		}
		if (a > 0) {
			// 当前格子决定放内向的人
			ans = max(ans, pre + 120 - neighbor * 30 + f(i, j + 1, set(s, bit, 1), a - 1, b, bit * 3));
		}
		if (b > 0) {
			// 当前格子决定放外向的人
			ans = max(ans, pre + 40 + neighbor * 20 + f(i, j + 1, set(s, bit, 2), a, b - 1, bit * 3));
		}
		dp[i][j][s][a][b] = ans;
		return ans;
	}

	// s表示当前状态，按照3进制来理解
	// 当前来到第j号格，3的j次方是bit
	// 返回s第j号格的值
	static int get(int s, int bit) {
		return s / bit % 3;
	}

	// s表示当前状态，按照3进制来理解
	// 当前来到第j号格，3的j次方是bit
	// 把s第j号格的值设置成v，返回新状态
	static int set(int s, int bit, int v) {
		return s - get(s, bit) * bit + v * bit;
	}
};

#ifndef NO_MAIN
int main() {
	// 本地测试用：rows cols in ex
	int rows, cols, in, ex;
	while (cin >> rows >> cols >> in >> ex) {
		cout << Code01_GridHappiness::getMaxGridHappiness(rows, cols, in, ex) << "\n";
	}
	return 0;
}
#endif