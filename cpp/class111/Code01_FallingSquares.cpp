// ============================================================
// 第 111 集【扩展】线段树专题2-线段树的离散化、二分搜索、特别修改  ·  Code01_FallingSquares
// 题目：掉落的方块
//   二维平面，x 轴是最底边界；pos[i] = [lefti, leni] 表示边长 leni 的正方形左边缘在 x = lefti
//   方块依次从无穷高处垂直掉落，碰到已有方块的顶边或 x 轴就停住；只是擦过左右侧边不会停
//   返回 ans[i]：第 i 块掉落后整体的最大高度
// 题目链接：https://leetcode.cn/problems/falling-squares
// 原文件  ：src/class111/Code01_FallingSquares.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_FallingSquares.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把类名 Code01_FallingSquares 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_FallingSquares {

	static const int MAXN = 2001;

	// 离散化后的坐标（下标从 1 开始）
	inline static int arr[MAXN];

	// 线段树：区间最大值
	inline static int max[MAXN << 2];

	// 区间统一赋值的懒信息
	inline static int change[MAXN << 2];

	// 原 Java 里这个字段叫 update，和方法 update 重名。
	// Java 允许字段与方法同名，C++ 同一个类里数据成员和成员函数不能重名，
	// 所以这里把「有没有懒赋值」这个布尔数组改名成 updateFlag，语义完全不变。
	inline static bool updateFlag[MAXN << 2];

	// 把所有方块的左右边界收集起来排序、去重
	static int collect(vector<vector<int>>& poss) {
		int size = 1;
		for (vector<int>& pos : poss) {
			arr[size++] = pos[0];
			arr[size++] = pos[0] + pos[1] - 1;
		}
		sort(arr + 1, arr + size);
		int n = 1;
		for (int i = 2; i < size; i++) {
			if (arr[n] != arr[i]) {
				arr[++n] = arr[i];
			}
		}
		return n;
	}

	// 第一个 >= v 的位置（离散化后的下标）
	static int rank(int n, int v) {
		int ans = 0;
		int l = 1, r = n, m;
		while (l <= r) {
			m = (l + r) >> 1;
			if (arr[m] >= v) {
				ans = m;
				r = m - 1;
			} else {
				l = m + 1;
			}
		}
		return ans;
	}

	static void up(int i) {
		max[i] = std::max(max[i << 1], max[i << 1 | 1]);
	}

	static void down(int i) {
		if (updateFlag[i]) {
			lazy(i << 1, change[i]);
			lazy(i << 1 | 1, change[i]);
			updateFlag[i] = false;
		}
	}

	static void lazy(int i, int v) {
		updateFlag[i] = true;
		change[i] = v;
		max[i] = v;
	}

	static void build(int l, int r, int i) {
		if (l < r) {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
		}
		max[i] = 0;
		change[i] = 0;
		updateFlag[i] = false;
	}

	static void update(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv);
		} else {
			int mid = (l + r) >> 1;
			down(i);
			if (jobl <= mid) {
				update(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static int query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return max[i];
		}
		int mid = (l + r) >> 1;
		down(i);
		int ans = INT_MIN;
		if (jobl <= mid) {
			ans = std::max(ans, query(jobl, jobr, l, mid, i << 1));
		}
		if (jobr > mid) {
			ans = std::max(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
		}
		return ans;
	}

	static vector<int> fallingSquares(vector<vector<int>>& pos) {
		int n = collect(pos);
		build(1, n, 1);
		vector<int> ans;
		int max = 0, l, r, h;
		for (vector<int>& square : pos) {
			l = rank(n, square[0]);
			r = rank(n, square[0] + square[1] - 1);
			h = query(l, r, 1, n, 1) + square[1];
			max = std::max(max, h);
			ans.push_back(max);
			update(l, r, h, 1, n, 1);
		}
		return ans;
	}

};

#ifndef NO_MAIN
// 手测 main：第一行 n，之后 n 行每行 left len，输出每个方块落下后的最大高度
int main() {
	int n;
	if (!(cin >> n)) return 0;
	vector<vector<int>> pos(n, vector<int>(2));
	for (int i = 0; i < n; i++) {
		cin >> pos[i][0] >> pos[i][1];
	}
	vector<int> ans = Code01_FallingSquares::fallingSquares(pos);
	for (int i = 0; i < (int) ans.size(); i++) {
		if (i) cout << ' ';
		cout << ans[i];
	}
	cout << '\n';
	return 0;
}
#endif
