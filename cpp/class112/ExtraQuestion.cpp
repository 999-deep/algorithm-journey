// ============================================================
// 第 112 集【扩展】线段树专题3-线段树维护更多类型的信息  ·  ExtraQuestion
// 题目：色板游戏（洛谷 P1558）—— 课上没讲的附加练习题
//   L 个色板初始都是 1 号颜色，T 种颜色；操作 C A B C 把 [A,B] 涂成 C 色，
//   操作 P A B 查询 [A,B] 内一共有几种颜色。
// 题目链接：https://www.luogu.com.cn/problem/P1558
// 原文件  ：src/class112/ExtraQuestion.java
// 编译    ：g++ -std=c++17 -O2 -Wall ExtraQuestion.cpp -o Extra
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 赠送一道课上没有讲的附加练习题
// 色板游戏
// 一共有L个色板，编号1~L，一开始所有色板都是1号颜色
// 一共有T种颜色，编号1~T，可以往色板上涂色
// 一共有O次操作，操作类型有如下两种
// 操作 C A B C : A~B范围的色板都涂上C颜色
// 操作 P A B   : 查询A~B范围的色板一共有几种颜色
// L <= 10^5, T <= 30, O <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P1558
// 解法 :
// 数据很特殊，颜色种类不超过30
// 可以用位信息来表示线段树范围上的颜色状况
// 那么，父范围的颜色状况 = 左范围的颜色状况 | 右范围的颜色状况
// 除此之外没啥难点了，提交时把类名改成"Main"，可以直接通过

struct ExtraQuestion {

	public:
	static const int MAXN = 100001;

	// 线段树范围上的颜色状况
	inline static int color[MAXN << 2];

	// 懒更新信息，范围上重置成了什么颜色
	inline static int change[MAXN << 2];

	// 懒更新信息，范围上是否有重置任务
	// 原 Java 里这个字段叫 update，和下面的方法 update 同名（Java 允许）；
	// C++ 同一作用域内不允许数据成员与成员函数同名，所以字段改名为 hasUpdate，
	// 方法名 update 保持不变，逻辑完全一致。
	inline static bool hasUpdate[MAXN << 2];

	static void up(int i) {
		color[i] = color[i << 1] | color[i << 1 | 1];
	}

	static void down(int i) {
		if (hasUpdate[i]) {
			lazy(i << 1, change[i]);
			lazy(i << 1 | 1, change[i]);
			hasUpdate[i] = false;
		}
	}

	// 整个范围的色板重置成v颜色的懒更新处理
	static void lazy(int i, int v) {
		color[i] = 1 << v;
		change[i] = v;
		hasUpdate[i] = true;
	}

	static void build(int l, int r, int i) {
		if (l < r) {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
		}
		// 一开始所有色板都是1号颜色
		// 所以状态为0...0010 = 2
		color[i] = 2;
		change[i] = 0;
		hasUpdate[i] = false;
	}

	// 范围重置颜色
	static void update(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv);
		} else {
			down(i);
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				update(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	// 返回l..r范围上的颜色种类
	static int query(int l, int r, int n) {
		int status = query(l, r, 1, n, 1);
		return cntOnes(status);
	}

	// 返回l..r范围上的颜色状况
	static int query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return color[i];
		}
		down(i);
		int mid = (l + r) >> 1;
		int status = 0;
		if (jobl <= mid) {
			status |= query(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			status |= query(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return status;
	}

	// 返回n的二进制中有几个1
	// 该实现讲解031的题目6讲过了
	// 你也可以用更简单的写法
	// Java 的 >>> 是无符号右移，C++ 里把 n 转成 unsigned 再右移才是同样语义
	static int cntOnes(int n) {
		unsigned x = (unsigned) n;
		x = (x & 0x55555555u) + ((x >> 1) & 0x55555555u);
		x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
		x = (x & 0x0f0f0f0fu) + ((x >> 4) & 0x0f0f0f0fu);
		x = (x & 0x00ff00ffu) + ((x >> 8) & 0x00ff00ffu);
		x = (x & 0x0000ffffu) + ((x >> 16) & 0x0000ffffu);
		return (int) x;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, t, m;
	cin >> n >> t >> m;
	(void) t;
	ExtraQuestion::build(1, n, 1);
	char op;
	for (int i = 1, a, b, c, tmp; i <= m; i++) {
		cin >> op >> a >> b;
		// 注意题目可能有a>b的情况需要交换
		if (a > b) {
			tmp = a;
			a = b;
			b = tmp;
		}
		if (op == 'C') {
			cin >> c;
			ExtraQuestion::update(a, b, c, 1, n, 1);
		} else {
			cout << ExtraQuestion::query(a, b, n) << '\n';
		}
	}
	return 0;
}
#endif