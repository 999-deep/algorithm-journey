// ============================================================
// 第 144 集【扩展】二项式定理证明和相关题目  ·  Code02_CalculateCoefficients
// 题目：计算系数（洛谷 P1313）
//   多项式为 (ax + by)^k，其中 a、b、k 为常数。计算展开后
//   x 的 n 次方 * y 的 m 次方这一项的系数，对 10007 取模。
//   0 <= k <= 1000，0 <= a、b <= 10^6，n + m == k
// 题目链接：https://www.luogu.com.cn/problem/P1313
// 原文件  ：src/class144/Code02_CalculateCoefficients.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CalculateCoefficients.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_CalculateCoefficients {

	static const int MAXK = 1001;

	static const int MOD = 10007;

	// fac[i]代表 i! 在 %MOD 意义下的余数
	inline static long long fac[MAXK + 1];

	// inv[i]代表 i! 在 %MOD 意义下的逆元
	inline static long long inv[MAXK + 1];

	inline static int a, b, k, n, m;

	// 来自讲解098，乘法快速幂，x的p次方 % MOD
	static long long power(long long x, int p) {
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

	// 来自讲解099，生成阶乘表和逆元表
	static void build() {
		// 原 java 只写了 fac[1] = 1，fac[0] 保持数组默认值 0，
		// 于是 k = 0 时 c(0,0) 算出来是 0，而 (ax+by)^0 = 1 的系数应该是 1。
		// 原版这里有问题，这里补上 fac[0] = 1（0! = 1），原因见 md 的「C++ 移植要点」。
		fac[0] = 1;
		// 阶乘表线性递推
		fac[1] = 1;
		for (int i = 2; i <= MAXK; i++) {
			fac[i] = ((long long) i * fac[i - 1]) % MOD;
		}
		// 逆元表线性递推
		inv[MAXK] = power(fac[MAXK], MOD - 2);
		for (int i = MAXK - 1; i >= 0; i--) {
			inv[i] = ((long long) (i + 1) * inv[i + 1]) % MOD;
		}
	}

	// 组合公式
	static long long c(int n, int k) {
		return (((fac[n] * inv[k]) % MOD) * inv[n - k]) % MOD;
	}

	static long long compute() {
		build();
		return (((power(a, n) * power(b, m)) % MOD) * c(k, k - n)) % MOD;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code02_CalculateCoefficients::a >> Code02_CalculateCoefficients::b
		>> Code02_CalculateCoefficients::k >> Code02_CalculateCoefficients::n
		>> Code02_CalculateCoefficients::m;
	cout << Code02_CalculateCoefficients::compute() << "\n";
	return 0;
}
#endif