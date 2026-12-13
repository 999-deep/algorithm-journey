// ============================================================
// 第 139 集【扩展】裴蜀定理和扩展欧几里得算法  ·  Code01_BezoutLemma
// 题目：裴蜀定理模版题（洛谷 P4549）
//   给定 n 个整数 a1..an，找一组整数 x1..xn 使 a1*x1+...+an*xn
//   为最小正整数，返回这个最小正整数。
// 题目链接：https://www.luogu.com.cn/problem/P4549
// 原文件  ：src/class139/Code01_BezoutLemma.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BezoutLemma.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_BezoutLemma {

	// 裴蜀定理的推广：a1..an 能凑出的最小正整数正是它们的 gcd，
	// 所以逐个把 gcd 卷起来即可
	static int gcd(int a, int b) {
		return b == 0 ? a : gcd(b, a % b);
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) {
		return 0;
	}
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		int v;
		cin >> v;
		ans = Code01_BezoutLemma::gcd(abs(v), ans);
	}
	cout << ans << "\n";
	return 0;
}
#endif