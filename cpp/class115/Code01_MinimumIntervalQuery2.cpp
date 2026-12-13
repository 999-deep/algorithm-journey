// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目  ·  Code01_MinimumIntervalQuery2
// 题目：包含每个查询的最小区间
//   intervals[i] = [l, r] 表示区间 [l, r]，长度 r-l+1；queries[i] 是查询位置，
//   求包含该位置的所有区间里的最小长度，不存在则 -1。
// 题目链接：https://leetcode.cn/problems/minimum-interval-to-include-each-query/
// 原文件  ：src/class115/Code01_MinimumIntervalQuery2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimumIntervalQuery2.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           与 Code01_MinimumIntervalQuery1 的算法完全一样，唯一区别是
//           「堆结构由自己实现」（手写数组堆），对应原 java 的两个版本。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MinimumIntervalQuery2 {

	// 堆结构由自己实现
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
		heapSize = 0;
		vector<int> ans(m);
		for (int i = 0, j = 0; i < m; i++) {
			for (; j < n && intervals[j][0] <= ques[i][0]; j++) {
				push(intervals[j][1] - intervals[j][0] + 1, intervals[j][1]);
			}
			while (!isEmpty() && peekEnd() < ques[i][0]) {
				poll();
			}
			if (!isEmpty()) {
				ans[ques[i][1]] = peekLength();
			} else {
				ans[ques[i][1]] = -1;
			}
		}
		return ans;
	}

	static const int MAXN = 100001;

	inline static int heap[MAXN][2];

	inline static int heapSize;

	static bool isEmpty() {
		return heapSize == 0;
	}

	static int peekLength() {
		return heap[0][0];
	}

	static int peekEnd() {
		return heap[0][1];
	}

	static void push(int h, int e) {
		heap[heapSize][0] = h;
		heap[heapSize][1] = e;
		heapInsert(heapSize++);
	}

	static void poll() {
		swap(0, --heapSize);
		heapify(0);
	}

	static void heapInsert(int i) {
		while (heap[i][0] < heap[(i - 1) / 2][0]) {
			swap(i, (i - 1) / 2);
			i = (i - 1) / 2;
		}
	}

	static void heapify(int i) {
		int l = i * 2 + 1;
		while (l < heapSize) {
			int best = l + 1 < heapSize && heap[l + 1][0] < heap[l][0] ? l + 1 : l;
			best = heap[best][0] < heap[i][0] ? best : i;
			if (best == i) {
				break;
			}
			swap(best, i);
			i = best;
			l = i * 2 + 1;
		}
	}

	// 原 Java 交换的是 int[] 的行引用；C++ 里堆是按值存的二维数组，
	// 逐字段交换等价于交换两行内容，语义一致。
	static void swap(int i, int j) {
		int a0 = heap[i][0], a1 = heap[i][1];
		heap[i][0] = heap[j][0];
		heap[i][1] = heap[j][1];
		heap[j][0] = a0;
		heap[j][1] = a1;
	}

};