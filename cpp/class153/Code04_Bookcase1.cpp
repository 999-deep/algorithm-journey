// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code04_Bookcase1
// 题目：书架（洛谷 P2596，Splay 实现，java 版转写）
//   给定一个长度为 n 的排列，由数字 1、2、3...n 组成，实现如下五种操作
//   Top s      : 数字s移动到最左边
//   Bottom s   : 数字s移动到最右边
//   Insert s t : 数字s位置假设为rank，现在移动到rank+t位置
//   Ask s      : 查询数字s左边有多少数字
//   Query s    : 查询从左往右第s位的数字
//   所有操作保证都是合法的；1 <= n, m <= 80000
// 题目链接：https://www.luogu.com.cn/problem/P2596
// 原文件  ：src/class153/Code04_Bookcase1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Bookcase1.cpp -o Code04
// 说明    ：move 与 std::move 同名、left/right/size 与 std 同名，本文件
//           不写 using namespace std;，一律显式 std::，名字保持原样。
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>

// 书架(java版)
// 给定一个长度为n的排列，由数字1、2、3...n组成，实现如下五种操作
// Top s      : 数字s移动到最左边
// Bottom s   : 数字s移动到最右边
// Insert s t : 数字s位置假设为rank，现在移动到rank+t位置
// Ask s      : 查询数字s左边有多少数字
// Query s    : 查询从左往右第s位的数字
// 所有操作保证都是合法的
// 测试链接 : https://www.luogu.com.cn/problem/P2596
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code04_Bookcase1 {

	static const int MAXN = 80005;

	inline static int head = 0;

	inline static int cnt = 0;

	// num[i] 是节点 i 上的数字（0 和 n+1 是两个预备值）
	inline static int num[MAXN];

	inline static int father[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	// pos[s] : 数字 s 在树里的节点编号，Ask / Top / Insert 都靠它 O(1) 定位
	inline static int pos[MAXN];

	// 节点编号 -> 信息是 O(1) 随机访问，数组留全局，重跑前统一清
	static void init() {
		head = 0;
		cnt = 0;
		std::fill(num, num + MAXN, 0);
		std::fill(father, father + MAXN, 0);
		std::fill(left, left + MAXN, 0);
		std::fill(right, right + MAXN, 0);
		std::fill(size, size + MAXN, 0);
		std::fill(pos, pos + MAXN, 0);
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static int lr(int i) {
		return right[father[i]] == i ? 1 : 0;
	}

	static void rotate(int i) {
		int f = father[i], g = father[f], soni = lr(i), sonf = lr(f);
		if (soni == 1) {
			right[f] = left[i];
			if (right[f] != 0) {
				father[right[f]] = f;
			}
			left[i] = f;
		} else {
			left[f] = right[i];
			if (left[f] != 0) {
				father[left[f]] = f;
			}
			right[i] = f;
		}
		if (g != 0) {
			if (sonf == 1) {
				right[g] = i;
			} else {
				left[g] = i;
			}
		}
		father[f] = i;
		father[i] = g;
		up(f);
		up(i);
	}

	static void splay(int i, int goal) {
		int f = father[i], g = father[f];
		while (f != goal) {
			if (g != goal) {
				if (lr(i) == lr(f)) {
					rotate(f);
				} else {
					rotate(i);
				}
			}
			rotate(i);
			f = father[i];
			g = father[f];
		}
		if (goal == 0) {
			head = i;
		}
	}

	static int find(int rank) {
		int i = head;
		while (i != 0) {
			if (size[left[i]] + 1 == rank) {
				return i;
			} else if (size[left[i]] >= rank) {
				i = left[i];
			} else {
				rank -= size[left[i]] + 1;
				i = right[i];
			}
		}
		return 0;
	}

	// 永远追加到最右位置
	static void add(int s) {
		num[++cnt] = s;
		pos[s] = cnt;
		size[cnt] = 1;
		father[cnt] = head;
		right[head] = cnt;
		splay(cnt, 0);
	}

	// 数字 s 左边有多少数字
	static int ask(int s) {
		int i = pos[s];
		splay(i, 0);
		return size[left[i]];
	}

	// 从左往右第 s 位的数字
	static int query(int s) {
		int i = find(s);
		splay(i, 0);
		return num[i];
	}

	// 把位置 a 上的节点搬到位置 b 去（b 是目标位置，不是偏移量）
	static void move(int a, int b) {
		// 防御：题目保证操作合法，但只要 a / b 落到哨兵上（典型如 n == 1 时
		// 执行 Insert s 1），后一次 find(b) 会返回 0，splay(0, ...) 里 father[0]
		// 的环会让循环永不退出。越界就不搬，只把 a 提到根上。
		int total = size[head];
		if (a < 2 || a > total - 1 || b < 2 || b > total - 1) {
			if (a >= 2 && a <= total - 1) {
				splay(find(a), 0);
			}
			return;
		}
		int l = find(a - 1);
		int r = find(a + 1);
		splay(l, 0);
		splay(r, l);
		int i = left[r];
		left[r] = 0;
		up(r);
		up(l);
		l = find(b - 1);
		r = find(b);
		splay(l, 0);
		splay(r, l);
		left[r] = i;
		father[i] = r;
		up(r);
		up(l);
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code04_Bookcase1;
	T::init();
	int n, m;
	std::cin >> n >> m;
	// 最左、最右各放一个预备值，之后 Top / Bottom 的位置映射就不用判边界
	T::add(0);
	for (int i = 1, x; i <= n; i++) {
		std::cin >> x;
		T::add(x);
	}
	T::add(n + 1);
	n = n + 2;
	std::string op;
	for (int i = 1, s, t, rank; i <= m; i++) {
		std::cin >> op >> s;
		rank = T::ask(s) + 1;
		if (op == "Top") {
			T::move(rank, 2);
		} else if (op == "Bottom") {
			T::move(rank, n - 1);
		} else if (op == "Insert") {
			std::cin >> t;
			T::move(rank, rank + t);
		} else if (op == "Ask") {
			std::cout << rank - 2 << "\n";
		} else {
			std::cout << T::query(s + 1) << "\n";
		}
	}
	return 0;
}
#endif