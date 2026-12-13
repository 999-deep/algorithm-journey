// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code04_TagPermanentization2
// 题目：标记永久化，范围增加 + 查询累加和（洛谷 P3372 线段树模版1），C++ 版写法
//   长度为 n 的数组 arr，下标 1~n，m 条操作：
//   1 x y k : 将区间 [x, y] 每个数加上 k
//   2 x y   : 打印区间 [x, y] 的累加和
//   这就是普通线段树，请用标记永久化的方式实现。1 <= n, m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3372
// 原文件  ：src/class157/Code04_TagPermanentization2.java
//            （这个 java 文件里就是一整段注释掉的 C++ 代码，本文件把它还原成真代码）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_TagPermanentization2.cpp -o Code04b
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <iostream>
#include <algorithm>

// 标记永久化，范围增加 + 查询累加和，C++版
// 给定一个长度为n的数组arr，下标1~n，一共有m条操作，操作类型如下
// 1 x y k : 将区间[x, y]每个数加上k
// 2 x y   : 打印区间[x, y]的累加和
// 这就是普通线段树，请用标记永久化的方式实现
// 测试链接 : https://www.luogu.com.cn/problem/P3372
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 java 文件里的这段 C++ 代码用了 bits/stdc++.h + using namespace std，
//    本移植版换成显式 #include <iostream> / <algorithm>，并且不用 using namespace std；
// 2) 原代码里的全局变量全部收进 struct，改成 static 成员（类名保留）；
// 3) static 数组不在算法函数里 memset：build() 会把 addTag 全部写成 0，init() 只是统一入口，
//    solve() 开头显式调用 init()。
struct Code04_TagPermanentization2 {

	static const int MAXN = 100001;

	static inline long long arr[MAXN];

	// 不是真实累加和，而是之前的任务中
	// 不考虑被上方范围截住的任务，只考虑来到当前范围 或者 往下走的任务
	// 累加和变成了什么
	static inline long long sum[MAXN << 2];

	// 不再是懒更新信息，变成标记信息
	static inline long long addTag[MAXN << 2];

	static void init() {
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = arr[l];
		} else {
			int mid = (l + r) / 2;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			sum[i] = sum[i << 1] + sum[i << 1 | 1];
		}
		addTag[i] = 0;
	}

	static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		int a = std::max(jobl, l), b = std::min(jobr, r);
		sum[i] += jobv * (b - a + 1);
		if (jobl <= l && r <= jobr) {
			addTag[i] += jobv;
		} else {
			int mid = (l + r) / 2;
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
		}
	}

	static long long query(int jobl, int jobr, long long addHistory, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i] + addHistory * (r - l + 1);
		}
		int mid = (l + r) >> 1;
		long long ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

	static void solve() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		int n, m;
		std::cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		build(1, n, 1);
		int op, jobl, jobr;
		long long jobv;
		for (int i = 1; i <= m; i++) {
			std::cin >> op;
			if (op == 1) {
				std::cin >> jobl >> jobr >> jobv;
				add(jobl, jobr, jobv, 1, n, 1);
			} else {
				std::cin >> jobl >> jobr;
				std::cout << query(jobl, jobr, 0, 1, n, 1) << "\n";
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code04_TagPermanentization2::init();
	Code04_TagPermanentization2::solve();
	return 0;
}
#endif