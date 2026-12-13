// ============================================================
// 第 113 集【扩展】线段树专题4-线段树解决区间合并的问题  ·  Code04_Hotel
// 题目：旅馆（洛谷 P2894 [USACO08FEB] Hotel G）
//   n 个房间初始空；操作 1 x 找最左的连续 x 间空房并入住（找不到输出 0），
//   操作 2 x y 把 x 起 y 间清空。1 <= n、m <= 50000。
// 题目链接：https://www.luogu.com.cn/problem/P2894
// 原文件  ：src/class113/Code04_Hotel.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Hotel.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 旅馆
// 一共有n个房间，编号1~n，一开始都是空房
// 实现如下两种操作，会一共调用m次
// 操作 1 x   : 找到至少有连续x个空房间的区域，返回最左编号
//              如果有多个满足条件的区域，返回其中最左区域的最左编号
//              如果找不到打印0，并且不办理入住
//              如果找到了打印最左编号，并且从最左编号开始办理x个人的入住
// 操作 2 x y : 从x号房间开始往下数y个房间，一律清空
// 操作1有打印操作，操作2没有
// 1 <= n 、m <= 50000
// 测试链接 : https://www.luogu.com.cn/problem/P2894
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code04_Hotel {

	static const int MAXN = 50001;

	// 连续空房最长子串长度
	inline static int len[MAXN << 2];

	// 连续空房最长前缀长度
	inline static int pre[MAXN << 2];

	// 连续空房最长后缀长度
	inline static int suf[MAXN << 2];

	// 懒更新信息，范围上所有数字被重置成了什么
	inline static int change[MAXN << 2];

	// 懒更新信息，范围上有没有重置任务
	// 注意：Java 原版这个数组叫 update，C++ 里成员变量不能和成员函数同名，
	// 因此改名为 updFlag，逻辑与 Java 原版完全一致
	inline static bool updFlag[MAXN << 2];

	static void up(int i, int ln, int rn) {
		int l = i << 1;
		int r = i << 1 | 1;
		len[i] = max(max(len[l], len[r]), suf[l] + pre[r]);
		pre[i] = len[l] < ln ? pre[l] : (pre[l] + pre[r]);
		suf[i] = len[r] < rn ? suf[r] : (suf[l] + suf[r]);
	}

	static void down(int i, int ln, int rn) {
		if (updFlag[i]) {
			lazy(i << 1, change[i], ln);
			lazy(i << 1 | 1, change[i], rn);
			updFlag[i] = false;
		}
	}

	static void lazy(int i, int v, int n) {
		len[i] = pre[i] = suf[i] = v == 0 ? n : 0;
		change[i] = v;
		updFlag[i] = true;
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			len[i] = pre[i] = suf[i] = 1;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i, mid - l + 1, r - mid);
		}
		updFlag[i] = false;
	}

	static void update(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv, r - l + 1);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				update(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i, mid - l + 1, r - mid);
		}
	}

	// 在l..r范围上，在满足空房长度>=x的情况下，返回尽量靠左的开头位置
	// 递归需要遵循的潜台词 : l..r范围上一定存在连续空房长度>=x的区域
	static int queryLeft(int x, int l, int r, int i) {
		if (l == r) {
			return l;
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			// 最先查左边
			if (len[i << 1] >= x) {
				return queryLeft(x, l, mid, i << 1);
			}
			// 然后查中间向两边扩展的可能区域
			if (suf[i << 1] + pre[i << 1 | 1] >= x) {
				return mid - suf[i << 1] + 1;
			}
			// 前面都没有再最后查右边
			return queryLeft(x, mid + 1, r, i << 1 | 1);
		}
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) {
		return 0;
	}
	Code04_Hotel::build(1, n, 1);
	for (int i = 1, op, x, y, left; i <= m; i++) {
		cin >> op;
		if (op == 1) {
			cin >> x;
			if (Code04_Hotel::len[1] < x) {
				left = 0;
			} else {
				left = Code04_Hotel::queryLeft(x, 1, n, 1);
				Code04_Hotel::update(left, left + x - 1, 1, 1, n, 1);
			}
			cout << left << '\n';
		} else {
			cin >> x >> y;
			Code04_Hotel::update(x, min(x + y - 1, n), 0, 1, n, 1);
		}
	}
	return 0;
}
#endif