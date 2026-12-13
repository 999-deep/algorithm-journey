// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code01_PointPersistent2
// 题目：单点修改的可持久化线段树模版题1（洛谷 P3919），C++ 版写法
//   长度为 n 的数组 arr，下标 1~n，原始数组认为是 0 号版本；m 条操作：
//   v 1 x y : 基于 v 号版本把 x 位置的值设置成 y，生成新版本
//   v 2 x   : 基于 v 号版本打印 x 位置的值，新版本与 v 号版本一致
//   版本号 = 操作的计数。1 <= n, m <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P3919
// 原文件  ：src/class157/Code01_PointPersistent2.java
//            （这个 java 文件里就是一整段注释掉的 C++ 代码，本文件把它还原成真代码）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PointPersistent2.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <iostream>

// 单点修改的可持久化线段树模版题1，C++版
// 给定一个长度为n的数组arr，下标1~n，原始数组认为是0号版本
// 一共有m条操作，每条操作是如下两种类型中的一种
// v 1 x y : 基于v号版本的数组，把x位置的值设置成y，生成新版本的数组
// v 2 x   : 基于v号版本的数组，打印x位置的值，生成新版本的数组和v版本一致
// 每条操作后得到的新版本数组，版本编号为操作的计数
// 1 <= n, m <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P3919
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 java 文件里的这段 C++ 代码用了 bits/stdc++.h + using namespace std，
//    本移植版换成显式 #include <iostream>，并且不用 using namespace std；
// 2) 原代码里的全局变量全部收进 struct，改成 static 成员（类名保留）；
// 3) 静态数组不在算法函数里 memset，只在 init() 里把节点计数清零；solve() 开头显式调用 init()。
struct Code01_PointPersistent2 {

	static const int MAXN = 1000001;

	static const int MAXT = MAXN * 23;

	static inline int n, m;

	// 原始数组
	static inline int arr[MAXN];

	// root[i] : i号版本线段树的头节点编号
	static inline int root[MAXN];

	static inline int ls[MAXT];

	static inline int rs[MAXT];

	// value[i] : 节点i的值信息，只有叶节点有这个信息
	static inline int value[MAXT];

	static inline int cnt = 0;

	static void init() {
		cnt = 0;
	}

	static int build(int l, int r) {
		int rt = ++cnt;
		if (l == r) {
			value[rt] = arr[l];
		} else {
			int mid = (l + r) >> 1;
			ls[rt] = build(l, mid);
			rs[rt] = build(mid + 1, r);
		}
		return rt;
	}

	static int update(int jobi, int jobv, int l, int r, int i) {
		int rt = ++cnt;
		ls[rt] = ls[i];
		rs[rt] = rs[i];
		value[rt] = value[i];
		if (l == r) {
			value[rt] = jobv;
		} else {
			int mid = (l + r) >> 1;
			if (jobi <= mid) {
				ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
			} else {
				rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
			}
		}
		return rt;
	}

	static int query(int jobi, int l, int r, int i) {
		if (l == r) {
			return value[i];
		}
		int mid = (l + r) >> 1;
		if (jobi <= mid) {
			return query(jobi, l, mid, ls[i]);
		} else {
			return query(jobi, mid + 1, r, rs[i]);
		}
	}

	static void solve() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		std::cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		root[0] = build(1, n);
		for (int i = 1, version, op, x, y; i <= m; i++) {
			std::cin >> version >> op >> x;
			if (op == 1) {
				std::cin >> y;
				root[i] = update(x, y, 1, n, root[version]);
			} else {
				root[i] = root[version];
				std::cout << query(x, 1, n, root[i]) << '\n';
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code01_PointPersistent2::init();
	Code01_PointPersistent2::solve();
	return 0;
}
#endif