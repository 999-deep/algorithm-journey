// ============================================================
// 第 145 集【扩展】二项式反演的四种形式、证明、相关题目  ·  Code01_Derangement
// 题目：信封问题（错排问题，洛谷 P1595）
//   一共 n 个人，每个人都写了一封信；每个人必须寄出一封信、也必须收到一封信，
//   并且不能自己寄给自己。返回一共有多少种寄信的方法。
//   1 <= n <= 20。
// 题目链接：https://www.luogu.com.cn/problem/P1595
// 原文件  ：src/class145/Code01_Derangement.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Derangement.cpp -o Code01
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Derangement {

	// 普通动态规划的方法
	static long long ways1(int n) {
		vector<long long> dp(n + 1);
		for (int i = 1; i <= n; i++) {
			if (i == 1) {
				dp[i] = 0;
			} else if (i == 2) {
				dp[i] = 1;
			} else {
				dp[i] = (long long) (i - 1) * (dp[i - 1] + dp[i - 2]);
			}
		}
		return dp[n];
	}

	// 二项式反演的方法
	static long long ways2(int n) {
		long long facn = 1; // n!
		for (int i = 1; i <= n; i++) {
			facn *= i;
		}
		long long ans = facn; // i = 0时的项
		long long faci = 1; // i!
		for (int i = 1; i <= n; i++) {
			// i = 1...n
			// (-1)的i次方 * (n! / i!)
			faci = faci * i;
			if ((i & 1) == 0) {
				ans += facn / faci;
			} else {
				ans -= facn / faci;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 java 用 StreamTokenizer 读入，C++ 用 scanf 等价替代
	int n;
	if (scanf("%d", &n) != 1) {
		return 0;
	}
	// out.println(ways1(n));
	printf("%lld\n", Code01_Derangement::ways2(n));
	return 0;
}
#endif