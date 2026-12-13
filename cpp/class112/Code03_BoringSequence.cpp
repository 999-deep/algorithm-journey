// ============================================================
// 第 112 集【扩展】线段树专题3-线段树维护更多类型的信息  ·  Code03_BoringSequence
// 题目：无聊的数列（洛谷 P1438）
//   长度为 n 的数组，操作 1 l r k d：在 [l,r] 上依次加首项 k、公差 d 的等差数列；
//   操作 2 p：查询 arr[p] 的值。
// 题目链接：https://www.luogu.com.cn/problem/P1438
// 原文件  ：src/class112/Code03_BoringSequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_BoringSequence.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 无聊的数列
// 给定一个长度为n的数组arr，实现如下两种操作
// 操作 1 l r k d : arr[l..r]范围上的数依次加上等差数列，首项k，公差d
// 操作 2 p       : 查询arr[p]的值
// 测试链接 : https://www.luogu.com.cn/problem/P1438
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 推荐看一下讲解047，一维差分的内容
// 线段树维护差分数组的累加和

struct Code03_BoringSequence {

	public:
	static const int MAXN = 100001;

	inline static int diff[MAXN];

	// 线段树维护的信息：差分数组的区间累加和
	inline static long long sum[MAXN << 2];

	// 原 Java 里这个字段和方法都叫 add，Java 允许字段与方法同名；
	// C++ 同一作用域内不允许数据成员和成员函数同名，所以字段改名为 addv，
	// 方法名 add 保持不变。逻辑完全一致。
	inline static long long addv[MAXN << 2];

	static void up(int i) {
		sum[i] = sum[i << 1] + sum[i << 1 | 1];
	}

	static void down(int i, int ln, int rn) {
		if (addv[i] != 0) {
			lazy(i << 1, addv[i], ln);
			lazy(i << 1 | 1, addv[i], rn);
			addv[i] = 0;
		}
	}

	static void lazy(int i, long long v, int n) {
		addv[i] += v;
		sum[i] += v * n;
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = diff[l];
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		addv[i] = 0;
	}

	static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv, r - l + 1);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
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
	for (int i = 1, pre = 0, cur; i <= n; i++) {
		cin >> cur;
		Code03_BoringSequence::diff[i] = cur - pre;
		pre = cur;
	}
	Code03_BoringSequence::build(1, n, 1);
	for (int i = 1, op; i <= m; i++) {
		cin >> op;
		if (op == 1) {
			int jobl, jobr;
			long long k, d;
			cin >> jobl >> jobr >> k >> d;
			long long e = k + d * (jobr - jobl);
			Code03_BoringSequence::add(jobl, jobl, k, 1, n, 1);
			if (jobl + 1 <= jobr) {
				Code03_BoringSequence::add(jobl + 1, jobr, d, 1, n, 1);
			}
			if (jobr < n) {
				Code03_BoringSequence::add(jobr + 1, jobr + 1, -e, 1, n, 1);
			}
		} else {
			int p;
			cin >> p;
			cout << Code03_BoringSequence::query(1, p, 1, n, 1) << '\n';
		}
	}
	return 0;
}
#endif