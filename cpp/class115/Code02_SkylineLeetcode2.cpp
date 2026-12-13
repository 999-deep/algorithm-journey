// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目  ·  Code02_SkylineLeetcode2
// 题目：天际线问题(Leetcode测试)
//   给定大楼 [left, right, height]，返回轮廓的关键点 {x, height}。
// 题目链接：https://leetcode.cn/problems/the-skyline-problem/
// 原文件  ：src/class115/Code02_SkylineLeetcode2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SkylineLeetcode2.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           与 Code02_SkylineLeetcode1 算法相同，唯一区别是「堆结构由自己实现」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SkylineLeetcode2 {

	// 堆结构由自己实现
	static vector<vector<int>> getSkyline(vector<vector<int>> arr) {
		int n = (int) arr.size();
		int m = prepare(arr, n);
		heapSize = 0;
		for (int i = 1, j = 0; i <= m; i++) {
			for (; j < n && arr[j][0] <= i; j++) {
				push(arr[j][2], arr[j][1]);
			}
			while (!isEmpty() && peekEnd() < i) {
				poll();
			}
			if (!isEmpty()) {
				height[i] = peekHeight();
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

	inline static int heap[MAXN][2];

	inline static int heapSize;

	static int prepare(vector<vector<int>>& arr, int n) {
		int size = 0;
		for (int i = 0; i < n; i++) {
			xsort[++size] = arr[i][0];
			xsort[++size] = arr[i][1] - 1;
			xsort[++size] = arr[i][1];
		}
		sort(xsort + 1, xsort + size + 1);
		int m = 1;
		for (int i = 1; i <= size; i++) {
			if (xsort[m] != xsort[i]) {
				xsort[++m] = xsort[i];
			}
		}
		for (int i = 0; i < n; i++) {
			arr[i][0] = rank(m, arr[i][0]);
			arr[i][1] = rank(m, arr[i][1] - 1);
		}
		sort(arr.begin(), arr.begin() + n, [](const vector<int>& a, const vector<int>& b) {
			return a[0] < b[0];
		});
		for (int i = 1; i <= m; i++) {
			height[i] = 0;
		}
		return m;
	}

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

	static bool isEmpty() {
		return heapSize == 0;
	}

	static int peekHeight() {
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

	// 大根堆：父结点的 key 更大才能停在上面
	static void heapInsert(int i) {
		while (heap[i][0] > heap[(i - 1) / 2][0]) {
			swap(i, (i - 1) / 2);
			i = (i - 1) / 2;
		}
	}

	static void heapify(int i) {
		int l = i * 2 + 1;
		while (l < heapSize) {
			int best = l + 1 < heapSize && heap[l + 1][0] > heap[l][0] ? l + 1 : l;
			best = heap[best][0] > heap[i][0] ? best : i;
			if (best == i) {
				break;
			}
			swap(best, i);
			i = best;
			l = i * 2 + 1;
		}
	}

	static void swap(int i, int j) {
		int a0 = heap[i][0], a1 = heap[i][1];
		heap[i][0] = heap[j][0];
		heap[i][1] = heap[j][1];
		heap[j][0] = a0;
		heap[j][1] = a1;
	}

};