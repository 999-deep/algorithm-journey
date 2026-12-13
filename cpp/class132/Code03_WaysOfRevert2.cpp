// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code03_WaysOfRevert2
// 题目：还原数组的方法数（优化枚举）
//   长度为 n 的数组（下标从 1 开始，元素都是 <=200 的正整数），满足
//   arr[i] <= max(arr[i-1], arr[i+1])，且 arr[1] <= arr[2]、arr[n] <= arr[n-1]。
//   输入里 0 表示该位置的数字丢失，返回还原成合法数组的方法数，对 998244353 取模。
// 题目链接：https://www.nowcoder.com/practice/49c5284278974cbda474ec13d8bd86a9
// 原文件  ：src/class132/Code03_WaysOfRevert2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_WaysOfRevert2.cpp -o Code03
// 提交牛客时把结构体名改成 Main，可以通过所有测试用例
// 说明：与 Code03_WaysOfRevert1 同一道题，用后缀和 suf0 / 前缀和 pre1 把枚举优化成 O(1)。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_WaysOfRevert2 {

	static const int MOD = 998244353;
	static const int MAXN = 10000;
	static const int MAXV = 200;

	inline static int arr[MAXN + 1];
	inline static int n;
	inline static int m = 200;

	inline static int memo[MAXV + 1][2];
	inline static int dp[MAXV + 1][2];
	inline static int suf0[MAXV + 1];
	inline static int pre1[MAXV + 1];

	// 正式方法
	// 优化枚举 + 空间压缩
	// 时间复杂度O(n * m)，可以通过所有测试用例
	static int compute() {
		for (int v = 0; v <= m; v++) {
			memo[v][0] = 0;
			memo[v][1] = 1;
		}
		for (int i = 1; i <= n; i++) {
			prepare();
			for (int v = 0; v <= m; v++) {
				for (int s = 0; s <= 1; s++) {
					int ans = 0;
					if (arr[i] != 0) {
						if (arr[i] >= v || s == 1) {
							ans = memo[arr[i]][arr[i] > v ? 0 : 1];
						}
					} else {
						// cur > v 的分支：suf0[v+1] 一次性给出
						if (v + 1 <= m) {
							ans = (ans + suf0[v + 1]) % MOD;
						}
						// cur == v 的分支
						if (v != 0) {
							ans = (ans + memo[v][1]) % MOD;
						}
						// cur < v 的分支：只有 s == 1 时才允许，pre1[v-1] 一次性给出
						if (s == 1) {
							if (v - 1 >= 0) {
								ans = (ans + pre1[v - 1]) % MOD;
							}
						}
					}
					dp[v][s] = ans;
				}
			}
			// 原来 Java 是临时变量交换引用，C++ 里直接逐元素交换
			for (int v = 0; v <= m; v++) {
				memo[v][0] = dp[v][0];
				memo[v][1] = dp[v][1];
			}
		}
		return memo[0][1];
	}

	// 预处理结构优化枚举
	static void prepare() {
		// suf0[v] : memo[v...m][0] 的后缀和（模 MOD）
		suf0[m] = memo[m][0];
		for (int v = m - 1; v >= 0; v--) {
			suf0[v] = (suf0[v + 1] + memo[v][0]) % MOD;
		}
		// pre1[v] : memo[1...v][1] 的前缀和（模 MOD）
		pre1[1] = memo[1][1];
		for (int v = 2; v <= m; v++) {
			pre1[v] = (pre1[v - 1] + memo[v][1]) % MOD;
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	while (cin >> Code03_WaysOfRevert2::n) {
		for (int i = 1; i <= Code03_WaysOfRevert2::n; i++) {
			cin >> Code03_WaysOfRevert2::arr[i];
		}
		cout << Code03_WaysOfRevert2::compute() << "\n";
	}
	return 0;
}
#endif