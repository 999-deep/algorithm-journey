// ============================================================
// 第 111 集【扩展】线段树专题2-线段树的离散化、二分搜索、特别修改  ·  Code04_QueryModUpdate
// 题目：包含取模操作的线段树（Codeforces 438D The Child and Sequence）
//   长度 n 的数组 arr，共 m 次操作：
//   1 l r：查询 arr[l..r] 的累加和
//   2 l r x：把 arr[l..r] 上每个数字对 x 取模
//   3 k x：把 arr[k] 设置为 x
// 题目链接：https://www.luogu.com.cn/problem/CF438D
// 题目链接：https://codeforces.com/problemset/problem/438/D
// 原文件  ：src/class111/Code04_QueryModUpdate.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_QueryModUpdate.cpp -o Code04
// 说明    ：ACM 模式，提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_QueryModUpdate {

	static const int MAXN = 100001;

	inline static int arr[MAXN];

	// 操作1得到的结果，有可能超过int范围，所以 sum 用 long long
	inline static long long sum[MAXN << 2];

	inline static int max[MAXN << 2];

	static void up(int i) {
		sum[i] = sum[i << 1] + sum[i << 1 | 1];
		max[i] = std::max(max[i << 1], max[i << 1 | 1]);
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = max[i] = arr[l];
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
	}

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

	// 取模的剪枝：区间最大值 < x 时，整个区间取模都不会变，直接返回
	static void mod(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobv > max[i]) {
			return;
		}
		if (l == r) {
			sum[i] %= jobv;
			max[i] %= jobv;
		} else {
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				mod(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				mod(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static void update(int jobi, int jobv, int l, int r, int i) {
		if (l == r) {
			sum[i] = max[i] = jobv;
		} else {
			int mid = (l + r) >> 1;
			if (jobi <= mid) {
				update(jobi, jobv, l, mid, i << 1);
			} else {
				update(jobi, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	for (int i = 1; i <= n; i++) {
		cin >> Code04_QueryModUpdate::arr[i];
	}
	Code04_QueryModUpdate::build(1, n, 1);
	for (int i = 1, op; i <= m; i++) {
		cin >> op;
		if (op == 1) {
			int jobl, jobr;
			cin >> jobl >> jobr;
			cout << Code04_QueryModUpdate::query(jobl, jobr, 1, n, 1) << '\n';
		} else if (op == 2) {
			int jobl, jobr, jobv;
			cin >> jobl >> jobr >> jobv;
			Code04_QueryModUpdate::mod(jobl, jobr, jobv, 1, n, 1);
		} else {
			int jobi, jobv;
			cin >> jobi >> jobv;
			Code04_QueryModUpdate::update(jobi, jobv, 1, n, 1);
		}
	}
	cout.flush();
	return 0;
}
#endif