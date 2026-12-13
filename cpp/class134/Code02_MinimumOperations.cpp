// ============================================================
// 第 134 集【扩展】高斯消元专题2-解决异或方程组  ·  Code02_MinimumOperations
// 题目：全变成1的最少操作次数（洛谷 P2962）
//   n 个点 m 条无向边，每个点初始状态都是 0；操作一个点会让它自己和相邻点的状态
//   全部取反；希望所有点都变成 1，求最少操作次数。保证一定能做到，没有重边和自环。
//   1 <= n <= 35，1 <= m <= 595。
// 题目链接：https://www.luogu.com.cn/problem/P2962
// 原文件  ：src/class134/Code02_MinimumOperations.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MinimumOperations.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MinimumOperations {

	static const int MAXN = 37;

	inline static int mat[MAXN][MAXN];

	inline static int op[MAXN];

	inline static int n, ans;

	static void prepare() {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				mat[i][j] = 0;
			}
			mat[i][i] = 1;
			mat[i][n + 1] = 1;
			op[i] = 0;
		}
	}

	// 高斯消元解决异或方程组模版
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

	static void dfs(int i, int num) {
		if (num >= ans) { // 剪枝
			return;
		}
		if (i == 0) {
			ans = num;
		} else {
			if (mat[i][i] == 0) {
				// 当前是自由元
				// 自由元一定不依赖主元
				// 自由元也一定不依赖其他自由元
				// 所以当前自由元一定可以自行决定要不要操作
				op[i] = 0;
				dfs(i - 1, num);
				op[i] = 1;
				dfs(i - 1, num + 1);
			} else {
				// 当前是主元
				// 主元可能被其他自由元影响
				// 而且一定有，当前主元的编号 < 影响它的自由元编号
				// 所以会影响当前主元的自由元们，一定已经确定了要不要操作
				// 那么当前主元要不要操作，也就确定了
				int cur = mat[i][n + 1];
				for (int j = i + 1; j <= n; j++) {
					if (mat[i][j] == 1) {
						cur ^= op[j];
					}
				}
				dfs(i - 1, num + cur);
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code02_MinimumOperations::n;
	Code02_MinimumOperations::prepare();
	int m;
	cin >> m;
	for (int i = 1, u, v; i <= m; i++) {
		cin >> u >> v;
		Code02_MinimumOperations::mat[u][v] = 1;
		Code02_MinimumOperations::mat[v][u] = 1;
	}
	Code02_MinimumOperations::gauss(Code02_MinimumOperations::n);
	int sign = 1;
	for (int i = 1; i <= Code02_MinimumOperations::n; i++) {
		if (Code02_MinimumOperations::mat[i][i] == 0) {
			sign = 0;
			break;
		}
	}
	if (sign == 1) {
		// 唯一解
		Code02_MinimumOperations::ans = 0;
		for (int i = 1; i <= Code02_MinimumOperations::n; i++) {
			if (Code02_MinimumOperations::mat[i][Code02_MinimumOperations::n + 1] == 1) {
				Code02_MinimumOperations::ans++;
			}
		}
	} else {
		// 多解
		Code02_MinimumOperations::ans = Code02_MinimumOperations::n;
		Code02_MinimumOperations::dfs(Code02_MinimumOperations::n, 0);
	}
	cout << Code02_MinimumOperations::ans << "\n";
	return 0;
}
#endif