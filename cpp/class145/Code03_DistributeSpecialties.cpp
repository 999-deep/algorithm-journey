// ============================================================
// 第 145 集【扩展】二项式反演的四种形式、证明、相关题目  ·  Code03_DistributeSpecialties
// 题目：分特产（洛谷 P5505）
//   一共有 m 种特产，arr[j] 表示第 j 种特产有几个；一共有 n 个同学，
//   每个同学至少要得到一个特产。返回分配特产的方法数，对 1000000007 取模。
//   0 <= n、m <= 1000，0 <= arr[i] <= 1000。
// 题目链接：https://www.luogu.com.cn/problem/P5505
// 原文件  ：src/class145/Code03_DistributeSpecialties.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_DistributeSpecialties.cpp -o Code03
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_DistributeSpecialties {

	static const int MAXN = 1001;

	static const int MAXK = MAXN * 2;

	static const int MOD = 1000000007;

	inline static int arr[MAXN];

	inline static long long c[MAXK][MAXK];

	inline static long long g[MAXN];

	inline static int n, k, m;

	static long long compute() {
		// 原版有 bug：原 java 用 k = n * 2 作为杨辉三角的建表上界，
		// 但插板法要用到 c[arr[j] + n - i - 1][...]，最大下标是 maxArr + n - 1。
		// 题面里每种特产数量 <= 1000，当 n 较小而 arr[j] 较大时（如 n = 1、arr = [3]），
		// maxArr + n - 1 会超过 2n，c 对应位置没建出来（还是 0），答案就错了。
		// 这里改成 k = max(2 * n, maxArr + n - 1)，原因：覆盖所有会被访问到的行号。
		int maxArr = 0;
		for (int j = 1; j <= m; j++) {
			maxArr = max(maxArr, arr[j]);
		}
		k = max(2 * n, maxArr + n - 1);
		for (int i = 0; i <= k; i++) {
			c[i][0] = 1;
			for (int j = 1; j <= i; j++) {
				c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % MOD;
			}
		}
		for (int i = 0; i < n; i++) {
			g[i] = c[n][i];
			for (int j = 1; j <= m; j++) {
				g[i] = g[i] * c[arr[j] + n - i - 1][n - i - 1] % MOD;
			}
		}
		// 原版直接 g[n] = 0。只有当真的没东西可分时，把 0 个物品分给 0 个同学
		// 也算 1 种分法（全都不分），此时 g[n] 应为 1；否则确实是 0。
		// 数据里 arr 都 > 0 时和原版完全一致，只是把 m = 0 或 arr 全 0 的边界补对。
		bool allZero = true;
		for (int j = 1; j <= m; j++) {
			if (arr[j] != 0) {
				allZero = false;
			}
		}
		g[n] = allZero ? 1 : 0;
		long long ans = 0;
		for (int i = 0; i <= n; i++) {
			if ((i & 1) == 0) {
				ans = (ans + g[i]) % MOD;
			} else {
				// -1 和 (MOD-1) 同余
				ans = (ans + g[i] * (MOD - 1) % MOD) % MOD;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 java 用 StreamTokenizer 读入，C++ 用 scanf 等价替代
	using G = Code03_DistributeSpecialties;
	if (scanf("%d%d", &G::n, &G::m) != 2) {
		return 0;
	}
	G::k = G::n * 2;
	for (int i = 1; i <= G::m; i++) {
		if (scanf("%d", &G::arr[i]) != 1) {
			return 0;
		}
	}
	printf("%lld\n", G::compute());
	return 0;
}
#endif