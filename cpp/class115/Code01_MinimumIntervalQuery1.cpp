// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目  ·  Code01_MinimumIntervalQuery1
// 题目：包含每个查询的最小区间
//   intervals[i] = [l, r] 表示区间 [l, r]，长度 r-l+1；queries[i] 是查询位置，
//   求包含该位置的所有区间里的最小长度，不存在则 -1。
// 题目链接：https://leetcode.cn/problems/minimum-interval-to-include-each-query/
// 原文件  ：src/class115/Code01_MinimumIntervalQuery1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimumIntervalQuery1.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           本题是「扫描线 + 堆 + 延迟删除」，还没用到线段树。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MinimumIntervalQuery1 {

	// 堆结构是现成结构
	// 原 Java 直接原地排 intervals（只换行引用，不动行内元素）；
	// C++ 这里按值传入再排序，答案完全一致，同时不污染调用方的数组。
	static vector<int> minInterval(vector<vector<int>> intervals, vector<int> queries) {
		int n = (int) intervals.size();
		int m = (int) queries.size();
		sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
			return a[0] < b[0];
		});
		vector<vector<int>> ques(m, vector<int>(2));
		for (int i = 0; i < m; i++) {
			ques[i][0] = queries[i];
			ques[i][1] = i;
		}
		sort(ques.begin(), ques.end(), [](const vector<int>& a, const vector<int>& b) {
			return a[0] < b[0];
		});
		// 0 : 长度
		// 1 : 影响到的位置
		priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;
		vector<int> ans(m);
		for (int i = 0, j = 0; i < m; i++) {
			for (; j < n && intervals[j][0] <= ques[i][0]; j++) {
				heap.push({intervals[j][1] - intervals[j][0] + 1, intervals[j][1]});
			}
			while (!heap.empty() && heap.top().second < ques[i][0]) {
				heap.pop();
			}
			if (!heap.empty()) {
				ans[ques[i][1]] = heap.top().first;
			} else {
				ans[ques[i][1]] = -1;
			}
		}
		return ans;
	}

};