// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  Code04_LongestIdealString
// 题目：最长理想子序列
//   s 只由小写字母组成，若子序列中任意相邻两字符在字母表中位次差的绝对值 <= k，
//   该子序列就是理想的。返回最长理想子序列的长度。
// 题目链接：https://leetcode.cn/problems/longest-ideal-subsequence/
// 原文件  ：src/class131/Code04_LongestIdealString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LongestIdealString.cpp -o Code04
// 提交 LeetCode 时把结构体名改成 Solution（方法名 longestIdealString 不变）
// 数据范围：1 <= n <= 10^5，0 <= k <= 25，s 只由小写字母组成
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_LongestIdealString {

	// 数据量太小，线段树的优势不明显
	// 时间复杂度O(n * log e)，n为字符串长度，e为字符集大小
	// C++ 移植说明：原 Java 的静态数组叫 max，和同名的 max(...) 查询函数在 Java 里
	// 可以共存（方法和变量分属不同命名空间），C++ 的类作用域不允许同名，
	// 所以把数组改名为 mx，查询函数名 max 保留。
	static int longestIdealString(const string& s, int k) {
		std::fill(mx, mx + ((n + 1) << 2), 0);
		int v, p;
		int ans = 0;
		for (char cha : s) {
			v = cha - 'a' + 1;
			p = max(std::max(v - k, 1), std::min(v + k, n), 1, n, 1);
			ans = std::max(ans, p + 1);
			update(v, p + 1, 1, n, 1);
		}
		return ans;
	}

	static const int n = 26;

	inline static int mx[(n + 1) << 2];

	static void up(int i) {
		mx[i] = std::max(mx[i << 1], mx[i << 1 | 1]);
	}

	// 只有单点更新不需要定义down方法
	// 因为单点更新的任务一定会从线段树头节点直插到某个叶节点
	// 根本没有懒更新这回事
	static void update(int jobi, int jobv, int l, int r, int i) {
		if (l == r && jobi == l) {
			mx[i] = jobv;
		} else {
			int m = (l + r) >> 1;
			if (jobi <= m) {
				update(jobi, jobv, l, m, i << 1);
			} else {
				update(jobi, jobv, m + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static int max(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return mx[i];
		}
		int m = (l + r) >> 1;
		int ans = 0;
		if (jobl <= m) {
			ans = std::max(ans, max(jobl, jobr, l, m, i << 1));
		}
		if (jobr > m) {
			ans = std::max(ans, max(jobl, jobr, m + 1, r, i << 1 | 1));
		}
		return ans;
	}
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main；这里给一个手工读入的测试入口
// 输入：s，然后 k
int main() {
	string s;
	int k;
	if (!(cin >> s)) return 0;
	cin >> k;
	cout << Code04_LongestIdealString::longestIdealString(s, k) << "\n";
	return 0;
}
#endif