// ============================================================
// 第 113 集【扩展】线段树专题4-线段树解决区间合并的问题  ·  Code03_TunnelWarfare
// 题目：地道相连的房子（洛谷 P1503 鬼子进村）
//   n 个房子排成一排，初始相邻都连通；D x 摧毁 x，R 恢复最近摧毁的一座，
//   Q x 问 x 能到达多少座房子（含自身）。
// 题目链接：https://www.luogu.com.cn/problem/P1503
// 原文件  ：src/class113/Code03_TunnelWarfare.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TunnelWarfare.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 地道相连的房子
// 有n个房子排成一排，编号1~n，一开始每相邻的两个房子之间都有地道
// 实现如下三个操作
// 操作 D x : 把x号房子摧毁，该房子附近的地道也一并摧毁
// 操作 R   : 恢复上次摧毁的房子，该房子附近的地道一并恢复
// 操作 Q x : 查询x号房子能到达的房子数量，包括x号房子自身
// 测试链接 : https://www.luogu.com.cn/problem/P1503
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code03_TunnelWarfare {

	static const int MAXN = 50001;

	// 连续1的最长前缀长度
	inline static int pre[MAXN << 2];

	// 连续1的最长后缀长度
	inline static int suf[MAXN << 2];

	// 摧毁的房屋编号入栈，以便执行恢复操作
	// 注意：C++ 里叫 stack 会和 std::stack 重名，
	// 但因为它是 struct 的静态成员，限定名访问不受影响，故保留原名
	inline static int stack[MAXN];

	static void up(int l, int r, int i) {
		pre[i] = pre[i << 1];
		suf[i] = suf[i << 1 | 1];
		int mid = (l + r) >> 1;
		if (pre[i << 1] == mid - l + 1) {
			pre[i] += pre[i << 1 | 1];
		}
		if (suf[i << 1 | 1] == r - mid) {
			suf[i] += suf[i << 1];
		}
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			pre[i] = suf[i] = 1;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(l, r, i);
		}
	}

	static void update(int jobi, int jobv, int l, int r, int i) {
		if (l == r) {
			pre[i] = suf[i] = jobv;
		} else {
			int mid = (l + r) >> 1;
			if (jobi <= mid) {
				update(jobi, jobv, l, mid, i << 1);
			} else {
				update(jobi, jobv, mid + 1, r, i << 1 | 1);
			}
			up(l, r, i);
		}
	}

	// 已知jobi在l...r范围上
	// 返回jobi往两侧扩展出的最大长度
	// 递归需要遵循的潜台词 : 从jobi往两侧扩展，一定无法扩展到l...r范围之外！
	static int query(int jobi, int l, int r, int i) {
		if (l == r) {
			return pre[i];
		} else {
			int mid = (l + r) >> 1;
			if (jobi <= mid) {
				if (jobi > mid - suf[i << 1]) {
					return suf[i << 1] + pre[i << 1 | 1];
				} else {
					return query(jobi, l, mid, i << 1);
				}
			} else {
				if (mid + pre[i << 1 | 1] >= jobi) {
					return suf[i << 1] + pre[i << 1 | 1];
				} else {
					return query(jobi, mid + 1, r, i << 1 | 1);
				}
			}
		}
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	// 原版是 StreamTokenizer 的 while (nextToken != TT_EOF)，即多组数据读到文件尾
	while (cin >> n >> m) {
		Code03_TunnelWarfare::build(1, n, 1);
		string op;
		int stackSize = 0;
		for (int i = 1, x; i <= m; i++) {
			cin >> op;
			if (op == "D") {
				cin >> x;
				Code03_TunnelWarfare::update(x, 0, 1, n, 1);
				Code03_TunnelWarfare::stack[stackSize++] = x;
			} else if (op == "R") {
				Code03_TunnelWarfare::update(Code03_TunnelWarfare::stack[--stackSize], 1, 1, n, 1);
			} else {
				cin >> x;
				cout << Code03_TunnelWarfare::query(x, 1, n, 1) << '\n';
			}
		}
	}
	return 0;
}
#endif