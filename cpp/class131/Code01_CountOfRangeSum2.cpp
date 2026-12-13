// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  Code01_CountOfRangeSum2
// 题目：达标子数组的个数（树状数组 + 离散化版）
//   给定长度为 n 的数组 nums，给定 lower、upper。子数组累加和在
//   [lower, upper] 范围上就算达标，返回达标子数组的个数。
// 题目链接：https://leetcode.cn/problems/count-of-range-sum/
// 原文件  ：src/class131/Code01_CountOfRangeSum2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CountOfRangeSum2.cpp -o Code02
// 提交 LeetCode 时把结构体名改成 Solution（方法名 countRangeSum 不变）
// 数据范围：1 <= n <= 10^5，nums[i] 可能是任意整数，-10^5 <= lower <= upper <= +10^5
// 本文件与 Code01_CountOfRangeSum1.cpp 是同一道题的两个版本：
//   版本 1 归并分治 O(n log n)，版本 2 树状数组 + 离散化 O(n log n)。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CountOfRangeSum2 {

	// 树状数组 + 离散化的解法，理解难度较低
	// C++ 移植说明：原 Java 的局部变量 sum 和静态方法 sum 同名，Java 里方法和变量
	// 分属不同命名空间所以不冲突；C++ 里局部变量会遮蔽成员函数，直接写 sum(...)
	// 会编译不过，因此把局部变量改名为 preSum，其余逻辑完全不变。
	static int countRangeSum(vector<int>& nums, int lower, int upper) {
		build(nums);
		long long preSum = 0;
		int ans = 0;
		for (int i = 0; i < n; i++) {
			preSum += nums[i];
			ans += sum(rank(preSum - lower)) - sum(rank(preSum - upper - 1));
			if (lower <= preSum && preSum <= upper) {
				ans++;
			}
			add(rank(preSum), 1);
		}
		return ans;
	}

	static const int MAXN = 100002;

	inline static int n, m;

	inline static long long sort[MAXN];

	inline static int tree[MAXN];

	static void build(vector<int>& nums) {
		// 生成前缀和数组
		n = (int)nums.size();
		for (int i = 1, j = 0; i <= n; i++, j++) {
			sort[i] = sort[i - 1] + nums[j];
		}
		// 前缀和数组排序和去重，最终有m个不同的前缀和
		// C++ 移植说明：成员数组叫 sort，会遮蔽 std::sort，所以这里必须写全名
		std::sort(sort + 1, sort + n + 1);
		m = 1;
		for (int i = 2; i <= n; i++) {
			if (sort[m] != sort[i]) {
				sort[++m] = sort[i];
			}
		}
		// 初始化树状数组，下标1~m
		std::fill(tree + 1, tree + m + 1, 0);
	}

	// 返回 <=v 并且尽量大的前缀和是第几号前缀和
	static int rank(long long v) {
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

	// 树状数组模版代码，没有任何修改
	// i号前缀和，个数增加c个
	static void add(int i, int c) {
		while (i <= m) {
			tree[i] += c;
			i += i & -i;
		}
	}

	// 树状数组模版代码，没有任何修改
	// 查询1~i号前缀和一共有几个
	static int sum(int i) {
		int ans = 0;
		while (i > 0) {
			ans += tree[i];
			i -= i & -i;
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
	cout << Code01_CountOfRangeSum2::countRangeSum(nums, lower, upper) << "\n";
	return 0;
}
#endif