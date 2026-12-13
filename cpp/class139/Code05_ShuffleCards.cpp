// ============================================================
// 第 139 集【扩展】裴蜀定理和扩展欧几里得算法  ·  Code05_ShuffleCards
// 题目：洗牌（洛谷 P2054）
//   n 张牌（n 为偶数）按「右堆第 i 张在前、左堆第 i 张在后」洗牌，
//   问洗 m 次后第 l 个位置上是牌面几。
// 题目链接：https://www.luogu.com.cn/problem/P2054
// 原文件  ：src/class139/Code05_ShuffleCards.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ShuffleCards.cpp -o Code05
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_ShuffleCards {

	// 扩展欧几里得算法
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

	// 原理来自，讲解033，位运算实现乘法
	// a * b的过程自己实现，每一个中间过程都%mod
	// 这么写目的是防止溢出，也叫龟速乘
	static long long multiply(long long a, long long b, long long mod) {
		// 既然是在%mod的意义下，那么a和b可以都转化成非负的
		// 本题不转化无所谓，但是其他题目可能需要转化
		// 尤其是b需要转化，否则while循环会跑不完
		a = (a % mod + mod) % mod;
		b = (b % mod + mod) % mod;
		long long ans = 0;
		while (b != 0) {
			if ((b & 1) != 0) {
				ans = (ans + a) % mod;
			}
			a = (a + a) % mod;
			b >>= 1;
		}
		return ans;
	}

	// 原理来自，讲解098，乘法快速幂
	// 计算a的b次方，最终 % mod 的结果
	static long long power(long long a, long long b, long long mod) {
		long long ans = 1;
		while (b > 0) {
			if ((b & 1) == 1) {
				ans = multiply(ans, a, mod);
			}
			a = multiply(a, a, mod);
			b >>= 1;
		}
		return ans;
	}

	// 洗一次牌，位置 p 上的牌会跑到 2p mod (n+1) 上；
	// 反过来求「洗 m 次后位置 l」，就是 l * (2^m)^(-1) mod (n+1)
	static long long compute(long long n, long long m, long long l) {
		long long mod = n + 1;
		exgcd(power(2, m, mod), mod);
		long long x0 = (x % mod + mod) % mod;
		return multiply(x0, l, mod);
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long n, m, l;
	if (!(cin >> n >> m >> l)) {
		return 0;
	}
	cout << Code05_ShuffleCards::compute(n, m, l) << "\n";
	return 0;
}
#endif