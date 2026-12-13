// ============================================================
// 第 109 集【扩展】树状数组相关题目  ·  Code03_NumberOfLIS
// 题目：最长递增子序列的个数（LeetCode 673）
//   给定未排序整数数组 nums，返回最长递增子序列的个数。
//   用树状数组（维护"长度 + 计数"的二元信息）做到 O(n logn)。
// 题目链接：https://leetcode.cn/problems/number-of-longest-increasing-subsequence/
// 原文件  ：src/class109/Code03_NumberOfLIS.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_NumberOfLIS.cpp -o Code03
// 注意    ：LeetCode 模式，提交时把类名改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长递增子序列的个数
// 给定一个未排序的整数数组nums，返回最长递增子序列的个数
// 测试链接 : https://leetcode.cn/problems/number-of-longest-increasing-subsequence/
// 本题在讲解072，最长递增子序列问题与扩展，就做出过预告
// 具体可以看讲解072视频最后的部分
// 用树状数组实现时间复杂度O(n * logn)

struct Code03_NumberOfLIS {
public:
	static const int MAXN = 2001;

	inline static int sortArr[MAXN];   // 原 Java 里叫 sort，避开 std::sort

	// 维护信息 : 以数值i结尾的最长递增子序列，长度是多少
	// 维护的信息以树状数组组织
	inline static int treeMaxLen[MAXN];

	// 维护信息 : 以数值i结尾的最长递增子序列，个数是多少
	// 维护的信息以树状数组组织
	inline static int treeMaxLenCnt[MAXN];

	inline static int m;

	static int lowbit(int i) {
		return i & -i;
	}

	// 查询结尾数值<=i的最长递增子序列的长度，赋值给maxLen
	// 查询结尾数值<=i的最长递增子序列的个数，赋值给maxLenCnt
	inline static int maxLen, maxLenCnt;

	static void query(int i) {
		maxLen = maxLenCnt = 0;
		while (i > 0) {
			if (maxLen == treeMaxLen[i]) {
				maxLenCnt += treeMaxLenCnt[i];
			} else if (maxLen < treeMaxLen[i]) {
				maxLen = treeMaxLen[i];
				maxLenCnt = treeMaxLenCnt[i];
			}
			i -= lowbit(i);
		}
	}

	// 以数值i结尾的最长递增子序列，长度达到了len，个数增加了cnt
	// 更新树状数组
	static void add(int i, int len, int cnt) {
		while (i <= m) {
			if (treeMaxLen[i] == len) {
				treeMaxLenCnt[i] += cnt;
			} else if (treeMaxLen[i] < len) {
				treeMaxLen[i] = len;
				treeMaxLenCnt[i] = cnt;
			}
			i += lowbit(i);
		}
	}

	static int findNumberOfLIS(vector<int>& nums) {
		int n = (int) nums.size();
		for (int i = 1; i <= n; i++) {
			sortArr[i] = nums[i - 1];
		}
		sort(sortArr + 1, sortArr + n + 1);
		m = 1;
		for (int i = 2; i <= n; i++) {
			if (sortArr[m] != sortArr[i]) {
				sortArr[++m] = sortArr[i];
			}
		}
		// Java 的 Arrays.fill(treeMaxLen, 1, m + 1, 0)
		fill(treeMaxLen + 1, treeMaxLen + m + 1, 0);
		fill(treeMaxLenCnt + 1, treeMaxLenCnt + m + 1, 0);
		int i;
		for (int num : nums) {
			i = rank(num);
			query(i - 1);
			if (maxLen == 0) {
				// 如果查出数值<=i-1结尾的最长递增子序列长度为0
				// 那么说明，以值i结尾的最长递增子序列长度就是1，计数增加1
				add(i, 1, 1);
			} else {
				// 如果查出数值<=i-1结尾的最长递增子序列长度为maxLen != 0
				// 那么说明，以值i结尾的最长递增子序列长度就是maxLen + 1，计数增加maxLenCnt
				add(i, maxLen + 1, maxLenCnt);
			}
		}
		query(m);
		return maxLenCnt;
	}

	static int rank(int v) {
		int ans = 0;
		int l = 1, r = m, mid;
		while (l <= r) {
			mid = (l + r) / 2;
			if (sortArr[mid] >= v) {
				ans = mid;
				r = mid - 1;
			} else {
				l = mid + 1;
			}
		}
		return ans;
	}

};

#ifndef NO_MAIN
// 手测用：第一行 n，第二行 n 个数，输出最长递增子序列的个数。
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) {
		return 0;
	}
	vector<int> nums(n);
	for (int i = 0; i < n; i++) {
		cin >> nums[i];
	}
	cout << Code03_NumberOfLIS::findNumberOfLIS(nums) << '\n';
	return 0;
}
#endif