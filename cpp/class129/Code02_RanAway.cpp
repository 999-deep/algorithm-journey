// ============================================================
// 第 129 集【扩展】动态规划优化专题3-倍增优化  ·  Code02_RanAway
// 题目：跑路（洛谷 P1613）
//   n 个点 m 条有向边，每条边长 1 公里；有一个跑路器，每秒可以直接移动 2^k 公里，
//   每秒可以随意决定 k。保证 1 到 n 可达，返回 1 到 n 最少用几秒。
// 题目链接：https://www.luogu.com.cn/problem/P1613
// 原文件  ：src/class129/Code02_RanAway.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_RanAway.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_RanAway {

	static const int MAXN = 61;
	static const int MAXP = 64;
	static const int NA = INT_MAX;

	// st[i][j][p] : i到j的距离是不是2^p
	inline static bool st[MAXN][MAXN][MAXP + 1];

	// time[i][j] : i到j的最短时间
	inline static int time_[MAXN][MAXN];

	inline static int n, m;

	static void build() {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				st[i][j][0] = false;
				time_[i][j] = NA;
			}
		}
	}

	// 需要先掌握，讲解065 - Floyd算法
	static int compute() {
		// 先枚举次方
		// 再枚举跳板
		// 最后枚举每一组(i,j)
		for (int p = 1; p <= MAXP; p++) {
			for (int jump = 1; jump <= n; jump++) {
				for (int i = 1; i <= n; i++) {
					for (int j = 1; j <= n; j++) {
						if (st[i][jump][p - 1] && st[jump][j][p - 1]) {
							st[i][j][p] = true;
							time_[i][j] = 1;
						}
					}
				}
			}
		}
		if (time_[1][n] != 1) {
			// 先枚举跳板
			// 最后枚举每一组(i,j)
			for (int jump = 1; jump <= n; jump++) {
				for (int i = 1; i <= n; i++) {
					for (int j = 1; j <= n; j++) {
						if (time_[i][jump] != NA && time_[jump][j] != NA) {
							time_[i][j] = min(time_[i][j], time_[i][jump] + time_[jump][j]);
						}
					}
				}
			}
		}
		return time_[1][n];
	}
};

#ifndef NO_MAIN
int main() {
	// 原 Java 用 StreamTokenizer 读入，等价于下面这种快速读入
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code02_RanAway::n;
	Code02_RanAway::build();
	cin >> Code02_RanAway::m;
	for (int i = 1, u, v; i <= Code02_RanAway::m; i++) {
		cin >> u >> v;
		Code02_RanAway::st[u][v][0] = true;
		Code02_RanAway::time_[u][v] = 1;
	}
	cout << Code02_RanAway::compute() << "\n";
	return 0;
}
#endif