// ============================================================
// 第 139 集【扩展】裴蜀定理和扩展欧几里得算法  ·  Code04_CongruenceEquation
// 题目：同余方程（洛谷 P1082）
//   求 ax ≡ 1 (mod b) 的最小正整数解 x，保证 a、b 互质。
// 题目链接：https://www.luogu.com.cn/problem/P1082
// 原文件  ：src/class139/Code04_CongruenceEquation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_CongruenceEquation.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_CongruenceEquation {

	// 扩展欧几里得算法
	// ax ≡ 1 (mod b) 等价于 ax + by = 1，exgcd 求出的 x 就是逆元，
	// 再把它调进 [0, b-1] 区间
	inline static long long d = 0, x = 0, y = 0, px = 0, py = 0;

	static void exgcd(long long a, long long b) {
		if (b == 0) {
			d = a;
			x = 1;
			y = 0;
		} else {
			exgcd(b, a % b);
			px = x;
			py = y;
			x = py;
			y = px - py * (a / b);
		}
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long a, b;
	if (!(cin >> a >> b)) {
		return 0;
	}
	Code04_CongruenceEquation::exgcd(a, b);
	cout << (Code04_CongruenceEquation::x % b + b) % b << "\n";
	return 0;
}
#endif