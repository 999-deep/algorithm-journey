// ============================================================
// 第 143 集【扩展】同余最短路  ·  Code05_Knapsack
// 题目：背包（洛谷 P9140）
//   一共有 n 种物品，第 i 种体积 v[i]、价值 c[i]，每种可以选任意个；
//   有 m 次查询，每次给出体积要求 jobv，要求体积和严格等于 jobv，
//   返回能得到的最大价值和；凑不满则返回 -1。
//   1 <= n <= 50，1 <= m <= 10^5，1 <= v[i] <= 10^5，1 <= c[i] <= 10^6，
//   10^11 <= jobv <= 10^12。
// 题目链接：https://www.luogu.com.cn/problem/P9140
// 原文件  ：src/class143/Code05_Knapsack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Knapsack.cpp -o Code05
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Knapsack {

	static const int MAXN = 100001;

	inline static long long inf = LLONG_MIN;

	inline static int v[MAXN];

	inline static int c[MAXN];

	// dp[i] : 总体积为某数，先尽可能用基准物品填入，剩余的体积为i
	// 可以去掉若干基准物品，加入若干其他物品，最终凑齐总体积
	// 能获得的最大补偿是多少
	inline static long long dp[MAXN];

	inline static int n, m, x, y;

	static int gcd(int a, int b) {
		return b == 0 ? a : gcd(b, a % b);
	}

	static void compute() {
		fill(dp, dp + x, inf);
		dp[0] = 0;
		for (int i = 1; i <= n; i++) {
			if (v[i] != x) {
				for (int j = 0, d = gcd(v[i], x); j < d; j++) {
					for (int cur = j, next, circle = 0; circle < 2; circle += cur == j ? 1 : 0) {
						next = (cur + v[i]) % x;
						if (dp[cur] != inf) {
							dp[next] = max(dp[next],
									dp[cur] - (long long) ((cur + v[i]) / x) * y + c[i]);
						}
						cur = next;
					}
				}
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code05_Knapsack::n >> Code05_Knapsack::m;
	double best = 0, ratio;
	for (int i = 1; i <= Code05_Knapsack::n; i++) {
		cin >> Code05_Knapsack::v[i] >> Code05_Knapsack::c[i];
		ratio = (double) Code05_Knapsack::c[i] / Code05_Knapsack::v[i];
		if (ratio > best) {
			best = ratio;
			Code05_Knapsack::x = Code05_Knapsack::v[i];
			Code05_Knapsack::y = Code05_Knapsack::c[i];
		}
	}
	Code05_Knapsack::compute();
	long long jobv;
	for (int i = 1, v; i <= Code05_Knapsack::m; i++) {
		cin >> jobv;
		v = (int) (jobv % Code05_Knapsack::x);
		if (Code05_Knapsack::dp[v] == Code05_Knapsack::inf) {
			cout << "-1\n";
		} else {
			cout << jobv / Code05_Knapsack::x * Code05_Knapsack::y + Code05_Knapsack::dp[v]
					<< "\n";
		}
	}
	return 0;
}
#endif