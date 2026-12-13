// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  Code01_CountOfRangeSum1
// 题目：达标子数组的个数（归并分治版）
//   给定长度为 n 的数组 nums，给定 lower、upper。子数组累加和在
//   [lower, upper] 范围上就算达标，返回达标子数组的个数。
// 题目链接：https://leetcode.cn/problems/count-of-range-sum/
// 原文件  ：src/class131/Code01_CountOfRangeSum1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CountOfRangeSum1.cpp -o Code01
// 提交 LeetCode 时把结构体名改成 Solution（方法名 countRangeSum 不变）
// 数据范围：1 <= n <= 10^5，nums[i] 可能是任意整数，-10^5 <= lower <= upper <= +10^5
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CountOfRangeSum1 {

	// 归并分治的解法，理解难度稍高，需要先掌握讲解022 - 归并分治
	static int countRangeSum(vector<int>& nums, int lower, int upper) {
		int n = (int)nums.size();
		sum[0] = nums[0];
		for (int i = 1; i < n; i++) {
			sum[i] = sum[i - 1] + nums[i];
		}
		low = lower;
		up = upper;
		return f(0, n - 1);
	}

	static const int MAXN = 100001;

	inline static long long sum[MAXN];

	inline static long long help[MAXN];

	inline static int low, up;

	static int f(int l, int r) {
		if (l == r) {
			return low <= sum[l] && sum[l] <= up ? 1 : 0;
		}
		int m = (l + r) / 2;
		return f(l, m) + f(m + 1, r) + merge(l, m, r);
	}

	static int merge(int l, int m, int r) {
		// 归并分治的统计过程
		int ans = 0;
		int wl = l, wr = l;
		long long max, min;
		for (int i = m + 1; i <= r; i++) {
			max = sum[i] - low;
			min = sum[i] - up;
			// 有效窗口是[wl,wr)，左闭右开
			while (wr <= m && sum[wr] <= max) {
				wr++;
			}
			while (wl <= m && sum[wl] < min) {
				wl++;
			}
			ans += wr - wl;
		}
		// 正常排序的合并过程
		int p1 = l;
		int p2 = m + 1;
		int i = l;
		while (p1 <= m && p2 <= r) {
			help[i++] = sum[p1] <= sum[p2] ? sum[p1++] : sum[p2++];
		}
		while (p1 <= m) {
			help[i++] = sum[p1++];
		}
		while (p2 <= r) {
			help[i++] = sum[p2++];
		}
		for (i = l; i <= r; i++) {
			sum[i] = help[i];
		}
		return ans;
	}
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main；这里给一个手工读入的测试入口
// 输入：n，然后 n 个 nums[i]，最后 lower upper
int main() {
	int n;
	if (!(cin >> n)) return 0;
	vector<int> nums(n);
	for (int i = 0; i < n; i++) {
		cin >> nums[i];
	}
	int lower, upper;
	cin >> lower >> upper;
	cout << Code01_CountOfRangeSum1::countRangeSum(nums, lower, upper) << "\n";
	return 0;
}
#endif