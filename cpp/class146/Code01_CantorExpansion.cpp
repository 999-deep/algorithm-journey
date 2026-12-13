// ============================================================
// 第 146 集【扩展】康托展开、约瑟夫环、完美洗牌  ·  Code01_CantorExpansion
// 题目：康托展开（洛谷 P5367）
//   1~n 的一个排列，求它在全部 n! 个排列中按字典序排第几名，答案对 998244353 取模。
//   1 <= n <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P5367
// 原文件  ：src/class146/Code01_CantorExpansion.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CantorExpansion.cpp -o Code01
// 提交    ：提交洛谷时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CantorExpansion {

	static const int MAXN = 1000001;

	static const int MOD = 998244353;

	inline static int arr[MAXN];

	// 阶乘余数表
	inline static int fac[MAXN];

	// 树状数组
	inline static int tree[MAXN];

	inline static int n;

	static int lowbit(int i) {
		return i & -i;
	}

	static int sum(int i) {
		int ans = 0;
		while (i > 0) {
			ans = (ans + tree[i]) % MOD;
			i -= lowbit(i);
		}
		return ans;
	}

	static void add(int i, int v) {
		while (i <= n) {
			tree[i] += v;
			i += lowbit(i);
		}
	}

	static long long compute() {
		fac[0] = 1;
		for (int i = 1; i < n; i++) {
			fac[i] = (int) ((long long) fac[i - 1] * i % MOD);
		}
		for (int i = 1; i <= n; i++) {
			add(i, 1);
		}
		long long ans = 0;
		for (int i = 1; i <= n; i++) {
			ans = (ans + (long long) sum(arr[i] - 1) * fac[n - i] % MOD) % MOD;
			add(arr[i], -1);
		}
		// 求的排名从0开始，但是题目要求从1开始，所以最后+1再返回
		ans = (ans + 1) % MOD;
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 Java main 用 StreamTokenizer 读：第一行 n，第二行 n 个数
	// 这里用 scanf 等价读取（n 到 10^6，够快）
	if (scanf("%d", &Code01_CantorExpansion::n) != 1) {
		return 0;
	}
	int n = Code01_CantorExpansion::n;
	for (int i = 1; i <= n; i++) {
		if (scanf("%d", &Code01_CantorExpansion::arr[i]) != 1) {
			return 0;
		}
	}
	printf("%lld\n", Code01_CantorExpansion::compute());
	return 0;
}
#endif