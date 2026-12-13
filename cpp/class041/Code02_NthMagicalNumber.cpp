// ============================================================
// 第 041 集【必备】最大公约数、同余原理  ·  Code02_NthMagicalNumber
// 题目：第 N 个神奇数字（LeetCode 878）
//   一个正整数如果能被 a 或 b 整除，那么它是神奇的。
//   给定 n、a、b，返回第 n 个神奇的数字，答案对 1e9+7 取模。
// 题目链接：https://leetcode.cn/problems/nth-magical-number/
// 原文件  ：src/class041/Code02_NthMagicalNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code02_NthMagicalNumber.cpp
// 说明    ：1) LeetCode 模式，原 java 没有 main，这里也不写 main（用 -c 编译检查）。
//              提交 LeetCode 时把类名 Code02_NthMagicalNumber 改成 Solution，
//              方法名 nthMagicalNumber 保持不变。
//           2) 原 java 里的 long 在 Windows 的 C++ 里是 32 位，统一换成 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_NthMagicalNumber {

	// 数出 1....m 里有多少个被 a 或 b 整除的数：
	// m / a + m / b - m / lcm（容斥，重复数的是 lcm 的倍数）
	// 这个计数关于 m 单调不减，所以能二分
	static int nthMagicalNumber(int n, int a, int b) {
		// 原 java 写成 long lcm = lcm(a, b);
		// java 允许局部变量和方法同名（lcm(a,b) 带括号，java 只当方法调用），
		// C++ 不允许：局部变量 lcm 在它的初始化式里就已可见，直接写 lcm(a, b) 会报
		// "called object type 'long long' is not a function"。
		// 为了不改动变量名，这里用全限定名调用静态方法，语义与原 java 一致。
		long long lcm = Code02_NthMagicalNumber::lcm(a, b);
		long long ans = 0;
		// l = 0
		// r = (long) n * Math.min(a, b)
		// l......r
		for (long long l = 0, r = (long long) n * min(a, b), m = 0; l <= r;) {
			m = (l + r) / 2;
			// 1....m
			if (m / a + m / b - m / lcm >= n) {
				ans = m;
				r = m - 1;
			} else {
				l = m + 1;
			}
		}
		return (int) (ans % 1000000007);
	}

	static long long gcd(long long a, long long b) {
		return b == 0 ? a : gcd(b, a % b);
	}

	static long long lcm(long long a, long long b) {
		return (long long) a / gcd(a, b) * b;
	}

};