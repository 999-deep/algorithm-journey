// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code02_PointPersistent2
// 题目：单点修改的可持久化线段树模版题2（洛谷 P3834，区间第 k 小 / 主席树），C++ 版写法
//   长度为 n 的数组 arr，下标 1~n；m 条查询 l r k，打印 arr[l..r] 中第 k 小的数字。
//   1 <= n, m <= 2 * 10^5，0 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P3834
// 原文件  ：src/class157/Code02_PointPersistent2.java
//            （这个 java 文件里就是一整段注释掉的 C++ 代码，本文件把它还原成真代码）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PointPersistent2.cpp -o Code02b
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <iostream>
#include <algorithm>

// 单点修改的可持久化线段树模版题2，C++版
// 给定一个长度为n的数组arr，下标1~n，一共有m条查询
// 每条查询 l r k : 打印arr[l..r]中第k小的数字
// 1 <= n、m <= 2 * 10^5
// 0 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3834
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 java 文件里的这段 C++ 代码用了 bits/stdc++.h + using namespace std，
//    本移植版换成显式 #include <iostream> / <algorithm>，并且不用 using namespace std；
// 2) 原代码里的全局变量全部收进 struct，改成 static 成员（类名保留）；
// 3) 静态数组不在算法函数里 memset，只在 init() 里把节点计数清零；solve() 开头显式调用 init()。
struct Code02_PointPersistent2 {

	static const int MAXN = 200001;

	static const int MAXT = MAXN * 22;

	static inline int n, m, s;

	// 原始数组
	static inline int arr[MAXN];

	// 收集权值排序并且去重做离散化
	static inline int sorted[MAXN];

	// root[i] : 插入arr[i]之后形成新版本的线段树，记录头节点编号
	static inline int root[MAXN];

	static inline int ls[MAXT];

	static inline int rs[MAXT];

	// 排名范围内收集了多少个数字（原代码名 siz，保留）
	static inline int siz[MAXT];

	static inline int cnt;

	static void init() {
		cnt = 0;
	}

	// 返回num在所有值中排名多少
	static int kth(int num) {
		int left = 1, right = s, mid, ans = 0;
		while (left <= right) {
			mid = (left + right) / 2;
			if (sorted[mid] <= num) {
				ans = mid;
				left = mid + 1;
			} else {
				right = mid - 1;
			}
		}
		return ans;
	}

	static int build(int l, int r) {
		int rt = ++cnt;
		siz[rt] = 0;
		if (l < r) {
			int mid = (l + r) / 2;
			ls[rt] = build(l, mid);
			rs[rt] = build(mid + 1, r);
		}
		return rt;
	}

	static int insert(int jobi, int l, int r, int i) {
		int rt = ++cnt;
		ls[rt] = ls[i];
		rs[rt] = rs[i];
		siz[rt] = siz[i] + 1;
		if (l < r) {
			int mid = (l + r) / 2;
			if (jobi <= mid) {
				ls[rt] = insert(jobi, l, mid, ls[rt]);
			} else {
				rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
			}
		}
		return rt;
	}

	static int query(int jobk, int l, int r, int u, int v) {
		if (l == r) {
			return l;
		}
		int lsiz = siz[ls[v]] - siz[ls[u]];
		int mid = (l + r) / 2;
		if (lsiz >= jobk) {
			return query(jobk, l, mid, ls[u], ls[v]);
		} else {
			return query(jobk - lsiz, mid + 1, r, rs[u], rs[v]);
		}
	}

	static void prepare() {
		cnt = 0;
		for (int i = 1; i <= n; i++) {
			sorted[i] = arr[i];
		}
		std::sort(sorted + 1, sorted + n + 1);
		s = 1;
		for (int i = 2; i <= n; i++) {
			if (sorted[s] != sorted[i]) {
				sorted[++s] = sorted[i];
			}
		}
		root[0] = build(1, s);
		for (int i = 1, x; i <= n; i++) {
			x = kth(arr[i]);
			root[i] = insert(x, 1, s, root[i - 1]);
		}
	}

	static void solve() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		std::cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		prepare();
		for (int i = 1, l, r, k, rank; i <= m; i++) {
			std::cin >> l >> r >> k;
			rank = query(k, 1, s, root[l - 1], root[r]);
			std::cout << sorted[rank] << '\n';
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code02_PointPersistent2::init();
	Code02_PointPersistent2::solve();
	return 0;
}
#endif