// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  Code05_TheBakery
// 题目：划分k段的最大得分（CF833B The Bakery）
//   长度为 n 的数组，最多分成 k 段不重合子数组，每段分值为段内不同数字的个数，
//   返回能获得的最大总分值。
// 题目链接：https://www.luogu.com.cn/problem/CF833B
// 题目链接：https://codeforces.com/problemset/problem/833/B
// 原文件  ：src/class131/Code05_TheBakery.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_TheBakery.cpp -o Code05
// 提交洛谷/Codeforces 时把结构体名改成 Main，可以通过所有用例
// 数据范围：1 <= n <= 35000，1 <= k <= 50，k <= n，1 <= arr[i] <= n
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_TheBakery {

	static const int MAXN = 35001;

	inline static int n, k;

	inline static int arr[MAXN];

	inline static int dp[MAXN];

	inline static int pre[MAXN];

	// C++ 移植说明：成员数组叫 max，会遮蔽 std::max，函数体里一律写 std::max
	inline static int max[MAXN << 2];

	// C++ 移植说明：原 Java 的懒更新数组叫 add，和同名的 add(...) 区间加方法
	// 在 Java 里可以共存（方法和变量分属不同命名空间），C++ 的类作用域不允许同名，
	// 所以把懒更新数组改名为 addTag，方法名 add 保留。
	inline static int addTag[MAXN << 2];

	// 注意本题的线段树范围不是1~n，而是0~n
	// 因为线段树需要维护0号~n号指标
	static int compute() {
		std::fill(dp + 1, dp + n + 1, 0);
		for (int t = 1; t <= k; t++) {
			build(0, n, 1);
			std::fill(pre + 1, pre + n + 1, 0);
			for (int i = 1; i <= n; i++) {
				add(pre[arr[i]], i - 1, 1, 0, n, 1);
				if (i >= t) {
					dp[i] = query(0, i - 1, 0, n, 1);
				}
				pre[arr[i]] = i;
			}
		}
		return dp[n];
	}

	// 下面所有方法都是线段树维护最大值的模版，没有任何修改
	static void up(int i) {
		max[i] = std::max(max[i << 1], max[i << 1 | 1]);
	}

	static void down(int i) {
		if (addTag[i] != 0) {
			lazy(i << 1, addTag[i]);
			lazy(i << 1 | 1, addTag[i]);
			addTag[i] = 0;
		}
	}

	static void lazy(int i, int v) {
		max[i] += v;
		addTag[i] += v;
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			// 用dp[0..n]来build线段树
			max[i] = dp[l];
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		addTag[i] = 0;
	}

	static void add(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv);
		} else {
			down(i);
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static int query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return max[i];
		}
		down(i);
		int mid = (l + r) >> 1;
		int ans = INT_MIN;
		if (jobl <= mid) {
			ans = std::max(ans, query(jobl, jobr, l, mid, i << 1));
		}
		if (jobr > mid) {
			ans = std::max(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
		}
		return ans;
	}
};

#ifndef NO_MAIN
// 原 Java 的 main，输入输出格式完全保持一致
int main() {
	using S = Code05_TheBakery;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> S::n >> S::k)) return 0;
	for (int i = 1; i <= S::n; i++) {
		cin >> S::arr[i];
	}
	cout << S::compute() << "\n";
	return 0;
}
#endif