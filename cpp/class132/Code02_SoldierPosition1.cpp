// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code02_SoldierPosition1
// 题目：炮兵阵地（洛谷 P2704 / POJ 1185）
//   n * m 的 01 网格，1 表示可以摆炮兵；炮兵的十字攻击范围是上下左右各 2 格。
//   求最多能摆几个互不攻击的炮兵。
// 题目链接：https://www.luogu.com.cn/problem/P2704
// 原文件  ：src/class132/Code02_SoldierPosition1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SoldierPosition1.cpp -o Code02
// 提交洛谷时把结构体名改成 Main（原 java 注释也是这么写的）
// 说明：本文件是「不压缩空间」的版本，dp 为 [行][本行状态][上一行状态]。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SoldierPosition1 {

	static const int MAXN = 100;
	static const int MAXM = 10;
	static const int MAXS = 60;

	inline static int grid[MAXN][MAXM];
	inline static int dp[MAXN][MAXS][MAXS];
	inline static int sta[MAXS];
	inline static int n, m, k;

//	// 打印num第m-1位到第0位的二进制状态
//	static void printBinary(int num) {
//		for (int i = m - 1; i >= 0; i--) {
//			cout << ((num & (1 << i)) == 0 ? "0" : "1");
//		}
//		cout << "\n";
//	}

	// 递归预处理所有「同一行内合法」的状态
	// 选完 j 号位后，下一个可选位至少是 j+3（横向也要隔 2 格）
	static void prepare(int j, int s) {
		if (j >= m) {
			sta[k++] = s;
		} else {
			prepare(j + 1, s);
			prepare(j + 3, s | (1 << j));
		}
	}

	static int compute() {
		for (int a = 0, cnt; a < k; a++) {
			cnt = Code02_SoldierPosition1::cnt(0, sta[a]);
			dp[0][a][0] = cnt;
		}
		for (int i = 1; i < n; i++) {
			for (int a = 0, cnt; a < k; a++) {
				cnt = Code02_SoldierPosition1::cnt(i, sta[a]);
				for (int b = 0; b < k; b++) {
					if ((sta[a] & sta[b]) == 0) {
						for (int c = 0; c < k; c++) {
							if ((sta[b] & sta[c]) == 0 && (sta[a] & sta[c]) == 0) {
								dp[i][a][b] = std::max(dp[i][a][b], dp[i - 1][b][c] + cnt);
							}
						}
					}
				}
			}
		}
		int ans = 0;
		for (int a = 0; a < k; a++) {
			for (int b = 0; b < k; b++) {
				ans = std::max(ans, dp[n - 1][a][b]);
			}
		}
		return ans;
	}

	// 第i行士兵状态为s，结合grid第i号的状况
	// 返回摆放士兵的数量
	static int cnt(int i, int s) {
		int ans = 0;
		for (int j = 0; j < m; j++) {
			if (((s >> j) & 1) == 1 && grid[i][j] == 1) {
				ans++;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string line;
	cin >> Code02_SoldierPosition1::n >> Code02_SoldierPosition1::m;
	Code02_SoldierPosition1::k = 0;
	for (int i = 0; i < Code02_SoldierPosition1::n; i++) {
		cin >> line;
		for (int j = 0; j < Code02_SoldierPosition1::m; j++) {
			Code02_SoldierPosition1::grid[i][j] = line[j] == 'H' ? 0 : 1;
		}
	}
	Code02_SoldierPosition1::prepare(0, 0);
	cout << Code02_SoldierPosition1::compute() << "\n";
	return 0;
}
#endif