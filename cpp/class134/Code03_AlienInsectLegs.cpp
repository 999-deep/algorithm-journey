// ============================================================
// 第 134 集【扩展】高斯消元专题2-解决异或方程组  ·  Code03_AlienInsectLegs
// 题目：外星千足虫（洛谷 P2447）
//   n 种虫子，腿数为奇数的是外星虫，偶数的是地球虫；m 条测量记录，每条给一个
//   参与测量的虫子集合（01 串）和总腿数的奇偶。问：最少用前 k 条记录就能唯一确定
//   所有虫子的属性？输出这个 k 和每种虫子的属性；用满 m 条仍不能确定则输出
//   "Cannot Determine"。1 <= n <= 1000，1 <= m <= 2000。
// 题目链接：https://www.luogu.com.cn/problem/P2447
// 原文件  ：src/class134/Code03_AlienInsectLegs.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_AlienInsectLegs.cpp -o Code03
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_AlienInsectLegs {

	static const int BIT = 64;

	static const int MAXN = 2002;

	static const int MAXM = MAXN / BIT + 1;

	inline static long long mat[MAXN][MAXM];

	inline static int n, m, s;

	inline static int need;

	// 高斯消元解决异或方程组模版 + 位图，很小的改写
	static void gauss(int n) {
		need = 0;
		for (int i = 1; i <= n; i++) {
			for (int j = i; j <= n; j++) {
				if (get(j, i) == 1) {
					swap(i, j);
					need = max(need, j);
					break;
				}
			}
			// 一旦没有唯一解，可以结束了
			if (get(i, i) == 0) {
				return;
			}
			for (int j = 1; j <= n; j++) {
				if (i != j && get(j, i) == 1) {
					// 因为列从1开始，所以从第1位状态开始才有用
					// 于是1~n+1列的状态，对应1~n+1位
					// 但是位图中永远有0位，只不过从来不使用
					// 于是一共有n+2位状态，都需要异或
					eor(i, j, n + 2);
				}
			}
		}
	}

	// 把row行，col列的状态设置成v
	static void set(int row, int col, int v) {
		if (v == 0) {
			mat[row][col / BIT] &= ~(1LL << (col % BIT));
		} else {
			mat[row][col / BIT] |= 1LL << (col % BIT);
		}
	}

	// 得到row行，col列的状态
	static int get(int row, int col) {
		return ((mat[row][col / BIT] >> (col % BIT)) & 1) == 1 ? 1 : 0;
	}

	// row2行状态 = row2行状态 ^ row1行状态
	// 状态一共有bits位
	static void eor(int row1, int row2, int bits) {
		for (int k = 0; k <= bits / BIT; k++) {
			mat[row2][k] ^= mat[row1][k];
		}
	}

	// 原 Java 交换的是两个 long[] 行引用，这里交换整行内容，语义等价
	static void swap(int a, int b) {
		std::swap(mat[a], mat[b]);
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code03_AlienInsectLegs::n >> Code03_AlienInsectLegs::m;
	Code03_AlienInsectLegs::s = max(Code03_AlienInsectLegs::n, Code03_AlienInsectLegs::m);
	for (int i = 1; i <= Code03_AlienInsectLegs::m; i++) {
		string line;
		cin >> line;
		for (int j = 1; j <= Code03_AlienInsectLegs::n; j++) {
			Code03_AlienInsectLegs::set(i, j, line[j - 1] - '0');
		}
		int b;
		cin >> b;
		Code03_AlienInsectLegs::set(i, Code03_AlienInsectLegs::s + 1, b);
	}
	Code03_AlienInsectLegs::gauss(Code03_AlienInsectLegs::s);
	int sign = 1;
	for (int i = 1; i <= Code03_AlienInsectLegs::n; i++) {
		if (Code03_AlienInsectLegs::get(i, i) == 0) {
			sign = 0;
			break;
		}
	}
	if (sign == 0) {
		cout << "Cannot Determine\n";
	} else {
		cout << Code03_AlienInsectLegs::need << "\n";
		for (int i = 1; i <= Code03_AlienInsectLegs::n; i++) {
			if (Code03_AlienInsectLegs::get(i, Code03_AlienInsectLegs::s + 1) == 1) {
				cout << "?y7M#\n";
			} else {
				cout << "Earth\n";
			}
		}
	}
	return 0;
}
#endif