// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code05_RangePersistentLessSpace2
// 题目：范围修改的可持久化线段树，标记永久化减少空间占用（HDU 4348 To the moon），C++ 版写法
//   长度 n 的数组，下标 1~n，时间戳 t=0，arr 是 0 号版本；m 条操作：
//   C x y z : 当前 t 版本 [x..y] 每个数加 z，得到 t+1 版本，t++
//   Q x y   : 当前 t 版本查询 [x..y] 累加和
//   H x y z : z 版本查询 [x..y] 累加和
//   B x     : 把当前时间戳 t 设置成 x
//   1 <= n, m <= 10^5，-10^9 <= arr[i] <= +10^9
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=4348
// 原文件  ：src/class157/Code05_RangePersistentLessSpace2.java
//            （这个 java 文件里就是一整段注释掉的 C++ 代码，本文件把它还原成真代码）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_RangePersistentLessSpace2.cpp -o Code05b
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <iostream>

// 范围修改的可持久化线段树，标记永久化减少空间占用，C++版
// 给定一个长度为n的数组arr，下标1~n，时间戳t=0，arr认为是0版本的数组
// 一共有m条查询，每条查询为如下四种类型中的一种
// C x y z : 当前时间戳t版本的数组，[x..y]范围每个数字增加z，得到t+1版本数组，并且t++
// Q x y   : 当前时间戳t版本的数组，打印[x..y]范围累加和
// H x y z : z版本的数组，打印[x..y]范围的累加和
// B x     : 当前时间戳t设置成x
// 1 <= n、m <= 10^5
// -10^9 <= arr[i] <= +10^9
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=4348
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 java 文件里的这段 C++ 代码用了 bits/stdc++.h + using namespace std，
//    本移植版换成显式 #include <iostream>，并且不用 using namespace std；
// 2) 原代码里的全局变量全部收进 struct，改成 static 成员（类名保留）；
// 3) （修正原版 bug：HDU 4348 是多组测试数据、一直读到 EOF，原版只读一组，
//    多组数据时会 WA；这里把每组处理包进 while (std::cin >> tn >> tm) 里，
//    单组数据的行为完全不变。算法本身没有任何改动）；
// 4) static 数组不在算法函数里 memset，每组数据开头用 init() 清节点计数和时间戳。
struct Code05_RangePersistentLessSpace2 {

	static const int MAXN = 100001;

	static const int MAXT = MAXN * 25;

	static inline int n, m, t = 0;

	static inline long long arr[MAXN];

	static inline int root[MAXN];

	static inline int ls[MAXT];

	static inline int rs[MAXT];

	// 不是真实累加和，而是之前的任务中
	// 不考虑被上方范围截住的任务，只考虑来到当前范围 或者 往下走的任务
	// 累加和变成了什么
	static inline long long sum[MAXT];

	// 不再是懒更新信息，变成标记信息
	static inline long long addTag[MAXT];

	static inline int cnt = 0;

	static void init() {
		cnt = 0;
		t = 0;
	}

	static int build(int l, int r) {
		int rt = ++cnt;
		addTag[rt] = 0;
		if (l == r) {
			sum[rt] = arr[l];
		} else {
			int mid = (l + r) / 2;
			ls[rt] = build(l, mid);
			rs[rt] = build(mid + 1, r);
			sum[rt] = sum[ls[rt]] + sum[rs[rt]];
		}
		return rt;
	}

	static int add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		int rt = ++cnt, a = jobl > l ? jobl : l, b = jobr < r ? jobr : r;
		ls[rt] = ls[i];
		rs[rt] = rs[i];
		sum[rt] = sum[i] + jobv * (b - a + 1);
		addTag[rt] = addTag[i];
		if (jobl <= l && r <= jobr) {
			addTag[rt] += jobv;
		} else {
			int mid = (l + r) / 2;
			if (jobl <= mid) {
				ls[rt] = add(jobl, jobr, jobv, l, mid, ls[rt]);
			}
			if (jobr > mid) {
				rs[rt] = add(jobl, jobr, jobv, mid + 1, r, rs[rt]);
			}
		}
		return rt;
	}

	static long long query(int jobl, int jobr, long long addHistory, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i] + addHistory * (r - l + 1);
		}
		int mid = (l + r) / 2;
		long long ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], l, mid, ls[i]);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], mid + 1, r, rs[i]);
		}
		return ans;
	}

	static void solve() {
		// 原版用 std::max / std::min 的地方改成了三目运算，避免引 <algorithm>
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		int tn, tm;
		// 修正原版 bug：多组数据一直读到 EOF（见文件头移植说明 3）
		while (std::cin >> tn >> tm) {
			init();
			n = tn;
			m = tm;
			for (int i = 1; i <= n; i++) {
				std::cin >> arr[i];
			}
			root[0] = build(1, n);
			char op;
			int x, y;
			long long z;
			for (int i = 1; i <= m; i++) {
				std::cin >> op;
				if (op == 'C') {
					std::cin >> x >> y >> z;
					root[t + 1] = add(x, y, z, 1, n, root[t]);
					t++;
				} else if (op == 'Q') {
					std::cin >> x >> y;
					std::cout << query(x, y, 0, 1, n, root[t]) << "\n";
				} else if (op == 'H') {
					std::cin >> x >> y >> z;
					std::cout << query(x, y, 0, 1, n, root[(int) z]) << "\n";
				} else {
					std::cin >> x;
					t = x;
				}
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code05_RangePersistentLessSpace2::init();
	Code05_RangePersistentLessSpace2::solve();
	return 0;
}
#endif