// ============================================================
// 第 111 集【扩展】线段树专题2-线段树的离散化、二分搜索、特别修改  ·  Code03_SquareRoot
// 题目：范围上开平方并求累加和（洛谷 P4145 上帝造题的七分钟 2 / 花神游历各国）
//   长度 n 的数组 arr，两种操作：
//   0 l r：把 arr[l..r] 每个数开平方并向下取整；1 l r：查询 arr[l..r] 的累加和
//   共 m 次操作，数据里可能出现 l > r，遇到就交换
// 题目链接：https://www.luogu.com.cn/problem/P4145
// 原文件  ：src/class111/Code03_SquareRoot.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SquareRoot.cpp -o Code03
// 说明    ：ACM 模式，提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_SquareRoot {

	static const int MAXN = 100001;

	inline static long long arr[MAXN];

	inline static long long sum[MAXN << 2];

	inline static long long max[MAXN << 2];

	static void up(int i) {
		sum[i] = sum[i << 1] + sum[i << 1 | 1];
		max[i] = std::max(max[i << 1], max[i << 1 | 1]);
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = arr[l];
			max[i] = arr[l];
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
	}

	// sqrt方法是最核心的
	// 注意和常规线段树不一样，这里没有懒更新，也就不需要有down方法
	// 只有根据范围最大值信息的剪枝
	// 时间复杂度的分析就是课上讲的势能分析
	// 不用纠结单次调用的复杂度
	// 哪怕调用再多次sqrt方法，总的时间复杂度也就是O(n * 6 * logn)
	static void sqrt(int jobl, int jobr, int l, int r, int i) {
		if (l == r) {
			long long sqrt = (long long) std::sqrt((double) max[i]);
			sum[i] = sqrt;
			max[i] = sqrt;
		} else {
			int mid = (l + r) >> 1;
			if (jobl <= mid && max[i << 1] > 1) {
				sqrt(jobl, jobr, l, mid, i << 1);
			}
			if (jobr > mid && max[i << 1 | 1] > 1) {
				sqrt(jobl, jobr, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	// 没有懒更新
	// 不需要调用down方法
	static long long query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		}
		int mid = (l + r) >> 1;
		long long ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	for (int i = 1; i <= n; i++) {
		cin >> Code03_SquareRoot::arr[i];
	}
	Code03_SquareRoot::build(1, n, 1);
	int m;
	cin >> m;
	for (int i = 1, op, jobl, jobr, tmp; i <= m; i++) {
		cin >> op >> jobl >> jobr;
		if (jobl > jobr) {
			tmp = jobl;
			jobl = jobr;
			jobr = tmp;
		}
		if (op == 0) {
			Code03_SquareRoot::sqrt(jobl, jobr, 1, n, 1);
		} else {
			cout << Code03_SquareRoot::query(jobl, jobr, 1, n, 1) << '\n';
		}
	}
	cout.flush();
	return 0;
}
#endif