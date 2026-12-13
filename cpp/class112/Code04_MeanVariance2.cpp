// ============================================================
// 第 112 集【扩展】线段树专题3-线段树维护更多类型的信息  ·  Code04_MeanVariance2
// 题目：平均数和方差（洛谷 P1471）—— C++ 版实现
//   与 Code04_MeanVariance1 逻辑完全相同，只是语言换成 C++，可全通过洛谷。
// 题目链接：https://www.luogu.com.cn/problem/P1471
// 原文件  ：src/class112/Code04_MeanVariance2.java
//        （原文件整段是被注释掉的 C++ 代码，本文件把它还原成可编译的 struct 形式）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MeanVariance2.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 平均数和方差
// 给定一个长度为n的数组arr，操作分为三种类型，一共调用m次
// 操作 1 l r : arr数组中[l, r]范围上每个数字加上k，k为double类型
// 操作 2 l r : 查询arr数组中[l, r]范围上所有数字的平均数，返回double类型
// 操作 3 l r : 查询arr数组中[l, r]范围上所有数字的方差，返回double类型
// 测试链接 : https://www.luogu.com.cn/problem/P1471
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

struct Code04_MeanVariance2 {

	public:
	static const int MAXN = 100001;

	inline static double arr[MAXN];

	inline static double sum1[MAXN << 2];

	inline static double sum2[MAXN << 2];

	inline static double addv[MAXN << 2];

	static void up(int i) {
		sum1[i] = sum1[i << 1] + sum1[i << 1 | 1];
		sum2[i] = sum2[i << 1] + sum2[i << 1 | 1];
	}

	static void lazy(int i, double v, int n) {
		sum2[i] += sum1[i] * v * 2 + v * v * n;
		sum1[i] += v * n;
		addv[i] += v;
	}

	static void down(int i, int ln, int rn) {
		if (addv[i] != 0) {
			lazy(i << 1, addv[i], ln);
			lazy(i << 1 | 1, addv[i], rn);
			addv[i] = 0;
		}
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum1[i] = arr[l];
			sum2[i] = arr[l] * arr[l];
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		addv[i] = 0;
	}

	static void add(int jobl, int jobr, double jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv, r - l + 1);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static double query(double* sum, int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		}
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		double ans = 0;
		if (jobl <= mid) {
			ans += query(sum, jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += query(sum, jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> Code04_MeanVariance2::arr[i];
	}
	Code04_MeanVariance2::build(1, n, 1);
	for (int i = 1; i <= m; i++) {
		int op, jobl, jobr;
		cin >> op;
		if (op == 1) {
			double jobv;
			cin >> jobl >> jobr >> jobv;
			Code04_MeanVariance2::add(jobl, jobr, jobv, 1, n, 1);
		} else if (op == 2) {
			cin >> jobl >> jobr;
			double ans = Code04_MeanVariance2::query(Code04_MeanVariance2::sum1, jobl, jobr, 1, n, 1) / (jobr - jobl + 1);
			printf("%.4f\n", ans);
		} else {
			cin >> jobl >> jobr;
			double a = Code04_MeanVariance2::query(Code04_MeanVariance2::sum1, jobl, jobr, 1, n, 1);
			double b = Code04_MeanVariance2::query(Code04_MeanVariance2::sum2, jobl, jobr, 1, n, 1);
			double size = jobr - jobl + 1;
			double ans = b / size - (a / size) * (a / size);
			printf("%.4f\n", ans);
		}
	}
	return 0;
}
#endif