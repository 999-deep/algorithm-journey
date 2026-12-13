// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  Code02_MaximumBalancedSubsequence
// 题目：平衡子序列的最大和
//   若 i 在 j 左边且都被选进子序列，必须有 nums[j] - nums[i] >= j - i；
//   任取两个下标都满足该条件的子序列叫平衡子序列。求所有平衡子序列的最大累加和。
// 题目链接：https://leetcode.cn/problems/maximum-balanced-subsequence-sum/
// 原文件  ：src/class131/Code02_MaximumBalancedSubsequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MaximumBalancedSubsequence.cpp -o Code02
// 提交 LeetCode 时把结构体名改成 Solution（方法名 maxBalancedSubsequenceSum 不变）
// 数据范围：1 <= n <= 10^5，-10^9 <= nums[i] <= +10^9
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MaximumBalancedSubsequence {

	// 平衡条件 nums[j] - nums[i] >= j - i 等价于 nums[j] - j >= nums[i] - i，
	// 于是把每个数换成指标 nums[i] - i，问题变成「指标不减的子序列的最大和」，
	// 用「树状数组维护前缀最大值」替代线段树即可。
	static long long maxBalancedSubsequenceSum(vector<int>& nums) {
		build(nums);
		long long pre;
		for (int i = 0, k; i < n; i++) {
			// k的含义为当前的指标是第几号指标
			k = rank(nums[i] - i);
			// dp[1号..k号指标]中的最大值是多少
			pre = max(k);
			if (pre < 0) {
				// 如果之前的最好情况是负数，那么不要之前的数了
				// 当前数字自己单独形成平衡子序列
				// 去更新dp[k号指标]，看能不能变得更大
				update(k, nums[i]);
			} else {
				// 如果之前的最好情况不是负数，那么和当前数字一起形成更大的累加和
				// 去更新dp[k号指标]，看能不能变得更大
				update(k, pre + nums[i]);
			}
		}
		// 返回dp[1号..m号指标]中的最大值
		return max(m);
	}

	static const int MAXN = 100001;

	inline static int sort[MAXN];

	inline static long long tree[MAXN];

	inline static int n, m;

	static void build(vector<int>& nums) {
		n = (int)nums.size();
		for (int i = 1, j = 0; i <= n; i++, j++) {
			sort[i] = nums[j] - j;
		}
		// C++ 移植说明：成员数组叫 sort，会遮蔽 std::sort，必须写 std::sort
		std::sort(sort + 1, sort + n + 1);
		m = 1;
		for (int i = 2; i <= n; i++) {
			if (sort[m] != sort[i]) {
				sort[++m] = sort[i];
			}
		}
		std::fill(tree + 1, tree + m + 1, LLONG_MIN);
	}

	// 当前的指标值是v，返回这是第几号指标
	static int rank(int v) {
		int left = 1, right = m, mid;
		int ans = 0;
		while (left <= right) {
			mid = (left + right) / 2;
			if (sort[mid] <= v) {
				ans = mid;
				left = mid + 1;
			} else {
				right = mid - 1;
			}
		}
		return ans;
	}

	// dp[i号指标]，当前算出的值是v
	static void update(int i, long long v) {
		while (i <= m) {
			tree[i] = std::max(tree[i], v);
			i += i & -i;
		}
	}

	// dp[1..i]，最大值多少返回
	static long long max(int i) {
		long long ans = LLONG_MIN;
		while (i > 0) {
			ans = std::max(ans, tree[i]);
			i -= i & -i;
		}
		return ans;
	}
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main；这里给一个手工读入的测试入口
// 输入：n，然后 n 个 nums[i]
int main() {
	int n;
	if (!(cin >> n)) return 0;
	vector<int> nums(n);
	for (int i = 0; i < n; i++) {
		cin >> nums[i];
	}
	cout << Code02_MaximumBalancedSubsequence::maxBalancedSubsequenceSum(nums) << "\n";
	return 0;
}
#endif