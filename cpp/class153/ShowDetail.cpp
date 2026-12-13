// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  ShowDetail
// 题目：提根操作的代码 + 长链高度变化的实验（无 OJ，本地演示程序）
//   分别生成一字型长链和之字型长链，每一种都让最下方节点 splay 到根，
//   打印 splay 前后整棵树的高度，观察 Splay 把它们压平了多少
// 原文件  ：src/class153/ShowDetail.java
// 编译    ：g++ -std=c++17 -O2 -Wall ShowDetail.cpp -o ShowDetail
// 说明    ：原 java 没有测试链接（课上演示用），main 里打印的就是实验结论。
//           left / right / size 与 std 撞名，本文件不写 using namespace std;。
// ============================================================
#include <iostream>
#include <algorithm>

// 提根操作的代码 + 长链高度变化的实验
// 分别去生成一字型长链和之字型长链
// 每一种长链都让最下方节点提根上去
// 然后看看长链的高度变化

// 保留原 Java 类名
struct ShowDetail {

	static const int MAXN = 100001;

	// 整棵树的头节点编号
	inline static int head = 0;

	// 分配了多少节点编号
	inline static int cnt = 0;

	// key[i]    : 编号为i的节点的key
	inline static int key[MAXN];

	// father[i] : 编号为i的节点的父节点编号
	inline static int father[MAXN];

	// left[i]   : 编号为i的节点的左孩子编号
	inline static int left[MAXN];

	// right[i]  : 编号为i的节点的右孩子编号
	inline static int right[MAXN];

	// size[i]   : 以编号为i的节点做头的子树，一共有多少个节点
	//             这个数组和具体要实现的功能有关，属于常用信息
	inline static int size[MAXN];

	// 节点编号 -> 信息是 O(1) 随机访问，数组留全局，重跑前统一清
	static void init() {
		head = 0;
		cnt = 0;
		std::fill(key, key + MAXN, 0);
		std::fill(father, father + MAXN, 0);
		std::fill(left, left + MAXN, 0);
		std::fill(right, right + MAXN, 0);
		std::fill(size, size + MAXN, 0);
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	// 判断编号为i的节点，是其父亲的什么儿子
	// 0代表左儿子，1代表右儿子
	static int lr(int i) {
		return right[father[i]] == i ? 1 : 0;
	}

	// 编号为i的节点上升一步，在结构上做调整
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

	// 编号为i的节点提根，变成编号为goal的节点的儿子
	// 如果goal == 0，表示把编号为i的节点变成整棵树的头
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

	// 构建一字型长链
	static int build1(int l, int r) {
		int h = cnt + 1;
		for (int i = l, last = 0; i <= r; i++, last = cnt) {
			key[++cnt] = i;
			father[cnt] = last;
			left[cnt] = right[cnt] = 0;
			size[cnt] = r - i + 1;
			if (last != 0) {
				right[last] = cnt;
			}
		}
		return h;
	}

	// 构建之字形长链
	static int build2(int l, int r, int fa) {
		if (l > r) {
			return 0;
		}
		key[++cnt] = l;
		father[cnt] = fa;
		left[cnt] = right[cnt] = 0;
		int h = cnt;
		if (l < r) {
			key[++cnt] = r;
			father[cnt] = h;
			left[cnt] = right[cnt] = 0;
			int c = cnt;
			right[h] = c;
			left[c] = build2(l + 1, r - 1, c);
			up(c);
		}
		up(h);
		return h;
	}

	// 返回以i为头的树的高度
	static int height(int i) {
		if (i == 0) {
			return 0;
		}
		return std::max(height(left[i]), height(right[i])) + 1;
	}
};

#ifndef NO_MAIN
int main() {
	using T = ShowDetail;
	T::init();
	std::cout << "构建一字型长链\n";
	std::cout << "最下方节点执行splay，观察高度变化\n";
	T::head = T::build1(1, 1000);
	std::cout << "splay之前的链长度 : " << T::height(T::head) << "\n";
	T::splay(T::cnt, 0);
	std::cout << "splay之后的链长度 : " << T::height(T::head) << "\n";

	std::cout << "==================\n";

	std::cout << "构建之字型长链\n";
	std::cout << "最下方节点执行splay，观察高度变化\n";
	T::head = T::build2(1, 1000, 0);
	std::cout << "splay之前的链长度 : " << T::height(T::head) << "\n";
	T::splay(T::cnt, 0);
	std::cout << "splay之后的链长度 : " << T::height(T::head) << "\n";
	return 0;
}
#endif