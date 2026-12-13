// ============================================================
// 第 112 集【扩展】线段树专题3-线段树维护更多类型的信息  ·  Code01_Switch
// 题目：开关（洛谷 P3870）
//   n 盏灯排成一排，初始全关；操作 0 l r 把区间内灯的状态翻转，
//   操作 1 l r 查询区间内开着的灯的个数。
// 题目链接：https://www.luogu.com.cn/problem/P3870
// 原文件  ：src/class112/Code01_Switch.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Switch.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 开关
// 现有n盏灯排成一排，从左到右依次编号为1~n，一开始所有的灯都是关着的
// 操作分两种
// 操作 0 l r : 改变l~r范围上所有灯的状态，开着的灯关上、关着的灯打开
// 操作 1 l r : 查询l~r范围上有多少灯是打开的
// 测试链接 : https://www.luogu.com.cn/problem/P3870
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code01_Switch {

	public:
	static const int MAXN = 100001;

	// 线段树维护的信息：一段范围上打开灯的数量
	inline static int light[MAXN << 2];

	// 懒更新信息：这个范围是否挂着一次「翻转」任务
	// 原 Java 里这个字段和方法都叫 reverse，Java 允许字段与方法同名；
	// C++ 同一作用域内不允许数据成员和成员函数同名，所以字段改名为 rev，
	// 方法名 reverse 保持不变，逻辑完全一致。
	inline static bool rev[MAXN << 2];

	static void up(int i) {
		light[i] = light[i << 1] + light[i << 1 | 1];
	}

	static void down(int i, int ln, int rn) {
		if (rev[i]) {
			lazy(i << 1, ln);
			lazy(i << 1 | 1, rn);
			rev[i] = false;
		}
	}

	// 翻转后，区间内亮灯数 = 区间长度 - 原来的亮灯数
	static void lazy(int i, int n) {
		light[i] = n - light[i];
		rev[i] = !rev[i];
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			light[i] = 0;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		rev[i] = false;
	}

	static void reverse(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, r - l + 1);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				reverse(jobl, jobr, l, mid, i << 1);
			}
			if (jobr > mid) {
				reverse(jobl, jobr, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static int query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return light[i];
		}
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		int ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	Code01_Switch::build(1, n, 1);
	for (int i = 1, op, jobl, jobr; i <= m; i++) {
		cin >> op >> jobl >> jobr;
		if (op == 0) {
			Code01_Switch::reverse(jobl, jobr, 1, n, 1);
		} else {
			cout << Code01_Switch::query(jobl, jobr, 1, n, 1) << '\n';
		}
	}
	return 0;
}
#endif