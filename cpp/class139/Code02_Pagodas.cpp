// ============================================================
// 第 139 集【扩展】裴蜀定理和扩展欧几里得算法  ·  Code02_Pagodas
// 题目：修理宝塔（HDU 5512 Pagodas）
//   1~n 号塔，a、b 号已修好。两人轮流修塔，每步可选 j+k 或 j-k
//   （j、k 是已修好的塔），谁修完所有塔谁赢，Yuwgna 先手。
//   输出先手赢 "Yuwgna" 否则 "Iaka"。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=5512
// 题目链接：https://vjudge.net/problem/HDU-5512
// 原文件  ：src/class139/Code02_Pagodas.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Pagodas.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_Pagodas {

	// 能修出来的塔恰好是 gcd(a,b) 的所有倍数：
	// 总数 = n / gcd(a,b)，减去已修好的 2 座，剩下的步数是固定的，
	// 所以只由奇偶决定胜负
	static int gcd(int a, int b) {
		return b == 0 ? a : gcd(b, a % b);
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int cases;
	if (!(cin >> cases)) {
		return 0;
	}
	for (int t = 1, n, a, b; t <= cases; t++) {
		cin >> n >> a >> b;
		cout << "Case #" << t << ": ";
		if (((n / Code02_Pagodas::gcd(a, b)) & 1) == 1) {
			cout << "Yuwgna\n";
		} else {
			cout << "Iaka\n";
		}
	}
	return 0;
}
#endif