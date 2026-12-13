// ============================================================
// 第 145 集【扩展】二项式反演的四种形式、证明、相关题目  ·  Code02_SetCounting
// 题目：集合计数（洛谷 P10596）
//   一共有 n 个不同的数，能构成 2^n 个不同集合；在 2^n 个集合中挑出若干个集合（至少挑一个），
//   希望这若干个集合的交集正好有 k 个数。返回挑选集合的方案数，对 1000000007 取模。
//   1 <= n <= 10^6，0 <= k <= n。
// 题目链接：https://www.luogu.com.cn/problem/P10596
// 原文件  ：src/class145/Code02_SetCounting.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SetCounting.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SetCounting {

	static const int MAXN = 1000001;

	static const int MOD = 1000000007;

	inline static long long fac[MAXN];

	inline static long long inv[MAXN];

	inline static long long g[MAXN];

	inline static int n, k;

	static void build() {
		fac[0] = inv[0] = 1;
		fac[1] = 1;
		for (int i = 2; i <= n; i++) {
			fac[i] = ((long long) i * fac[i - 1]) % MOD;
		}
		inv[n] = power(fac[n], MOD - 2);
		for (int i = n - 1; i >= 1; i--) {
			inv[i] = ((long long) (i + 1) * inv[i + 1]) % MOD;
		}
	}

	static long long power(long long x, long long p) {
		long long ans = 1;
		while (p > 0) {
			if ((p & 1) == 1) {
				ans = (ans * x) % MOD;
			}
			x = (x * x) % MOD;
			p >>= 1;
		}
		return ans;
	}

	static long long c(int n, int k) {
		return (((fac[n] * inv[k]) % MOD) * inv[n - k]) % MOD;
	}

	static long long compute() {
		build();
		long long tmp = 2;
		for (int i = n; i >= 0; i--) {
			g[i] = tmp;
			tmp = tmp * tmp % MOD;
		}
		for (int i = 0; i <= n; i++) {
			// -1 和 (MOD-1) 同余
			g[i] = (g[i] + MOD - 1) * c(n, i) % MOD;
		}
		long long ans = 0;
		for (int i = k; i <= n; i++) {
			if (((i - k) & 1) == 0) {
				ans = (ans + c(i, k) * g[i] % MOD) % MOD;
			} else {
				// -1 和 (MOD-1) 同余
				ans = (ans + c(i, k) * g[i] % MOD * (MOD - 1) % MOD) % MOD;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 java 用 StreamTokenizer 读入，C++ 用 scanf 等价替代
	if (scanf("%d%d", &Code02_SetCounting::n, &Code02_SetCounting::k) != 2) {
		return 0;
	}
	printf("%lld\n", Code02_SetCounting::compute());
	return 0;
}
#endif