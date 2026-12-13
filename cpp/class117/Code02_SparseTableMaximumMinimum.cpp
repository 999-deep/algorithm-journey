// ============================================================
// 第 117 集【扩展】倍增算法和ST表  ·  Code02_SparseTableMaximumMinimum
// 题目：ST 表维护最大值和最小值（洛谷 P2880 [USACO07JAN] Balanced Lineup G）
//   长度 n 的数组，m 次询问 arr[l..r] 的 (最大值 - 最小值)。
// 题目链接：https://www.luogu.com.cn/problem/P2880
// 原文件  ：src/class117/Code02_SparseTableMaximumMinimum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SparseTableMaximumMinimum.cpp -o Code02
// 提交    ：把结构体名改成 Main 即可（原 java 注释也是这么说的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// ST表查询最大值和最小值
// 给定一个长度为n的数组arr，一共有m次查询
// 每次查询arr[l~r]上的最大值和最小值
// 每次查询只需要打印最大值-最小值的结果
// 测试链接 : https://www.luogu.com.cn/problem/P2880
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code02_SparseTableMaximumMinimum {

	static const int MAXN = 50001;

	// 2的15次方是<=50001且最接近的
	// 所以次方可能是0~15
	// 于是准备16长度够用了
	static const int LIMIT = 16;

	inline static int arr[MAXN];

	// log2[i] : 查询<=i情况下，最大的2的幂，是2的几次方
	inline static int log2[MAXN];

	inline static int stmax[MAXN][LIMIT];

	inline static int stmin[MAXN][LIMIT];

	static void build(int n) {
		log2[0] = -1;
		for (int i = 1; i <= n; i++) {
			log2[i] = log2[i >> 1] + 1;
			stmax[i][0] = arr[i];
			stmin[i][0] = arr[i];
		}
		for (int p = 1; p <= log2[n]; p++) {
			for (int i = 1; i + (1 << p) - 1 <= n; i++) {
				stmax[i][p] = max(stmax[i][p - 1], stmax[i + (1 << (p - 1))][p - 1]);
				stmin[i][p] = min(stmin[i][p - 1], stmin[i + (1 << (p - 1))][p - 1]);
			}
		}
	}

	static int query(int l, int r) {
		int p = log2[r - l + 1];
		int a = max(stmax[l][p], stmax[r - (1 << p) + 1][p]);
		int b = min(stmin[l][p], stmin[r - (1 << p) + 1][p]);
		return a - b;
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> Code02_SparseTableMaximumMinimum::arr[i];
	}
	Code02_SparseTableMaximumMinimum::build(n);
	for (int i = 1, l, r; i <= m; i++) {
		cin >> l >> r;
		cout << Code02_SparseTableMaximumMinimum::query(l, r) << '\n';
	}
	return 0;
}
#endif