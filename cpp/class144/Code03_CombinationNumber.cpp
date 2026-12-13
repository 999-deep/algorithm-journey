// ============================================================
// 第 144 集【扩展】二项式定理证明和相关题目  ·  Code03_CombinationNumber
// 题目：组合数问题（洛谷 P2822）
//   组合公式 c(i, j) 表示从 i 个物品中选出 j 个物品的方案数。如果该数值是 k
//   的整数倍，那么称 (i, j) 是一个合法对。给定 n、m，当 i 和 j 满足
//   0 <= i <= n，0 <= j <= min(i, m) 时，返回有多少合法对。
//   一共有 t 组测试，所有测试的 k 都为同一个值，每组给定 n 和 m。
//   1 <= t <= 10^4，2 <= k <= 21，0 <= n、m <= 2000
// 题目链接：https://www.luogu.com.cn/problem/P2822
// 原文件  ：src/class144/Code03_CombinationNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CombinationNumber.cpp -o Code03
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_CombinationNumber {

	static const int MAXV = 2000;

	static const int MAXN = 2002;

	// c[i][j] : C(i, j) % k
	inline static int c[MAXN][MAXN];

	// f[i][j] : C(i, j) % k == 0 就是 1，否则 0
	inline static int f[MAXN][MAXN];

	// sum : f 的二维前缀和，sum[i][j] = 前 i 行、前 j 列里合法对的个数
	inline static int sum[MAXN][MAXN];

	inline static int t, k, n, m;

	static void build() {
		for (int i = 0; i <= MAXV; i++) {
			c[i][0] = 1;
			for (int j = 1; j <= i; j++) {
				c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % k;
			}
		}
		for (int i = 1; i <= MAXV; i++) {
			for (int j = 1; j <= i; j++) {
				f[i][j] = c[i][j] % k == 0 ? 1 : 0;
			}
		}
		for (int i = 2; i <= MAXV; i++) {
			for (int j = 1; j <= i; j++) {
				sum[i][j] = sum[i][j - 1] + sum[i - 1][j] - sum[i - 1][j - 1] + f[i][j];
			}
			// 查询里 m 可能大于 n，统一折到 sum[n][n]，这里把多出来的一格拷过去，
			// 下一行做前缀和时 sum[i][j] 用到 sum[i-1][j]（j 可能 = i）才不会错
			sum[i][i + 1] = sum[i][i];
		}
	}

	// 单次查询：m > n 时答案就是 sum[n][n]
	static int query(int n, int m) {
		if (m > n) {
			return sum[n][n];
		} else {
			return sum[n][m];
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code03_CombinationNumber::t >> Code03_CombinationNumber::k;
	Code03_CombinationNumber::build();
	for (int i = 1; i <= Code03_CombinationNumber::t; i++) {
		cin >> Code03_CombinationNumber::n >> Code03_CombinationNumber::m;
		cout << Code03_CombinationNumber::query(Code03_CombinationNumber::n,
				Code03_CombinationNumber::m) << "\n";
	}
	return 0;
}
#endif