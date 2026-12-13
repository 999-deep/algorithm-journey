// ============================================================
// 第 111 集【扩展】线段树专题2-线段树的离散化、二分搜索、特别修改  ·  Code02_VasesAndFlowers
// 题目：瓶子里的花朵
//   n 个瓶子编号 0~n-1，初始全空，每瓶最多一朵花，两种操作：
//   1 from flower：从 from 开始依次插花，有花的瓶子跳过，花用不完就丢弃，
//                  返回本次插入的首个空瓶位置和最后一个空瓶位置；一个空瓶都没有则打印 "Can not put any one."
//   2 left right：把 left~right 的瓶子清空，返回清掉的花的数量
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=4614
// 原文件  ：src/class111/Code02_VasesAndFlowers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_VasesAndFlowers.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_VasesAndFlowers {

	static const int MAXN = 50001;

	// 区间上有花的瓶子数量
	inline static int sum[MAXN << 2];

	// 区间统一赋值的懒信息（0 清空 / 1 插满）
	inline static int change[MAXN << 2];

	// 原 Java 字段名 update，与方法 update 重名；C++ 不允许同名的数据成员和成员函数，
	// 故改名为 updateFlag，语义不变。
	inline static bool updateFlag[MAXN << 2];

	inline static int n;

	static void up(int i) {
		sum[i] = sum[i << 1] + sum[i << 1 | 1];
	}

	static void down(int i, int ln, int rn) {
		if (updateFlag[i]) {
			lazy(i << 1, change[i], ln);
			lazy(i << 1 | 1, change[i], rn);
			updateFlag[i] = false;
		}
	}

	static void lazy(int i, int v, int n) {
		sum[i] = v * n;
		change[i] = v;
		updateFlag[i] = true;
	}

	static void build(int l, int r, int i) {
		if (l < r) {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
		}
		sum[i] = 0;
		updateFlag[i] = false;
	}

	static void update(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv, r - l + 1);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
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
			return sum[i];
		}
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		int ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

	static array<int, 2> insert(int from, int flowers) {
		// 题目给的位置从0开始
		// 线段树下标从1开始
		from++;
		int start, end;
		int zeros = n - from + 1 - query(from, n, 1, n, 1);
		if (zeros == 0) {
			start = 0;
			end = 0;
		} else {
			start = findZero(from, 1);
			end = findZero(from, min(zeros, flowers));
			update(start, end, 1, 1, n, 1);
		}
		// 题目需要从0开始的下标
		start--;
		end--;
		return array<int, 2>{start, end};
	}

	// s~n范围上
	// 返回第k个0的位置
	static int findZero(int s, int k) {
		int l = s, r = n, mid;
		int ans = 0;
		while (l <= r) {
			mid = (l + r) >> 1;
			if (mid - s + 1 - query(s, mid, 1, n, 1) >= k) {
				ans = mid;
				r = mid - 1;
			} else {
				l = mid + 1;
			}
		}
		return ans;
	}

	// 注意题目给的下标从0开始
	// 线段树下标从1开始
	static int clear(int left, int right) {
		left++;
		right++;
		int ans = query(left, right, 1, n, 1);
		update(left, right, 0, 1, n, 1);
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	if (!(cin >> t)) return 0;
	for (int i = 1; i <= t; i++) {
		cin >> Code02_VasesAndFlowers::n;
		int m;
		cin >> m;
		Code02_VasesAndFlowers::build(1, Code02_VasesAndFlowers::n, 1);
		for (int j = 1; j <= m; j++) {
			int op;
			cin >> op;
			if (op == 1) {
				int from, flowers;
				cin >> from >> flowers;
				array<int, 2> ans = Code02_VasesAndFlowers::insert(from, flowers);
				if (ans[0] == -1) {
					cout << "Can not put any one." << '\n';
				} else {
					cout << ans[0] << ' ' << ans[1] << '\n';
				}
			} else {
				int left, right;
				cin >> left >> right;
				cout << Code02_VasesAndFlowers::clear(left, right) << '\n';
			}
		}
		cout << '\n';
	}
	cout.flush();
	return 0;
}
#endif
