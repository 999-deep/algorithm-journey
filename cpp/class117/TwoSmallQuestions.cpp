// ============================================================
// 第 117 集【扩展】倍增算法和ST表  ·  TwoSmallQuestions
// 题目：关于二进制的两个小问题（课件第 2 页）
//   1) 给定正数 x，已知用 m 个二进制位一定能表示 x，从高位到低位打印每一位
//   2) 给定正数 x，打印 <= x 最大的 2 的幂是 2 的几次方（要防溢出）
// 题目链接：无（课件配套的两个热身问题，不涉及判题）
// 原文件  ：src/class117/TwoSmallQuestions.java
// 编译    ：g++ -std=c++17 -O2 -Wall TwoSmallQuestions.cpp -o TwoSmall
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct TwoSmallQuestions {

	// 给定一个正数x
	// 已知用m个二进制位一定能表示x
	// 从高位到低位打印x每一位的状态
	static void show1(int x, int m) {
		for (int p = m - 1, t = x; p >= 0; p--) {
			if ((1 << p) <= t) {
				t -= 1 << p;
				cout << x << "的第" << p << "位是1\n";
			} else {
				cout << x << "的第" << p << "位是0\n";
			}
		}
	}

	// 给定一个正数x
	// 打印<=x最大的2的幂
	// 到底是2的几次方
	static void show2(int x) {
		int power = 0;
		// 以下注释掉的写法不对，没有考虑溢出
//		while ((1 << power) <= x) {
//			power++;
//		}
//		power--;
		// 防止溢出的写法
		while ((1 << power) <= (x >> 1)) {
			power++;
		}
		cout << "<=" << x << "最大的2的幂，是2的" << power << "次方\n";
	}

};

#ifndef NO_MAIN
int main() {
	// 需要保证用m个二进制位一定能表示x
	int x = 101;
	int m = 10;
	TwoSmallQuestions::show1(x, m);

	x = 13;
	TwoSmallQuestions::show2(x);
	x = 16;
	TwoSmallQuestions::show2(x);
	x = 2000000000;
	TwoSmallQuestions::show2(x);
	return 0;
}
#endif