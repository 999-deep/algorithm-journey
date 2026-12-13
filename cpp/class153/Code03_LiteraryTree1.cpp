// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code03_LiteraryTree1
// 题目：文艺平衡树（洛谷 P3391，Splay 实现范围翻转，java 版转写）
//   长度为 n 的序列，下标从 1 开始，一开始序列为 1, 2, ..., n
//   接下来 k 个操作，每个给定 l, r，把 [l, r] 上的数字翻转
//   做完 k 次操作后，从左到右打印所有数字；1 <= n, k <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3391
// 原文件  ：src/class153/Code03_LiteraryTree1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LiteraryTree1.cpp -o Code03
// 说明    ：两处改名，都是 C++ 名字冲突，不是算法改动——
//           1) 原 java 的 boolean[] reverse 与同名方法 reverse 在 C++ 里
//              不能共存（还会和 std::reverse 撞名），数组改叫 rev；
//              方法名 reverse 保留。
//           2) 原 java 的 int[] stack 和 std::stack 撞名，改叫 sta
//              （原文件里的 C++ 参考版也是这么叫的）。
// ============================================================
#include <iostream>
#include <algorithm>

// 文艺平衡树，Splay实现范围翻转，java版本
// 长度为n的序列，下标从1开始，一开始序列为1, 2, ..., n
// 接下来会有k个操作，每个操作给定l，r，表示从l到r范围上的所有数字翻转
// 做完k次操作后，从左到右打印所有数字
// 1 <= n, k <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3391
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code03_LiteraryTree1 {

	static const int MAXN = 100005;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int num[MAXN];

	inline static int father[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	// 原名 reverse[]，与同名方法 reverse 冲突，改名 rev[]
	inline static bool rev[MAXN];

	// 原名 stack[]，与 std::stack 冲突，改名 sta[]
	inline static int sta[MAXN];

	inline static int si;

	inline static int ans[MAXN];

	inline static int ai;

	// 节点编号 -> 信息是 O(1) 随机访问，数组留全局，重跑前统一清
	static void init() {
		head = 0;
		cnt = 0;
		si = 0;
		ai = 0;
		std::fill(num, num + MAXN, 0);
		std::fill(father, father + MAXN, 0);
		std::fill(left, left + MAXN, 0);
		std::fill(right, right + MAXN, 0);
		std::fill(size, size + MAXN, 0);
		std::fill(rev, rev + MAXN, false);
		std::fill(ans, ans + MAXN, 0);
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

	static void down(int i) {
		if (rev[i]) {
			rev[left[i]] = !rev[left[i]];
			rev[right[i]] = !rev[right[i]];
			int tmp = left[i];
			left[i] = right[i];
			right[i] = tmp;
			rev[i] = false;
		}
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

	static void add(int x) {
		num[++cnt] = x;
		size[cnt] = 1;
		father[cnt] = head;
		right[head] = cnt;
		splay(cnt, 0);
	}

	// 注意l永远不会是最左位置，r永远不会是最右位置
	// 因为最左和最右位置提前加入了预备值，永远不会修改
	static void reverse(int l, int r) {
		int i = find(l - 1);
		int j = find(r + 1);
		splay(i, 0);
		splay(j, i);
		// 此时 left[right[head]] 就是 [l, r] 这段区间
		rev[left[right[head]]] = !rev[left[right[head]]];
	}

	// 递归方式实现二叉树中序遍历
	// 对本题来说，递归不会爆栈，但其实是有风险的
	static void inorder(int i) {
		if (i != 0) {
			down(i);
			inorder(left[i]);
			ans[++ai] = num[i];
			inorder(right[i]);
		}
	}

	// 迭代方式实现二叉树中序遍历，防止递归爆栈
	// 不懂的话，看讲解018，迭代方式实现二叉树中序遍历
	// 遍历时候懒更新任务也要下发
	static void inorder() {
		si = 0;
		int i = head;
		while (si != 0 || i != 0) {
			if (i != 0) {
				down(i);
				sta[++si] = i;
				i = left[i];
			} else {
				i = sta[si--];
				ans[++ai] = num[i];
				i = right[i];
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code03_LiteraryTree1;
	T::init();
	int n, m;
	std::cin >> n >> m;
	// 最左、最右各加一个预备值，之后的下标映射就不用判边界
	T::add(0);
	for (int i = 1; i <= n; i++) {
		T::add(i);
	}
	T::add(0);
	for (int i = 1, x, y; i <= m; i++) {
		std::cin >> x >> y;
		T::reverse(x + 1, y + 1);
	}
	T::ai = 0;
	// T::inorder(T::head);   // 递归版，本题不用
	T::inorder();
	for (int i = 2; i < T::ai; i++) {
		std::cout << T::ans[i] << " ";
	}
	std::cout << "\n";
	return 0;
}
#endif