// ============================================================
// 第 145 集【扩展】二项式反演的四种形式、证明、相关题目  ·  Code04_NothingFear
// 题目：已经没有什么好害怕的了（洛谷 P4859）
//   给定两个长度为 n 的数组，a[i] 是第 i 个糖果的能量，b[i] 是第 i 个药片的能量，
//   所有能量互不相同。每个糖果配一个药片，糖果能量 > 药片能量叫「糖果大的配对」，
//   反之叫「药片大的配对」。要求糖果大的配对数量 = 药片大的配对数量 + k，
//   返回配对方法数，对 1000000009 取模。1 <= n <= 2000，0 <= k <= n。
//   举例：a = [5,35,15,45]，b = [40,20,10,30]，k = 2，返回 4。
// 题目链接：https://www.luogu.com.cn/problem/P4859
// 原文件  ：src/class145/Code04_NothingFear.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_NothingFear.cpp -o Code04
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_NothingFear {

	static const int MAXN = 2001;

	static const int MOD = 1000000009;

	inline static int n, k;

	inline static int a[MAXN];

	inline static int b[MAXN];

	inline static long long fac[MAXN];

	inline static long long c[MAXN][MAXN];

	inline static long long small[MAXN];

	inline static long long dp[MAXN][MAXN];

	inline static long long g[MAXN];

	static void build() {
		fac[0] = 1;
		for (int i = 1; i <= n; i++) {
			fac[i] = fac[i - 1] * i % MOD;
		}
		for (int i = 0; i <= n; i++) {
			c[i][0] = 1;
			for (int j = 1; j <= i; j++) {
				c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % MOD;
			}
		}
	}

	static long long compute() {
		build();
		// 原 java 是 Arrays.sort(a, 1, n + 1)，只排 [1, n] 这一段
		sort(a + 1, a + n + 1);
		sort(b + 1, b + n + 1);
		for (int i = 1, cnt = 0; i <= n; i++) {
			while (cnt + 1 <= n && b[cnt + 1] < a[i]) {
				cnt++;
			}
			small[i] = cnt;
		}
		dp[0][0] = 1;
		for (int i = 1; i <= n; i++) {
			dp[i][0] = dp[i - 1][0];
			for (int j = 1; j <= i; j++) {
				dp[i][j] = (dp[i - 1][j] + dp[i - 1][j - 1] * (long long) (small[i] - j + 1) % MOD) % MOD;
			}
		}
		for (int i = 0; i <= n; i++) {
			g[i] = fac[n - i] * dp[n][i] % MOD;
		}
		long long ans = 0;
		for (int i = k; i <= n; i++) {
			if (((i - k) & 1) == 0) {
				ans = (ans + c[i][k] * g[i] % MOD) % MOD;
			} else {
				// -1 和 (MOD-1) 同余
				ans = (ans + c[i][k] * g[i] % MOD * (MOD - 1) % MOD) % MOD;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 java 用 StreamTokenizer 读入，C++ 用 scanf 等价替代
	using G = Code04_NothingFear;
	if (scanf("%d%d", &G::n, &G::k) != 2) {
		return 0;
	}
	for (int i = 1; i <= G::n; i++) {
		if (scanf("%d", &G::a[i]) != 1) {
			return 0;
		}
	}
	for (int i = 1; i <= G::n; i++) {
		if (scanf("%d", &G::b[i]) != 1) {
			return 0;
		}
	}
	if (((G::n + G::k) & 1) == 0) {
		G::k = (G::n + G::k) / 2;
		printf("%lld\n", G::compute());
	} else {
		printf("0\n");
	}
	return 0;
}
#endif