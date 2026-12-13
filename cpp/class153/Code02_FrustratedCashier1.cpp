// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code02_FrustratedCashier1
// 题目：郁闷的出纳员（洛谷 P1486，Splay 实现，java 版转写）
//   最低薪水为 limit，一旦员工薪水低于 limit，员工会离职，四种操作：
//   I x : 新来员工初始薪水是 x，低于 limit 则不入职也不算离职
//   A x : 所有员工的薪水都加上 x
//   S x : 所有员工的薪水都减去 x，低于 limit 的员工离职
//   F x : 查询第 x 多的工资，x 大于当前人数则打印 -1
//   所有操作完成后，打印有多少员工在操作期间离开了公司
// 题目链接：https://www.luogu.com.cn/problem/P1486
// 原文件  ：src/class153/Code02_FrustratedCashier1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FrustratedCashier1.cpp -o Code02
// 说明    ：原 java 用 Kattio 逐 token 读（操作是字符串），C++ 用 cin >> string
//           即可；原 Java 的 left / right / size 与 std 撞名，本文件不写
//           using namespace std;，一律显式 std::。
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>

// 郁闷的出纳员(java版)
// 最低薪水为limit，一旦员工薪水低于limit，员工会离职，实现如下四种操作
// I x : 新来员工初始薪水是x，如果x低于limit，该员工不会入职当然也不算离职
// A x : 所有员工的薪水都加上x
// S x : 所有员工的薪水都减去x，一旦有员工低于limit那么就会离职
// F x : 查询第x多的工资，如果x大于当前员工数量，打印-1
// 所有操作完成后，打印有多少员工在操作期间离开了公司
// 测试链接 : https://www.luogu.com.cn/problem/P1486
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code02_FrustratedCashier1 {

	static const int MAXN = 300001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int father[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static int limit;

	// 全局加薪/降薪的懒标记，树里存的是「相对薪水」
	inline static int change = 0;

	// 一共入职过多少人
	inline static int enter = 0;

	// 节点编号 -> 信息必须 O(1) 随机访问，数组留全局，重跑前统一清
	static void init() {
		head = 0;
		cnt = 0;
		limit = 0;
		change = 0;
		enter = 0;
		std::fill(key, key + MAXN, 0);
		std::fill(father, father + MAXN, 0);
		std::fill(left, left + MAXN, 0);
		std::fill(right, right + MAXN, 0);
		std::fill(size, size + MAXN, 0);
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

	static void add(int num) {
		key[++cnt] = num;
		size[cnt] = 1;
		if (head == 0) {
			head = cnt;
		} else {
			int f = 0, i = head, son = 0;
			while (i != 0) {
				f = i;
				if (key[i] <= num) {
					son = 1;
					i = right[i];
				} else {
					son = 0;
					i = left[i];
				}
			}
			if (son == 1) {
				right[f] = cnt;
			} else {
				left[f] = cnt;
			}
			father[cnt] = f;
			splay(cnt, 0);
		}
	}

	static int index(int x) {
		int i = head, last = head;
		while (i != 0) {
			last = i;
			if (size[left[i]] >= x) {
				i = left[i];
			} else if (size[left[i]] + 1 < x) {
				x -= size[left[i]] + 1;
				i = right[i];
			} else {
				i = 0;
			}
		}
		splay(last, 0);
		return key[last];
	}

	// 把所有低于 limit 的节点一次性摘掉
	// 树里存的是相对薪水，所以门槛是 limit - change - 1
	static void departure() {
		int num = limit - change - 1;
		int i = head, ans = 0;
		while (i != 0) {
			// 找「大于 num 的最左节点」，即整棵树里剩下的最小相对薪水
			if (key[i] > num) {
				ans = i;
				i = left[i];
			} else {
				i = right[i];
			}
		}
		if (ans == 0) {
			head = 0;
		} else {
			splay(ans, 0);
			left[head] = 0;
			up(head);
		}
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code02_FrustratedCashier1;
	T::init();
	int n;
	std::cin >> n >> T::limit;
	std::string op;
	for (int i = 1, x; i <= n; i++) {
		std::cin >> op >> x;
		if (op == "I") {
			if (x >= T::limit) {
				T::enter++;
				T::add(x - T::change);
			}
		} else if (op == "A") {
			T::change += x;
		} else if (op == "S") {
			T::change -= x;
			T::departure();
		} else {
			if (x > T::size[T::head]) {
				std::cout << -1 << "\n";
			} else {
				std::cout << T::index(T::size[T::head] - x + 1) + T::change << "\n";
			}
		}
	}
	std::cout << T::enter - T::size[T::head] << "\n";
	return 0;
}
#endif