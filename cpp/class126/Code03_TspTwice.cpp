// ============================================================
// 第 126 集【扩展】三进制状压dp  ·  Code03_TspTwice
// 题目：节点最多经过两次的 TSP（HDU 3001 Travelling）
//   n 个点、m 条无向带权边，任选起点，要走遍所有点，每个点最多到达两次，
//   最终不必回到起点，求最小总路程；无解输出 -1。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=3001
// 原文件  ：src/class126/Code03_TspTwice.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TspTwice.cpp -o Code03
// 提交时请把类名改成 "Main"，可以通过所有用例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_TspTwice {

	static const int MAXN = 10;
	// 原版写 (int)Math.pow(3, MAXN)，常量折叠后就是 3^10 = 59049
	static const int MAXS = 59049;

	inline static int n;
	inline static int m;
	inline static int maxs;

	inline static int graph[MAXN][MAXN];

	// dp[i][s]：当前停在 i，三进制状态 s 表示每个点"还需要经过几次"时的最小花费
	inline static int dp[MAXN][MAXS];

	// 每个点次数恰为 1 或 2 的所有三进制状态，共 2^n 个
	inline static int complete[1 << MAXN];

	inline static int size;

	static void build() {
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				graph[i][j] = INT_MAX;
			}
		}
		maxs = (int) pow(3, n);
		for (int i = 0; i < n; i++) {
			for (int s = 0; s < maxs; s++) {
				dp[i][s] = -1;
			}
		}
		size = 0;
		dfs(0, 1, 0);
	}

	static void dfs(int i, int bit, int s) {
		if (i == n) {
			complete[size++] = s;
		} else {
			dfs(i + 1, bit * 3, s + bit);
			dfs(i + 1, bit * 3, s + 2 * bit);
		}
	}

	static int compute() {
		int ans = INT_MAX;
		for (int k = 0; k < size; k++) {
			for (int i = 0, bit = 1; i < n; i++, bit *= 3) {
				ans = min(ans, f(i, complete[k] - bit));
			}
		}
		return ans;
	}

	static int f(int i, int s) {
		if (s == 0) {
			return 0;
		}
		if (dp[i][s] != -1) {
			return dp[i][s];
		}
		int ans = INT_MAX;
		for (int j = 0, bit = 1, pre; j < n; j++, bit *= 3) {
			if ((s / bit) % 3 > 0) {
				pre = f(j, s - bit);
				if (pre != INT_MAX && graph[j][i] != INT_MAX) {
					ans = min(ans, pre + graph[j][i]);
				}
			}
		}
		dp[i][s] = ans;
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 Java 用 StreamTokenizer 读到 EOF，这里对应 cin 读到 EOF
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	while (cin >> Code03_TspTwice::n >> Code03_TspTwice::m) {
		Code03_TspTwice::build();
		for (int i = 1, u, v, w; i <= Code03_TspTwice::m; i++) {
			cin >> u >> v >> w;
			u--;
			v--;
			if (w < Code03_TspTwice::graph[u][v]) {
				Code03_TspTwice::graph[u][v] = Code03_TspTwice::graph[v][u] = w;
			}
		}
		int ans = Code03_TspTwice::compute();
		cout << (ans == INT_MAX ? -1 : ans) << "\n";
	}
	return 0;
}
#endif