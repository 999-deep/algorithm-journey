// ============================================================
// 第 132 集【扩展】动态规划优化专题6-预处理数组优化  ·  Code04_PaintHouseIII
// 题目：粉刷房子III（LeetCode 1473）
//   n 个房子从左到右排列，颜色 1..c；house[i] 为 0 表示没涂色（必须涂），
//   否则已有颜色不可改；cost[i][v] 是把 i 号房涂成 v 色的花费。
//   相邻同色房子构成一个街区，要求涂完后正好 t 个街区，返回最小花费（做不到返回 -1）。
// 题目链接：https://leetcode.cn/problems/paint-house-iii/
// 原文件  ：src/class132/Code04_PaintHouseIII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PaintHouseIII.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution（只保留 minCost4，接口参数名对应
//   houses / cost / m / n / target）。本文件是本地版，保留四个方法做对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_PaintHouseIII {

	static const int NA = INT_MAX;
	static const int MAXN = 101;
	static const int MAXT = 101;
	static const int MAXC = 21;

	inline static int house[MAXN];
	inline static int cost[MAXN][MAXC];

	inline static int n, t, c;

	// 原始测试页面的数据描述非常绕，一律转化成课上描述的形式
	// 房子编号从1开始，颜色编号从1开始，颜色0代表没有涂色
	// build方法就是转化逻辑
	static void build(const vector<int>& houses, const vector<vector<int>>& costs, int hsize, int csize, int tsize) {
		n = hsize;
		t = tsize;
		c = csize;
		for (int i = 1; i <= n; i++) {
			house[i] = houses[i - 1];
		}
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= c; j++) {
				cost[i][j] = costs[i - 1][j - 1];
			}
		}
	}

	// 递归 + 记忆化搜索，不优化枚举
	// 时间复杂度O(n * t * c平方)
	static int minCost1(const vector<int>& houses, const vector<vector<int>>& costs, int hsize, int csize, int tsize) {
		build(houses, costs, hsize, csize, tsize);
		t++;
		vector<vector<vector<int>>> dp(n + 1,
			vector<vector<int>>(t + 1, vector<int>(c + 1, -1)));
		int ans = f1(n, t, 0, dp);
		return ans == NA ? -1 : ans;
	}

	// 1...i范围的房子去确定颜色，i+1号房子的颜色已经涂成了v
	// 1...i+1范围的房子必须凑齐j个街区，返回最少的花费
	// 如果做不到返回NA
	static int f1(int i, int j, int v, vector<vector<vector<int>>>& dp) {
		if (j == 0) {
			return NA;
		}
		if (i == 0) {
			return j == 1 ? 0 : NA;
		}
		if (dp[i][j][v] != -1) {
			return dp[i][j][v];
		}
		int ans = NA;
		if (house[i] != 0) {
			if (house[i] == v) {
				ans = f1(i - 1, j, house[i], dp);
			} else {
				ans = f1(i - 1, j - 1, house[i], dp);
			}
		} else {
			for (int color = 1, next; color <= c; color++) {
				if (color == v) {
					next = f1(i - 1, j, color, dp);
				} else {
					next = f1(i - 1, j - 1, color, dp);
				}
				if (next != NA) {
					ans = std::min(ans, next + cost[i][color]);
				}
			}
		}
		dp[i][j][v] = ans;
		return ans;
	}

	// 严格位置依赖的动态规划，不优化枚举
	// 时间复杂度O(n * t * c平方)
	static int minCost2(const vector<int>& houses, const vector<vector<int>>& costs, int hsize, int csize, int tsize) {
		build(houses, costs, hsize, csize, tsize);
		t++;
		vector<vector<vector<int>>> dp(n + 1,
			vector<vector<int>>(t + 1, vector<int>(c + 1, 0)));
		for (int i = 0; i <= n; i++) {
			for (int v = 0; v <= c; v++) {
				dp[i][0][v] = NA;
			}
		}
		for (int j = 1; j <= t; j++) {
			for (int v = 0; v <= c; v++) {
				dp[0][j][v] = j == 1 ? 0 : NA;
			}
		}
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= t; j++) {
				for (int v = 0; v <= c; v++) {
					int ans = NA;
					if (house[i] != 0) {
						if (house[i] == v) {
							ans = dp[i - 1][j][house[i]];
						} else {
							ans = dp[i - 1][j - 1][house[i]];
						}
					} else {
						for (int color = 1, next; color <= c; color++) {
							if (color == v) {
								next = dp[i - 1][j][color];
							} else {
								next = dp[i - 1][j - 1][color];
							}
							if (next != NA) {
								ans = std::min(ans, next + cost[i][color]);
							}
						}
					}
					dp[i][j][v] = ans;
				}
			}
		}
		int ans = dp[n][t][0];
		return ans == NA ? -1 : ans;
	}

	// 空间压缩版本，不优化枚举
	// 时间复杂度O(n * t * c平方)
	static int minCost3(const vector<int>& houses, const vector<vector<int>>& costs, int hsize, int csize, int tsize) {
		build(houses, costs, hsize, csize, tsize);
		t++;
		vector<vector<int>> memo(t + 1, vector<int>(c + 1));
		vector<vector<int>> dp(t + 1, vector<int>(c + 1));
		// 因为此时只有memo、dp两份空间
		// 所以让memo[0][v] = dp[0][v] = NA
		// 这样一来，在滚动更新时，不管i是多少，只要j==0，那么结果都是NA
		for (int v = 0; v <= c; v++) {
			memo[0][v] = dp[0][v] = NA;
		}
		// i == 0时，结果填入memo表
		for (int j = 1; j <= t; j++) {
			for (int v = 0; v <= c; v++) {
				memo[j][v] = j == 1 ? 0 : NA;
			}
		}
		// 滚动更新
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= t; j++) {
				for (int v = 0; v <= c; v++) {
					int ans = NA;
					if (house[i] != 0) {
						if (house[i] == v) {
							ans = memo[j][house[i]];
						} else {
							ans = memo[j - 1][house[i]];
						}
					} else {
						for (int color = 1, next; color <= c; color++) {
							if (color == v) {
								next = memo[j][color];
							} else {
								next = memo[j - 1][color];
							}
							if (next != NA) {
								ans = std::min(ans, next + cost[i][color]);
							}
						}
					}
					dp[j][v] = ans;
				}
			}
			swap(memo, dp);
		}
		int ans = memo[t][0];
		return ans == NA ? -1 : ans;
	}

	// 最优解
	// 优化枚举 + 空间压缩
	// 时间复杂度O(n * t * c)
	static int minCost4(const vector<int>& houses, const vector<vector<int>>& costs, int hsize, int csize, int tsize) {
		build(houses, costs, hsize, csize, tsize);
		t++;
		vector<vector<int>> memo(t + 1, vector<int>(c + 1));
		vector<vector<int>> dp(t + 1, vector<int>(c + 1));
		for (int v = 0; v <= c; v++) {
			memo[0][v] = dp[0][v] = NA;
		}
		for (int j = 1; j <= t; j++) {
			for (int v = 0; v <= c; v++) {
				memo[j][v] = j == 1 ? 0 : NA;
			}
		}
		// pre[s] : dp[i-1][j][1...s] + cost[i][1...s]中的最小值
		// suf[s] : dp[i-1][j][s...c] + cost[i][s...c]中的最小值
		vector<int> pre(c + 2);
		vector<int> suf(c + 2);
		pre[0] = suf[c + 1] = NA;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= t; j++) {
				// 预处理结构优化前缀枚举
				for (int v = 1; v <= c; v++) {
					pre[v] = pre[v - 1];
					if (memo[j - 1][v] != NA) {
						pre[v] = std::min(pre[v], memo[j - 1][v] + cost[i][v]);
					}
				}
				// 预处理结构优化后缀枚举
				for (int v = c; v >= 1; v--) {
					suf[v] = suf[v + 1];
					if (memo[j - 1][v] != NA) {
						suf[v] = std::min(suf[v], memo[j - 1][v] + cost[i][v]);
					}
				}
				// 填写dp表
				for (int v = 0; v <= c; v++) {
					int ans = NA;
					if (house[i] != 0) {
						if (house[i] == v) {
							ans = memo[j][house[i]];
						} else {
							ans = memo[j - 1][house[i]];
						}
					} else {
						if (v == 0) {
							ans = suf[1];
						} else {
							ans = std::min(pre[v - 1], suf[v + 1]);
							if (memo[j][v] != NA) {
								ans = std::min(ans, memo[j][v] + cost[i][v]);
							}
						}
					}
					dp[j][v] = ans;
				}
			}
			swap(memo, dp);
		}
		int ans = memo[t][0];
		return ans == NA ? -1 : ans;
	}
};

#ifndef NO_MAIN
// 本地测试入口：读 n c t、n 个 house、n*c 个 cost，四个方法各跑一遍输出
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int hsize, csize, tsize;
	if (!(cin >> hsize >> csize >> tsize)) {
		return 0;
	}
	vector<int> houses(hsize);
	for (int i = 0; i < hsize; i++) {
		cin >> houses[i];
	}
	vector<vector<int>> costs(hsize, vector<int>(csize));
	for (int i = 0; i < hsize; i++) {
		for (int j = 0; j < csize; j++) {
			cin >> costs[i][j];
		}
	}
	cout << Code04_PaintHouseIII::minCost1(houses, costs, hsize, csize, tsize) << " "
		 << Code04_PaintHouseIII::minCost2(houses, costs, hsize, csize, tsize) << " "
		 << Code04_PaintHouseIII::minCost3(houses, costs, hsize, csize, tsize) << " "
		 << Code04_PaintHouseIII::minCost4(houses, costs, hsize, csize, tsize) << "\n";
	return 0;
}
#endif