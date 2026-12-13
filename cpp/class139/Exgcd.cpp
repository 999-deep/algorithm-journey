// ============================================================
// 第 139 集【扩展】裴蜀定理和扩展欧几里得算法  ·  Exgcd
// 题目：扩展欧几里得算法模版
//   给出 gcd(a,b)=d 以及 ax+by=d 的一组特解 x、y，
//   再用它求逆元，和费马小定理的写法互相验证。
// 题目链接：无（本集模版，main 里是自测）
// 原文件  ：src/class139/Exgcd.java
// 编译    ：g++ -std=c++17 -O2 -Wall Exgcd.cpp -o Exgcd
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Exgcd {

	// 扩展欧几里得算法
	// 对于方程ax + by = gcd(a,b)
	// 当a和b确定，那么gcd(a,b)也确定
	// 扩展欧几里得算法可以给出a和b的最大公约数d、以及其中一个特解x、y
	// 特别注意要保证入参a和b没有负数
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

	// 讲解099，费马小定理计算逆元
	static long long fermat(long long num, long long mod) {
		return power(num, mod - 2, mod);
	}

	static long long power(long long num, long long pow, long long mod) {
		long long ans = 1;
		while (pow > 0) {
			if ((pow & 1) == 1) {
				ans = (ans * num) % mod;
			}
			num = (num * num) % mod;
			pow >>= 1;
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	// 扩展欧几里得算法例子
	int a = 220;
	int b = 170;
	Exgcd::exgcd(a, b);
	cout << "gcd(" << a << ", " << b << ")" << " = " << Exgcd::d << "\n";
	cout << "x = " << Exgcd::x << ", " << " y = " << Exgcd::y << "\n";

	// 扩展欧几里得算法可以去求逆元
	cout << "求逆元测试开始\n";
	long long mod = 1000000007;
	long long test = 10000000;
	for (long long num = 1; num <= test; num++) {
		Exgcd::exgcd(num, mod);
		Exgcd::x = (Exgcd::x % mod + mod) % mod;
		if (Exgcd::x != Exgcd::fermat(num, mod)) {
			cout << "出错了!\n";
		}
	}
	cout << "求逆元测试结束\n";
	return 0;
}
#endif