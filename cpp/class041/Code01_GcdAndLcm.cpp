// ============================================================
// 第 041 集【必备】最大公约数、同余原理  ·  Code01_GcdAndLcm
// 题目：最大公约数、最小公倍数
//   辗转相除法 gcd(a, b) = gcd(b, a % b)，配一段完整证明；
//   lcm(a, b) = a / gcd(a, b) * b（先除后乘，防溢出）。
// 题目链接：无（PPT 基础课工具函数，原 java 无测试链接）
// 原文件  ：src/class041/Code01_GcdAndLcm.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code01_GcdAndLcm.cpp
// 说明    ：1) 原 java 没有 main（纯工具类），这里也不写 main，用 -c 只做编译检查。
//           2) 原 java 的参数是 long（64 位）。Windows 上 long 是 32 位（LLP64），
//              所以这里一律写成 long long，才是 Java long 的等价物。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_GcdAndLcm {

	// 证明辗转相除法就是证明如下关系：
	// gcd(a, b) = gcd(b, a % b)
	// 假设a % b = r，即需要证明的关系为：gcd(a, b) = gcd(b, r)
	// 证明过程：
	// 因为a % b = r，所以如下两个等式必然成立
	// 1) a = b * q + r，q为0、1、2、3....中的一个整数
	// 2) r = a − b * q，q为0、1、2、3....中的一个整数
	// 假设u是a和b的公因子，则有: a = s * u, b = t * u
	// 把a和b带入2)得到，r = s * u - t * u * q = (s - t * q) * u
	// 这说明 : u如果是a和b的公因子，那么u也是r的因子
	// 假设v是b和r的公因子，则有: b = x * v, r = y * v
	// 把b和r带入1)得到，a = x * v * q + y * v = (x * q + y) * v
	// 这说明 : v如果是b和r的公因子，那么v也是a的公因子
	// 综上，a和b的每一个公因子 也是 b和r的一个公因子，反之亦然
	// 所以，a和b的全体公因子集合 = b和r的全体公因子集合
	// 即gcd(a, b) = gcd(b, r)
	// 证明结束
	static long long gcd(long long a, long long b) {
		return b == 0 ? a : gcd(b, a % b);
	}

	// 先除后乘：(a / gcd) * b，避免 a * b 先溢出
	static long long lcm(long long a, long long b) {
		return (long long) a / gcd(a, b) * b;
	}

};