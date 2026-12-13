// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code05_MaintainSequence1
// 题目：维护数列（洛谷 P2042，Splay 维护区间信息，java 版转写）
//   六种操作：
//   INSERT posi tot ...  : 在第 posi 个数字之后，插入长度为 tot 的数组
//   DELETE posi tot      : 从第 posi 个数字开始，删除长度为 tot 的部分
//   MAKE-SAME posi tot c : 区间赋成 c
//   REVERSE posi tot     : 区间翻转
//   GET-SUM posi tot     : 区间累加和
//   MAX-SUM              : 整个数列中非空子数组的最大累加和
//   任何时刻数列中最多 5 * 10^5 个数，操作数 <= 20000，|a|, |c| <= 1000
// 题目链接：https://www.luogu.com.cn/problem/P2042
// 原文件  ：src/class153/Code05_MaintainSequence1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaintainSequence1.cpp -o Code05
// 说明    ：三处改动，都写在下面对应位置——
//           1) 方法名 delete 是 C++ 关键字，改叫 remove（原 C++ 参考版同名）；
//           2) 原 boolean[] reverse 与同名方法 reverse 冲突，数组改叫 rev；
//           3) 原 recycle 用递归回收，删除的子树可能是长链、深度到 5*10^5，
//              C++ 会爆栈，改成显式栈迭代，逻辑不变。
//           另外原 java 的 FastReader / FastWriter 是纯 IO 包装，C++ 用
//           cin / cout 加解绑代替，不逐行移植。
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>

// 维护数列(java版)
// 初始时给定一个数列，实现如下六种操作
// INSERT posi tot ...  : 在第posi个数字之后，插入长度为tot的数组，由...代表
// DELETE posi tot      : 从第posi个数字开始，删除长度为tot的部分
// MAKE-SAME posi tot c : 从第posi个数字开始，长度为tot的部分，值都设置成c
// REVERSE posi tot     : 从第posi个数字开始，翻转长度为tot的部分
// GET-SUM posi tot     : 从第posi个数字开始，查询长度为tot的部分的累加和
// MAX-SUM              : 查询整个数列中，非空子数组的最大累加和
// 任何时刻输入保证至少有一个数字在数列中，并且所有操作都合法
// 插入数字总数很多，但是任何时刻数列中最多有5 * 10^5个数，使用总空间要和该数量有关
// 测试链接 : https://www.luogu.com.cn/problem/P2042
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code05_MaintainSequence1 {

	static const int MAXN = 500005;

	static const int INF = 1000000001;

	inline static int head = 0;

	// 待插入的数值先放在 arr 里，build 再按 arr 的中位建平衡树
	inline static int arr[MAXN];

	inline static int num[MAXN];

	inline static int father[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	// 这个数组里拿空间编号
	inline static int space[MAXN];

	inline static int si;

	// 维护区间累加和信息
	inline static int sum[MAXN];

	// 维护区间子数组最大累加和信息，要求不能为空
	inline static int all[MAXN];

	// 维护区间前缀最大累加和信息，可以空
	inline static int pre[MAXN];

	// 维护区间后缀最大累加和信息，可以空
	inline static int suf[MAXN];

	// 懒更新信息，区间是否重新设了值
	inline static bool update[MAXN];

	// 懒更新信息，如果区间重新设了值，设置成了什么
	inline static int change[MAXN];

	// 懒更新信息，区间是否发生了翻转
	// 原名 reverse[]，与同名方法 reverse 冲突，改名 rev[]
	inline static bool rev[MAXN];

	// recycle 的显式栈（代替原 java 的递归），见 recycle 处的说明
	inline static int stk[MAXN];

	// 整套结构的初始化
	// 名字不叫 init 是因为节点分配方法已经叫 init(int val) 了（名字保留原样）
	static void initAll() {
		head = 0;
		// 拿空间编号：si 从 MAXN-1 往下走
		si = MAXN - 1;
		for (int i = 1; i <= si; i++) {
			space[i] = i;
		}
		std::fill(arr, arr + MAXN, 0);
		std::fill(num, num + MAXN, 0);
		std::fill(father, father + MAXN, 0);
		std::fill(left, left + MAXN, 0);
		std::fill(right, right + MAXN, 0);
		std::fill(size, size + MAXN, 0);
		std::fill(sum, sum + MAXN, 0);
		std::fill(all, all + MAXN, 0);
		std::fill(pre, pre + MAXN, 0);
		std::fill(suf, suf + MAXN, 0);
		std::fill(update, update + MAXN, false);
		std::fill(change, change + MAXN, 0);
		std::fill(rev, rev + MAXN, false);
		// 这里很重要，一方面准备好最左和最右的准备值
		// 另一方面设置all[0] = 极小值
		// 表示没有范围时，子数组最大累加和为极小值，因为不能为空
		all[0] = -INF;
	}

	static void up(int i) {
		int l = left[i], r = right[i];
		size[i] = size[l] + size[r] + 1;
		sum[i] = sum[l] + sum[r] + num[i];
		all[i] = std::max(std::max(all[l], all[r]), suf[l] + num[i] + pre[r]);
		pre[i] = std::max(pre[l], sum[l] + num[i] + pre[r]);
		suf[i] = std::max(suf[r], suf[l] + num[i] + sum[r]);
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

	static void setValue(int i, int val) {
		if (i != 0) {
			update[i] = true;
			change[i] = val;
			num[i] = val;
			sum[i] = size[i] * val;
			all[i] = std::max(sum[i], val);
			pre[i] = std::max(sum[i], 0);
			suf[i] = std::max(sum[i], 0);
		}
	}

	static void setReverse(int i) {
		if (i != 0) {
			int tmp = pre[i];
			pre[i] = suf[i];
			suf[i] = tmp;
			rev[i] = !rev[i];
		}
	}

	static void down(int i) {
		if (update[i]) {
			setValue(left[i], change[i]);
			setValue(right[i], change[i]);
			update[i] = false;
		}
		if (rev[i]) {
			int tmp = left[i];
			left[i] = right[i];
			right[i] = tmp;
			setReverse(left[i]);
			setReverse(right[i]);
			rev[i] = false;
		}
	}

	// 从 space 里拿一个节点编号，并初始化成单个数值 val
	static int init(int val) {
		int i = space[si--];
		size[i] = 1;
		num[i] = sum[i] = all[i] = val;
		pre[i] = suf[i] = std::max(val, 0);
		father[i] = left[i] = right[i] = 0;
		update[i] = rev[i] = false;
		return i;
	}

	// 用 arr[1..n] 建一棵尽量平衡的树
	static int build(int l, int r) {
		int mid = (l + r) / 2;
		int root = init(arr[mid]);
		if (l < mid) {
			left[root] = build(l, mid - 1);
			father[left[root]] = root;
		}
		if (mid < r) {
			right[root] = build(mid + 1, r);
			father[right[root]] = root;
		}
		up(root);
		return root;
	}

	static int find(int rank) {
		int i = head;
		while (i != 0) {
			down(i);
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

	static void insert(int rank, int n) {
		if (rank == 0) {
			head = build(1, n);
		} else {
			int l = find(rank);
			int r = find(rank + 1);
			splay(l, 0);
			splay(r, l);
			left[r] = build(1, n);
			father[left[r]] = r;
			up(r);
			up(l);
		}
	}

	// 回收一棵子树的所有节点编号
	// （原版是递归写法：recycle 先登记 i，再递归左右孩子。
	//   删除的子树可以是长链，递归深度能到 5*10^5，C++ 必然爆栈，
	//   所以这里改成显式栈迭代，登记顺序不影响正确性）
	static void recycle(int i) {
		if (i != 0) {
			int top = 0;
			stk[top++] = i;
			while (top != 0) {
				int x = stk[--top];
				space[++si] = x;
				if (left[x] != 0) {
					stk[top++] = left[x];
				}
				if (right[x] != 0) {
					stk[top++] = right[x];
				}
			}
		}
	}

	// 原方法名 delete，delete 是 C++ 关键字，改名 remove
	static void remove(int rank, int n) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		recycle(left[r]);
		left[r] = 0;
		up(r);
		up(l);
	}

	static void reset(int rank, int n, int val) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		setValue(left[r], val);
		up(r);
		up(l);
	}

	static void reverse(int rank, int n) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		setReverse(left[r]);
		up(r);
		up(l);
	}

	static int querySum(int rank, int n) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		return sum[left[r]];
	}

	static int queryMax() {
		return all[head];
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code05_MaintainSequence1;
	T::initAll();
	int n, m;
	std::cin >> n >> m;
	// 最左、最右两个预备值都是 -INF，配合 all[0] = -INF 保证子数组非空
	T::arr[1] = T::arr[n + 2] = -T::INF;
	for (int i = 1, j = 2; i <= n; i++, j++) {
		std::cin >> T::arr[j];
	}
	// 建立初始树
	T::insert(0, n + 2);
	std::string op;
	for (int i = 1, posi, tot, c; i <= m; i++) {
		std::cin >> op;
		if (op == "MAX-SUM") {
			std::cout << T::queryMax() << "\n";
		} else {
			// 因为有最左的准备值，所以位置要后移一位
			std::cin >> posi >> tot;
			posi = posi + 1;
			if (op == "INSERT") {
				for (int j = 1; j <= tot; j++) {
					std::cin >> T::arr[j];
				}
				T::insert(posi, tot);
			} else if (op == "DELETE") {
				T::remove(posi, tot);
			} else if (op == "MAKE-SAME") {
				std::cin >> c;
				T::reset(posi, tot, c);
			} else if (op == "REVERSE") {
				T::reverse(posi, tot);
			} else {
				std::cout << T::querySum(posi, tot) << "\n";
			}
		}
	}
	return 0;
}
#endif