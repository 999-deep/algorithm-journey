// ============================================================
// 第 041 集【必备】最大公约数、同余原理  ·  Code03_SameMod
// 题目：加法、减法、乘法的同余原理（对数器：精确大整数 vs 边算边取模）
//   比较 f1（BigInteger 精确算完再取模）和 f2（每一步都取模）；
//   不包括除法，因为除法必须求逆元，后续课讲述。
// 题目链接：无（PPT 基础课示例，原 java 无测试链接）
// 原文件  ：src/class041/Code03_SameMod.java
// 编译    ：g++ -std=c++17 -O2 -Wall -o Code03 Code03_SameMod.cpp
// 说明    ：原 java 里的 long 是 64 位，Windows 上 long 只有 32 位（LLP64），
//           所以这里所有 Java long 的位置一律写 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_SameMod {

	// ------------------------------------------------------------
	// 极简有符号大整数，只为本文件的 f1 服务（对应原 java 里的 BigInteger）。
	// 原 java 用 BigInteger 把 ((a+b)*(c-d) + (a*c - b*d)) 精确算出来再 mod，
	// 那个中间值最大能到 2^127 量级，long long / __int128 都装不下，
	// 所以这里补一个最小可用的大整数：符号 + 32 位一肢的绝对值，
	// 只实现加、减、乘、对 int 取模四件事。
	// ------------------------------------------------------------
	struct BigInt {
		bool neg;              // 是否为负
		vector<uint32_t> d;    // 绝对值，低位在前，每肢 32 位，无前导 0

		// 由 long long 构造绝对值：走 unsigned 取负，LLONG_MIN 也不会溢出
		static BigInt fromLong(long long v) {
			BigInt r;
			r.neg = v < 0;
			unsigned long long u = r.neg ? (0ULL - (unsigned long long) v) : (unsigned long long) v;
			while (u != 0) {
				r.d.push_back((uint32_t) (u & 0xFFFFFFFFULL));
				u >>= 32;
			}
			r.normalize();
			return r;
		}

		// 去掉高位 0；0 一律不带符号
		void normalize() {
			while (!d.empty() && d.back() == 0) {
				d.pop_back();
			}
			if (d.empty()) {
				neg = false;
			}
		}

		// 比较绝对值：x < y 返回 -1，相等 0，x > y 返回 1
		static int cmpMag(const BigInt &x, const BigInt &y) {
			if (x.d.size() != y.d.size()) {
				return x.d.size() < y.d.size() ? -1 : 1;
			}
			for (size_t i = x.d.size(); i-- > 0;) {
				if (x.d[i] != y.d[i]) {
					return x.d[i] < y.d[i] ? -1 : 1;
				}
			}
			return 0;
		}

		// 绝对值相加
		static BigInt addMag(const BigInt &x, const BigInt &y) {
			BigInt r;
			size_t n = max(x.d.size(), y.d.size());
			unsigned long long carry = 0;
			for (size_t i = 0; i < n; i++) {
				unsigned long long s = carry;
				if (i < x.d.size()) {
					s += x.d[i];
				}
				if (i < y.d.size()) {
					s += y.d[i];
				}
				r.d.push_back((uint32_t) (s & 0xFFFFFFFFULL));
				carry = s >> 32;
			}
			if (carry != 0) {
				r.d.push_back((uint32_t) carry);
			}
			return r;
		}

		// 绝对值相减，要求 |x| >= |y|
		static BigInt subMag(const BigInt &x, const BigInt &y) {
			BigInt r;
			long long borrow = 0;
			for (size_t i = 0; i < x.d.size(); i++) {
				long long s = (long long) x.d[i] - borrow - (i < y.d.size() ? (long long) y.d[i] : 0);
				if (s < 0) {
					s += (long long) 1 << 32;
					borrow = 1;
				} else {
					borrow = 0;
				}
				r.d.push_back((uint32_t) s);
			}
			r.neg = false;
			r.normalize();
			return r;
		}

		static BigInt add(const BigInt &x, const BigInt &y) {
			if (x.neg == y.neg) {
				BigInt r = addMag(x, y);
				r.neg = x.neg;
				r.normalize();
				return r;
			}
			int c = cmpMag(x, y);
			if (c == 0) {
				return BigInt{false, {}};
			}
			BigInt r = c > 0 ? subMag(x, y) : subMag(y, x);
			r.neg = c > 0 ? x.neg : y.neg;
			r.normalize();
			return r;
		}

		static BigInt sub(const BigInt &x, const BigInt &y) {
			BigInt ny = y;
			ny.neg = !ny.neg;
			ny.normalize();
			return add(x, ny);
		}

		static BigInt mul(const BigInt &x, const BigInt &y) {
			BigInt r;
			if (x.d.empty() || y.d.empty()) {
				return r;
			}
			r.d.assign(x.d.size() + y.d.size(), 0);
			for (size_t i = 0; i < x.d.size(); i++) {
				unsigned long long carry = 0;
				for (size_t j = 0; j < y.d.size(); j++) {
					unsigned long long cur = (unsigned long long) x.d[i] * y.d[j] + r.d[i + j] + carry;
					r.d[i + j] = (uint32_t) (cur & 0xFFFFFFFFULL);
					carry = cur >> 32;
				}
				size_t k = i + y.d.size();
				while (carry != 0) {
					if (k == r.d.size()) {
						r.d.push_back(0);
					}
					unsigned long long cur = (unsigned long long) r.d[k] + carry;
					r.d[k] = (uint32_t) (cur & 0xFFFFFFFFULL);
					carry = cur >> 32;
					k++;
				}
			}
			r.neg = x.neg != y.neg;
			r.normalize();
			return r;
		}

		// x mod m，返回 0 <= r < m
		// 注意 java 的 BigInteger.mod 结果恒非负（不是 remainder），这里跟着它
		static int mod(const BigInt &x, int m) {
			unsigned long long r = 0;
			unsigned long long um = (unsigned long long) m;
			// 从最高肢往下：r = (r * 2^32 + 当前肢) % m
			// r < m <= 1e9+7，所以 r * 2^32 < 2^62，unsigned long long 装得下
			for (size_t i = x.d.size(); i-- > 0;) {
				r = (r * 4294967296ULL + x.d[i]) % um;
			}
			if (x.neg && r != 0) {
				r = um - r;
			}
			return (int) r;
		}
	};

	// 为了测试
	// 原 java: (long) (Math.random() * Long.MAX_VALUE)，取值落在 [0, 2^63-1]
	// C++ 侧用 mt19937_64 取 63 位，分布与 java 那句等价（只差种子）
	inline static mt19937_64 rng{0x2545F4914F6CDD1DULL};

	// 为了测试
	static long long random() {
		return (long long) (rng() >> 1);
	}

	// 计算 ((a + b) * (c - d) + (a * c - b * d)) % mod 的非负结果
	static int f1(long long a, long long b, long long c, long long d, int mod) {
		BigInt o1 = BigInt::fromLong(a); // a
		BigInt o2 = BigInt::fromLong(b); // b
		BigInt o3 = BigInt::fromLong(c); // c
		BigInt o4 = BigInt::fromLong(d); // d
		BigInt o5 = BigInt::add(o1, o2); // a + b
		BigInt o6 = BigInt::sub(o3, o4); // c - d
		BigInt o7 = BigInt::mul(o1, o3); // a * c
		BigInt o8 = BigInt::mul(o2, o4); // b * d
		BigInt o9 = BigInt::mul(o5, o6); // (a + b) * (c - d)
		BigInt o10 = BigInt::sub(o7, o8); // (a * c - b * d)
		BigInt o11 = BigInt::add(o9, o10); // ((a + b) * (c - d) + (a * c - b * d))
		// ((a + b) * (c - d) + (a * c - b * d)) % mod
		// 原 java 这里是 BigInteger o12 = o11.mod(...)，
		// 而 BigInteger.mod 的结果恒非负，所以下面 signum() == -1 的分支其实走不到；
		// 保留它只为和原代码逐行对应
		int o12 = BigInt::mod(o11, mod);
		if (o12 < 0) {
			// 如果是负数那么+mod返回
			return o12 + mod;
		} else {
			// 如果不是负数直接返回
			return o12;
		}
	}

	// 计算 ((a + b) * (c - d) + (a * c - b * d)) % mod 的非负结果
	// 同余原理版：每一步都先取模，乘积用 long long 接住再取模（int * int 会溢出）
	static int f2(long long a, long long b, long long c, long long d, int mod) {
		int o1 = (int) (a % mod); // a
		int o2 = (int) (b % mod); // b
		int o3 = (int) (c % mod); // c
		int o4 = (int) (d % mod); // d
		int o5 = (o1 + o2) % mod; // a + b
		int o6 = (o3 - o4 + mod) % mod; // c - d
		int o7 = (int) (((long long) o1 * o3) % mod); // a * c
		int o8 = (int) (((long long) o2 * o4) % mod); // b * d
		int o9 = (int) (((long long) o5 * o6) % mod); // (a + b) * (c - d)
		int o10 = (o7 - o8 + mod) % mod; // (a * c - b * d)
		int ans = (o9 + o10) % mod; // ((a + b) * (c - d) + (a * c - b * d)) % mod
		return ans;
	}

};

// 原 java 的 main 是纯对数器：跑 10 万组随机数比 f1 / f2，再打印一组样例
// tests.cpp 里用 #define NO_MAIN 把这段切掉，只复用上面的实现
#ifndef NO_MAIN
int main() {
	cout << "测试开始" << endl;
	int testTime = 100000;
	int mod = 1000000007;
	for (int i = 0; i < testTime; i++) {
		long long a = Code03_SameMod::random();
		long long b = Code03_SameMod::random();
		long long c = Code03_SameMod::random();
		long long d = Code03_SameMod::random();
		if (Code03_SameMod::f1(a, b, c, d, mod) != Code03_SameMod::f2(a, b, c, d, mod)) {
			cout << "出错了!" << endl;
		}
	}
	cout << "测试结束" << endl;

	cout << "===" << endl;
	long long a = Code03_SameMod::random();
	long long b = Code03_SameMod::random();
	long long c = Code03_SameMod::random();
	long long d = Code03_SameMod::random();
	cout << "a : " << a << endl;
	cout << "b : " << b << endl;
	cout << "c : " << c << endl;
	cout << "d : " << d << endl;
	cout << "===" << endl;
	cout << "f1 : " << Code03_SameMod::f1(a, b, c, d, mod) << endl;
	cout << "f2 : " << Code03_SameMod::f2(a, b, c, d, mod) << endl;
	return 0;
}
#endif