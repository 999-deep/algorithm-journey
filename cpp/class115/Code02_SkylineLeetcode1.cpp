// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目  ·  Code02_SkylineLeetcode1
// 题目：天际线问题(Leetcode测试)
//   给定大楼 [left, right, height]，返回轮廓的关键点 {x, height}。
// 题目链接：https://leetcode.cn/problems/the-skyline-problem/
// 原文件  ：src/class115/Code02_SkylineLeetcode1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SkylineLeetcode1.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           做法：离散化 + 扫描线 + 大根堆 + 延迟删除。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SkylineLeetcode1 {

	// 堆结构是现成结构
	// 注意：原 Java 的 prepare 会原地把 arr 的左右边界改成排名值，
	// 相当于修改了调用方的数组；C++ 这里按值传入 arr，避免污染调用方，结果不变。
	static vector<vector<int>> getSkyline(vector<vector<int>> arr) {
		int n = (int) arr.size();
		int m = prepare(arr, n);
		// 0 : 高度
		// 1 : 影响到的位置
		priority_queue<pair<int, int>> heap;
		for (int i = 1, j = 0; i <= m; i++) {
			for (; j < n && arr[j][0] <= i; j++) {
				heap.push({arr[j][2], arr[j][1]});
			}
			while (!heap.empty() && heap.top().second < i) {
				heap.pop();
			}
			if (!heap.empty()) {
				height[i] = heap.top().first;
			}
		}
		vector<vector<int>> ans;
		for (int i = 1, pre = 0; i <= m; i++) {
			if (pre != height[i]) {
				ans.push_back({xsort[i], height[i]});
			}
			pre = height[i];
		}
		return ans;
	}

	static const int MAXN = 100001;

	inline static int xsort[MAXN];

	inline static int height[MAXN];

	// 准备工作如下
	// 1) 收集大楼左边界、右边界-1、右边界的值
	// 2) 收集的所有值排序、去重
	// 3) 大楼的左边界和右边界，修改成排名值
	// 4) 大楼根据左边界排序
	// 5) 清空height数组
	// 6) 返回离散值的个数
	static int prepare(vector<vector<int>>& arr, int n) {
		int size = 0;
		// 大楼的左边界、右边界-1、右边界，三个值都去离散化
		for (int i = 0; i < n; i++) {
			xsort[++size] = arr[i][0];
			xsort[++size] = arr[i][1] - 1;
			xsort[++size] = arr[i][1];
		}
		sort(xsort + 1, xsort + size + 1);
		// 排序之后去重，去重后的数值有m个
		int m = 1;
		for (int i = 1; i <= size; i++) {
			if (xsort[m] != xsort[i]) {
				xsort[++m] = xsort[i];
			}
		}
		// 修改大楼影响到的左右边界，都变成排名值
		for (int i = 0; i < n; i++) {
			arr[i][0] = rank(m, arr[i][0]);
			// 大楼影响到的右边界，减少1！
			// 课上重点说明的内容
			arr[i][1] = rank(m, arr[i][1] - 1);
		}
		// 所有大楼根据左边界排序
		sort(arr.begin(), arr.begin() + n, [](const vector<int>& a, const vector<int>& b) {
			return a[0] < b[0];
		});
		// 高度数组清空
		for (int i = 1; i <= m; i++) {
			height[i] = 0;
		}
		// 返回有多少个不同的离散值
		return m;
	}

	// 查询数值v的排名(离散值)
	static int rank(int n, int v) {
		int ans = 0;
		int l = 1, r = n, mid;
		while (l <= r) {
			mid = (l + r) >> 1;
			if (xsort[mid] >= v) {
				ans = mid;
				r = mid - 1;
			} else {
				l = mid + 1;
			}
		}
		return ans;
	}

};