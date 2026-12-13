// ============================================================
// 第 134 集【扩展】高斯消元专题2-解决异或方程组  ·  ShowDetails
// 题目：课上讲述高斯消元解决异或方程组的例子（无 OJ）
//   四个 3~4 元一次异或方程组：有唯一解的、矛盾的、有多解的，
//   用同一份高斯消元模版跑完打印矩阵，观察主元与自由元的依赖关系。
// 题目链接：无（课堂演示）
// 原文件  ：src/class134/ShowDetails.java
// 编译    ：g++ -std=c++17 -O2 -Wall ShowDetails.cpp -o ShowDetails
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct ShowDetails {

	static const int MAXN = 101;

	inline static int mat[MAXN][MAXN];

	// 高斯消元解决异或方程组模版
	// 需要保证变量有n个，表达式也有n个
	static void gauss(int n) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (j < i && mat[j][j] == 1) {
					continue;
				}
				if (mat[j][i] == 1) {
					swap(i, j);
					break;
				}
			}
			if (mat[i][i] == 1) {
				for (int j = 1; j <= n; j++) {
					if (i != j && mat[j][i] == 1) {
						for (int k = i; k <= n + 1; k++) {
							mat[j][k] ^= mat[i][k];
						}
					}
				}
			}
		}
	}

	// 原 Java 交换的是两个 int[] 行引用，这里交换整行内容，语义等价
	static void swap(int a, int b) {
		std::swap(mat[a], mat[b]);
	}

	static void print(int n) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n + 1; j++) {
				cout << mat[i][j] << " ";
			}
			cout << "\n";
		}
		cout << "========================\n";
	}
};

#ifndef NO_MAIN
int main() {
	cout << "课上图解的例子，有唯一解\n";
	// x1 ^ x2 ^ x3 = 0
	// x1 ^ x3 ^ x4 = 1
	// x2 ^ x3 ^ x4 = 1
	// x3 ^ x4 = 0
	ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 1; ShowDetails::mat[1][3] = 1; ShowDetails::mat[1][4] = 0; ShowDetails::mat[1][5] = 0;
	ShowDetails::mat[2][1] = 1; ShowDetails::mat[2][2] = 0; ShowDetails::mat[2][3] = 1; ShowDetails::mat[2][4] = 1; ShowDetails::mat[2][5] = 1;
	ShowDetails::mat[3][1] = 0; ShowDetails::mat[3][2] = 1; ShowDetails::mat[3][3] = 1; ShowDetails::mat[3][4] = 1; ShowDetails::mat[3][5] = 1;
	ShowDetails::mat[4][1] = 0; ShowDetails::mat[4][2] = 0; ShowDetails::mat[4][3] = 1; ShowDetails::mat[4][4] = 1; ShowDetails::mat[4][5] = 0;
	ShowDetails::gauss(4);
	ShowDetails::print(4);

	cout << "表达式存在矛盾的例子\n";
	// x1 ^ x2 = 1
	// x1 ^ x3 = 1
	// x2 ^ x3 = 1
	ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 1; ShowDetails::mat[1][3] = 0; ShowDetails::mat[1][4] = 1;
	ShowDetails::mat[2][1] = 1; ShowDetails::mat[2][2] = 0; ShowDetails::mat[2][3] = 1; ShowDetails::mat[2][4] = 1;
	ShowDetails::mat[3][1] = 0; ShowDetails::mat[3][2] = 1; ShowDetails::mat[3][3] = 1; ShowDetails::mat[3][4] = 1;
	ShowDetails::gauss(3);
	ShowDetails::print(3);

	cout << "表达式存在多解的例子\n";
	// x1 ^ x3 = 1
	// x2 ^ x3 = 1
	// x1 ^ x2 = 0
	ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 0; ShowDetails::mat[1][3] = 1; ShowDetails::mat[1][4] = 1;
	ShowDetails::mat[2][1] = 0; ShowDetails::mat[2][2] = 1; ShowDetails::mat[2][3] = 1; ShowDetails::mat[2][4] = 1;
	ShowDetails::mat[3][1] = 1; ShowDetails::mat[3][2] = 1; ShowDetails::mat[3][3] = 0; ShowDetails::mat[3][4] = 0;
	ShowDetails::mat[4][1] = 1; ShowDetails::mat[4][2] = 1; ShowDetails::mat[4][3] = 0; ShowDetails::mat[4][4] = 0;
	ShowDetails::gauss(3);
	ShowDetails::print(3);

	cout << "注意下面这个多解的例子\n";
	// x1 ^ x3 ^ x4 = 0
	// x2 ^ x3 ^ x4 = 0
	// x1 ^ x2 = 0
	// x3 ^ x4 = 1
	ShowDetails::mat[1][1] = 1; ShowDetails::mat[1][2] = 0; ShowDetails::mat[1][3] = 1; ShowDetails::mat[1][4] = 1; ShowDetails::mat[1][5] = 0;
	ShowDetails::mat[2][1] = 0; ShowDetails::mat[2][2] = 1; ShowDetails::mat[2][3] = 1; ShowDetails::mat[2][4] = 1; ShowDetails::mat[2][5] = 0;
	ShowDetails::mat[3][1] = 1; ShowDetails::mat[3][2] = 1; ShowDetails::mat[3][3] = 0; ShowDetails::mat[3][4] = 0; ShowDetails::mat[3][5] = 0;
	ShowDetails::mat[4][1] = 0; ShowDetails::mat[4][2] = 0; ShowDetails::mat[4][3] = 1; ShowDetails::mat[4][4] = 1; ShowDetails::mat[4][5] = 1;
	ShowDetails::gauss(4);
	ShowDetails::print(4);
	cout << "最后一个例子里\n";
	cout << "主元x1和x2，不受其他自由元影响，值可以直接确定\n";
	cout << "但是主元x3，受到自由元x4的影响，x3 ^ x4 = 1\n";
	cout << "只有自由元x4确定了值，主元x3的值才能确定\n";
	cout << "这里是想说，消元完成后，如果结论是多解，那么\n";
	cout << "有些主元的值可以直接确定\n";
	cout << "有些主元的值需要若干自由元确定之后才能确定\n";
	cout << "这就是上节课，也就是讲解133讲的：\n";
	cout << "主元和自由元之间的依赖关系\n";
	cout << "请确保已经掌握\n";
	return 0;
}
#endif