// ============================================================
// 第 117 集【扩展】倍增算法和ST表  ·  Code03_SparseTableGCD
// 题目：ST 表维护最大公约数（洛谷 P1890 gcd区间）
//   长度 n 的数组，m 次询问 arr[l..r] 上所有数的最大公约数。
// 题目链接：https://www.luogu.com.cn/problem/P1890
// 原文件  ：src/class117/Code03_SparseTableGCD.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SparseTableGCD.cpp -o Code03
// 提交    ：把结构体名改成 Main 即可（原 java 注释也是这么说的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// ST表查询最大公约数
// 给定一个长度为n的数组arr，一共有m次查询
// 每次查询arr[l~r]上所有数的最大公约数
// 测试链接 : https://www.luogu.com.cn/problem/P1890
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code03_SparseTableGCD {

	static const int MAXN = 1001;

	static const int LIMIT = 10;

	inline static int arr[MAXN];

	inline static int log2[MAXN];

	inline static int stgcd[MAXN][LIMIT];

	static void build(int n) {
		log2[0] = -1;
		for (int i = 1; i <= n; i++) {
			log2[i] = log2[i >> 1] + 1;
			stgcd[i][0] = arr[i];
		}
		for (int p = 1; p <= log2[n]; p++) {
			for (int i = 1; i + (1 << p) - 1 <= n; i++) {
				stgcd[i][p] = gcd(stgcd[i][p - 1], stgcd[i + (1 << (p - 1))][p - 1]);
			}
		}
	}

	// 算法讲解041 - 辗转相除法求最大公约数
	static int gcd(int a, int b) {
		return b == 0 ? a : gcd(b, a % b);
	}

	static int query(int l, int r) {
		int p = log2[r - l + 1];
		return gcd(stgcd[l][p], stgcd[r - (1 << p) + 1][p]);
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> Code03_SparseTableGCD::arr[i];
	}
	Code03_SparseTableGCD::build(n);
	for (int i = 1, l, r; i <= m; i++) {
		cin >> l >> r;
		cout << Code03_SparseTableGCD::query(l, r) << '\n';
	}
	return 0;
}
#endif