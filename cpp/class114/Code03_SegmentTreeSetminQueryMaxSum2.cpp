// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值  ·  Code03_SegmentTreeSetminQueryMaxSum2
// 题目：Gorgeous Sequence（HDU 5306）
//   长度 n 的数组，m 次操作：0 l r x 区间 chmin；1 l r 查区间最大值；
//   2 l r 查区间和。多组测试数据。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=5306
// 原文件  ：src/class114/Code03_SegmentTreeSetminQueryMaxSum2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SegmentTreeSetminQueryMaxSum2.cpp -o Code03b
// 说明    ：ACM 模式，提交 HDU 时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 线段树的区间最值操作(hdu测试)
// 给定一个长度为n的数组arr，实现支持以下三种操作的结构
// 操作 0 l r x : 把arr[l..r]范围的每个数v，更新成min(v, x)
// 操作 1 l r   : 查询arr[l..r]范围上的最大值
// 操作 2 l r   : 查询arr[l..r]范围上的累加和
// 三种操作一共调用m次，做到时间复杂度O(n * log n + m * log n)
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=5306
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code03_SegmentTreeSetminQueryMaxSum2 {

	static const int MAXN = 1000001;

	static const int LOWEST = -1;

	inline static long long sum[MAXN << 2];

	// 原 Java 叫 max，会和 std::max 撞名，C++ 版改叫 maxv
	inline static int maxv[MAXN << 2];

	inline static int cnt[MAXN << 2];

	inline static int sem[MAXN << 2];

	// 为了不生成原始数组
	// 让build函数可以直接从输入流拿数据
	// 所以把输入输出流定义成全局静态变量
	struct FastIn {
		static const int SZ = 1 << 16;
		char buf[SZ];
		int ptr, len;

		// 不用默认成员初始化器：它在「同一个外层类里还声明了 FastIn 类型的静态成员」时
		// 会被 GCC 判定为「外层类结束前就要求初始化」，改成构造函数最稳。
		FastIn() : ptr(0), len(0) {}

		int readByte() {
			if (ptr >= len) {
				len = (int) fread(buf, 1, SZ, stdin);
				ptr = 0;
				if (len <= 0) {
					return -1;
				}
			}
			return (unsigned char) buf[ptr++];
		}

		int nextInt() {
			int c = readByte();
			while (c <= ' ' && c != -1) {
				c = readByte();
			}
			bool neg = false;
			if (c == '-') {
				neg = true;
				c = readByte();
			}
			int val = 0;
			while (c > ' ' && c != -1) {
				val = val * 10 + (c - '0');
				c = readByte();
			}
			return neg ? -val : val;
		}
	};

	inline static FastIn in;

	static void up(int i) {
		int l = i << 1;
		int r = i << 1 | 1;
		sum[i] = sum[l] + sum[r];
		maxv[i] = std::max(maxv[l], maxv[r]);
		if (maxv[l] > maxv[r]) {
			cnt[i] = cnt[l];
			sem[i] = std::max(sem[l], maxv[r]);
		} else if (maxv[l] < maxv[r]) {
			cnt[i] = cnt[r];
			sem[i] = std::max(maxv[l], sem[r]);
		} else {
			cnt[i] = cnt[l] + cnt[r];
			sem[i] = std::max(sem[l], sem[r]);
		}
	}

	static void down(int i) {
		lazy(i << 1, maxv[i]);
		lazy(i << 1 | 1, maxv[i]);
	}

	// 一定是没有颠覆掉次大值的懒更新信息下发，也就是说：
	// 最大值被压成v，并且v > 严格次大值的情况下
	// sum和max怎么调整
	static void lazy(int i, int v) {
		if (v < maxv[i]) {
			sum[i] -= ((long long) maxv[i] - v) * cnt[i];
			maxv[i] = v;
		}
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			// 不能生成原始数组然后build
			// 因为这道题空间非常极限
			// 生成原始数组然后build
			// 空间就是会超过限制
			// 所以build的过程直接从输入流读入
			// 一般情况下不会这么极限的
			sum[i] = maxv[i] = in.nextInt();
			cnt[i] = 1;
			sem[i] = LOWEST;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
	}

	static void setMin(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobv >= maxv[i]) {
			return;
		}
		if (jobl <= l && r <= jobr && sem[i] < jobv) {
			lazy(i, jobv);
		} else {
			down(i);
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				setMin(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				setMin(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static int queryMax(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return maxv[i];
		}
		down(i);
		int mid = (l + r) >> 1;
		int ans = INT_MIN;
		if (jobl <= mid) {
			ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
		}
		if (jobr > mid) {
			ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
		}
		return ans;
	}

	static long long querySum(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		}
		down(i);
		int mid = (l + r) >> 1;
		long long ans = 0;
		if (jobl <= mid) {
			ans += querySum(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

	static void solve() {
		int testCases = in.nextInt();
		for (int t = 1; t <= testCases; t++) {
			int n = in.nextInt();
			int m = in.nextInt();
			build(1, n, 1);
			for (int i = 1, op, jobl, jobr, jobv; i <= m; i++) {
				op = in.nextInt();
				if (op == 0) {
					jobl = in.nextInt();
					jobr = in.nextInt();
					jobv = in.nextInt();
					setMin(jobl, jobr, jobv, 1, n, 1);
				} else if (op == 1) {
					jobl = in.nextInt();
					jobr = in.nextInt();
					printf("%d\n", queryMax(jobl, jobr, 1, n, 1));
				} else {
					jobl = in.nextInt();
					jobr = in.nextInt();
					printf("%lld\n", querySum(jobl, jobr, 1, n, 1));
				}
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code03_SegmentTreeSetminQueryMaxSum2::solve();
	return 0;
}
#endif