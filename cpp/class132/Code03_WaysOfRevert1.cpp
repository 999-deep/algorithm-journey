// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code03_WaysOfRevert1
// 题目：还原数组的方法数（不优化枚举）
//   长度为 n 的数组（下标从 1 开始，元素都是 <=200 的正整数），满足
//   arr[i] <= max(arr[i-1], arr[i+1])，且 arr[1] <= arr[2]、arr[n] <= arr[n-1]。
//   输入里 0 表示该位置的数字丢失，返回还原成合法数组的方法数，对 998244353 取模。
// 题目链接：https://www.nowcoder.com/practice/49c5284278974cbda474ec13d8bd86a9
// 原文件  ：src/class132/Code03_WaysOfRevert1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_WaysOfRevert1.cpp -o Code03
// 提交牛客时把结构体名改成 Main，但本文件无法通过所有测试用例
// 需要优化枚举才能通过所有测试用例，具体看本节课 Code03_WaysOfRevert2 文件的实现
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_WaysOfRevert1 {

	static const int MOD = 998244353;
	static const int MAXN = 10001;
	static const int MAXV = 200;

	inline static int arr[MAXN];
	inline static int n;
	inline static int m = 200;

	// 记忆化搜索用的表，[位置][i+1位置的值][关系]
	inline static int memo3[MAXN][MAXV + 1][2];
	// 严格位置依赖 / 空间压缩用的表
	inline static int dp3[MAXN][MAXV + 1][2];
	inline static int memo2[MAXV + 1][2];
	inline static int dp2[MAXV + 1][2];

	// 递归 + 记忆化搜索，不优化枚举
	// 时间复杂度O(n * m平方)
	static int compute1() {
		for (int i = 0; i <= n; i++) {
			for (int j = 0; j <= m; j++) {
				memo3[i][j][0] = -1;
				memo3[i][j][1] = -1;
			}
		}
		return f1(n, 0, 1);
	}

	// 1...i范围上去决定数字，i+1位置的数字已经变成了v
	// 如果s == 0, 表示i+1位置变成的数字v > i+2位置变成的数字
	// 如果s == 1, 表示i+1位置变成的数字v <= i+2位置变成的数字
	// 返回还原的方法数
	static int f1(int i, int v, int s) {
		if (i == 0) {
			return s;
		}
		if (memo3[i][v][s] != -1) {
			return memo3[i][v][s];
		}
		int ans = 0;
		if (arr[i] != 0) {
			if (arr[i] >= v || s == 1) {
				ans = f1(i - 1, arr[i], arr[i] > v ? 0 : 1);
			}
		} else {
			for (int cur = v + 1; cur <= m; cur++) {
				ans = (ans + f1(i - 1, cur, 0)) % MOD;
			}
			if (v != 0) {
				ans = (ans + f1(i - 1, v, 1)) % MOD;
			}
			if (s == 1) {
				for (int cur = 1; cur < v; cur++) {
					ans = (ans + f1(i - 1, cur, 1)) % MOD;
				}
			}
		}
		memo3[i][v][s] = ans;
		return ans;
	}

	// 严格位置依赖的动态规划，不优化枚举
	// 时间复杂度O(n * m平方)
	static int compute2() {
		for (int v = 0; v <= m; v++) {
			dp3[0][v][0] = 0;
			dp3[0][v][1] = 1;
		}
		for (int i = 1; i <= n; i++) {
			for (int v = 0; v <= m; v++) {
				for (int s = 0; s <= 1; s++) {
					int ans = 0;
					if (arr[i] != 0) {
						if (arr[i] >= v || s == 1) {
							ans = dp3[i - 1][arr[i]][arr[i] > v ? 0 : 1];
						}
					} else {
						for (int cur = v + 1; cur <= m; cur++) {
							ans = (ans + dp3[i - 1][cur][0]) % MOD;
						}
						if (v != 0) {
							ans = (ans + dp3[i - 1][v][1]) % MOD;
						}
						if (s == 1) {
							for (int cur = 1; cur < v; cur++) {
								ans = (ans + dp3[i - 1][cur][1]) % MOD;
							}
						}
					}
					dp3[i][v][s] = ans;
				}
			}
		}
		return dp3[n][0][1];
	}

	// 空间压缩版本，不优化枚举
	// 时间复杂度O(n * m平方)
	static int compute3() {
		for (int v = 0; v <= m; v++) {
			memo2[v][0] = 0;
			memo2[v][1] = 1;
		}
		for (int i = 1; i <= n; i++) {
			for (int v = 0; v <= m; v++) {
				for (int s = 0; s <= 1; s++) {
					int ans = 0;
					if (arr[i] != 0) {
						if (arr[i] >= v || s == 1) {
							ans = memo2[arr[i]][arr[i] > v ? 0 : 1];
						}
					} else {
						for (int cur = v + 1; cur <= m; cur++) {
							ans = (ans + memo2[cur][0]) % MOD;
						}
						if (v != 0) {
							ans = (ans + memo2[v][1]) % MOD;
						}
						if (s == 1) {
							for (int cur = 1; cur < v; cur++) {
								ans = (ans + memo2[cur][1]) % MOD;
							}
						}
					}
					dp2[v][s] = ans;
				}
			}
			// 原来 Java 是临时变量交换引用，C++ 里直接逐元素交换
			for (int v = 0; v <= m; v++) {
				memo2[v][0] = dp2[v][0];
				memo2[v][1] = dp2[v][1];
			}
		}
		return memo2[0][1];
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	while (cin >> Code03_WaysOfRevert1::n) {
		for (int i = 1; i <= Code03_WaysOfRevert1::n; i++) {
			cin >> Code03_WaysOfRevert1::arr[i];
		}
		cout << Code03_WaysOfRevert1::compute1() << "\n";
	}
	return 0;
}
#endif