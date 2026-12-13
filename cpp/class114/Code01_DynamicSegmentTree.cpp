// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值  ·  Code01_DynamicSegmentTree
// 题目：动态开点线段树（洛谷 P2781）
//   n 个位置编号 1~n，初值全 0（n ≤ 10^9），共 m 次操作（m ≤ 10^3）：
//   操作 1 l r v：区间每个数加 v；操作 2 l r：查询区间累加和。
// 题目链接：https://www.luogu.com.cn/problem/P2781
// 原文件  ：src/class114/Code01_DynamicSegmentTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DynamicSegmentTree.cpp -o Code01
// 说明    ：ACM 模式，提交洛谷时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 动态开点线段树
// 一共有n个位置，编号从1~n，一开始所有位置的值为0
// 实现如下两个操作，一共会调用m次
// 操作 1 l r v : 把l~r范围的每个数增加v
// 操作 2 l r   : 返回l~r范围的累加和
// 1 <= n <= 10^9
// 1 <= m <= 10^3
// 测试链接 : https://www.luogu.com.cn/problem/P2781
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code01_DynamicSegmentTree {

	// 范围1 ~ 10^9，线段树高度差不多30
	// 查询次数1000，每次查询都有左右两条边线
	// 所以空间占用差不多1000 * 30 * 2 = 60000
	// 适当调大即可
	static const int LIMIT = 80001;

	inline static int cnt = 0;

	inline static int left_[LIMIT];

	inline static int right_[LIMIT];

	inline static long long sum[LIMIT];

	// 原 Java 里这个数组叫 add（和 add 方法同名）。Java 允许字段与方法同名，
	// C++ 同一个类里数据成员和成员函数不能重名，所以数组改名 addv，方法仍叫 add。
	inline static long long addv[LIMIT];

	static void up(int h, int l, int r) {
		sum[h] = sum[l] + sum[r];
	}

	static void down(int i, int ln, int rn) {
		if (addv[i] != 0) {
			// 懒更新任务下发
			// 那左右两侧的空间需要准备好
			if (left_[i] == 0) {
				left_[i] = ++cnt;
			}
			if (right_[i] == 0) {
				right_[i] = ++cnt;
			}
			lazy(left_[i], addv[i], ln);
			lazy(right_[i], addv[i], rn);
			addv[i] = 0;
		}
	}

	static void lazy(int i, long long v, int n) {
		sum[i] += v * n;
		addv[i] += v;
	}

	static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv, r - l + 1);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				// 不得不去左侧才会申请
				if (left_[i] == 0) {
					left_[i] = ++cnt;
				}
				add(jobl, jobr, jobv, l, mid, left_[i]);
			}
			if (jobr > mid) {
				// 不得不去右侧才会申请
				if (right_[i] == 0) {
					right_[i] = ++cnt;
				}
				add(jobl, jobr, jobv, mid + 1, r, right_[i]);
			}
			up(i, left_[i], right_[i]);
		}
	}

	static long long query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		}
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		long long ans = 0;
		if (jobl <= mid) {
			// 发现左侧申请过空间才有必要去查询
			// 如果左侧从来没有申请过空间那查询结果就是0
			if (left_[i] != 0) {
				ans += query(jobl, jobr, l, mid, left_[i]);
			}
		}
		if (jobr > mid) {
			// 发现右侧申请过空间才有必要去查询
			// 如果右侧从来没有申请过空间那查询结果就是0
			if (right_[i] != 0) {
				ans += query(jobl, jobr, mid + 1, r, right_[i]);
			}
		}
		return ans;
	}

	// 如果一次会执行多组测试数组
	// 那么每组测试完成后要clear空间
	static void clear() {
		for (int i = 1; i <= cnt; i++) {
			left_[i] = 0;
			right_[i] = 0;
			sum[i] = 0;
			addv[i] = 0;
		}
	}

	// 题目保证 1 <= n <= 10^9，节点编号从 1 开始
	static void solve() {
		int n, m;
		if (scanf("%d %d", &n, &m) != 2) {
			return;
		}
		cnt = 1;
		long long jobv;
		for (int i = 1, op, jobl, jobr; i <= m; i++) {
			scanf("%d", &op);
			if (op == 1) {
				scanf("%d %d %lld", &jobl, &jobr, &jobv);
				add(jobl, jobr, jobv, 1, n, 1);
			} else {
				scanf("%d %d", &jobl, &jobr);
				printf("%lld\n", query(jobl, jobr, 1, n, 1));
			}
		}
		// 本题每组测试数据都单独运行
		// 可以不写clear方法
		// 但是如果多组测试数据串行调用
		// 就需要加上清空逻辑
		clear();
	}
};

#ifndef NO_MAIN
int main() {
	Code01_DynamicSegmentTree::solve();
	return 0;
}
#endif