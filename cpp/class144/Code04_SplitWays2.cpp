// ============================================================
// 第 144 集【扩展】二项式定理证明和相关题目  ·  Code04_SplitWays2
// 题目：Find the Count of Monotonic Pairs II（分割的方法数 · 测试链接版）
//   有同学找到了测试链接，题意几乎一样，而且数据量小很多。唯一的区别是：
//   课上讲的题意，单独的 3 可以分裂成 (1,2)、(2,1)，一共两种方式；
//   测试链接题意，单独的 3 可以分裂成 (0,3)、(1,2)、(2,1)、(3,0)，一共四种方式。
//   也就是对单独的 v 来说，课上讲的题意分裂方式为 v-1 种，测试链接题意分裂方式为 v+1 种。
//   别的没有任何区别，实现代码中唯一有注释的那行，是仅有的改动。
// 题目链接：https://leetcode.cn/problems/find-the-count-of-monotonic-pairs-ii/
// 原文件  ：src/class144/Code04_SplitWays2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SplitWays2.cpp -o Code04_2
// 提交 LeetCode 时把类名改成 Solution（本题无 main，LeetCode 模式）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（LeetCode 提交时改名 Solution）
struct Code04_SplitWays2 {

	static const int MOD = 1000000007;

	static int countOfPairs(const vector<int>& arr) {
		int n = (int) arr.size();
		// 原始题意，k = arr[0] - 1，这里改成，k = arr[0] + 1
		// 其他代码毫无区别
		int k = arr[0] + 1;
		for (int i = 1; i < n && k > 0; i++) {
			if (arr[i - 1] > arr[i]) {
				k -= arr[i - 1] - arr[i];
			}
		}
		if (k <= 0) {
			return 0;
		}
		return c(k + n - 1, n);
	}

	static int c(int n, int k) {
		long long fac = 1;
		long long inv1 = 1;
		long long inv2 = 1;
		for (int i = 1; i <= n; i++) {
			fac = (fac * i) % MOD;
			if (i == k) {
				inv1 = power(fac, MOD - 2);
			}
			if (i == n - k) {
				inv2 = power(fac, MOD - 2);
			}
		}
		return (int) ((((fac * inv1) % MOD) * inv2) % MOD);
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
};