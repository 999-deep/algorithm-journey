// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值  ·  Code05_MaximumMinimumHistory1
// 题目：区间最值和历史最值（洛谷 P6242 【模板】线段树 3）
//   两个长度 n 的数组 A、B，初始相同；每次操作后 B[i] = max(B[i], A[i])。
//   五种操作：A 区间加、A 区间 chmin、查 A 区间和、查 A 区间最大值、
//   查 B 区间最大值（即 A 的历史最大值）。
// 题目链接：https://www.luogu.com.cn/problem/P6242
// 原文件  ：src/class114/Code05_MaximumMinimumHistory1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaximumMinimumHistory1.cpp -o Code05
// 说明    ：ACM 模式，提交洛谷时把 struct 名改成 Main。
//           同一题的「作者手写 C++ 版」见 Code05_MaximumMinimumHistory2.cpp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间最值和历史最值，java版
// 给定两个长度都为n的数组A和B，一开始两个数组完全一样
// 任何操作做完，都更新B数组，B[i] = max(B[i],A[i])
// 实现以下五种操作，一共会调用m次
// 操作 1 l r v : A[l..r]范围上每个数加上v
// 操作 2 l r v : A[l..r]范围上每个数A[i]变成min(A[i],v)
// 操作 3 l r   : 返回A[l..r]范围上的累加和
// 操作 4 l r   : 返回A[l..r]范围上的最大值
// 操作 5 l r   : 返回B[l..r]范围上的最大值
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P6242
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code05_MaximumMinimumHistory1 {

	static const int MAXN = 500001;

	static const long long LOWEST = LLONG_MIN;

	inline static int n, m;

	inline static int arr[MAXN];

	inline static long long sum[MAXN << 2];

	// 原 Java 叫 max，会和 std::max 撞名，C++ 版沿用作者自己的命名 maxv
	inline static long long maxv[MAXN << 2];

	inline static int cnt[MAXN << 2];

	inline static long long sem[MAXN << 2];

	inline static long long maxAdd[MAXN << 2];

	inline static long long otherAdd[MAXN << 2];

	// 历史最大值
	inline static long long maxHistory[MAXN << 2];

	// 最大值达到过的最大提升幅度(懒更新信息)
	inline static long long maxAddTop[MAXN << 2];

	// 除最大值以外的其他数字，达到过的最大提升幅度(懒更新信息)
	inline static long long otherAddTop[MAXN << 2];

	static void up(int i) {
		int l = i << 1;
		int r = i << 1 | 1;
		maxHistory[i] = std::max(maxHistory[l], maxHistory[r]);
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

	// maxAddv   : 最大值增加多少
	// otherAddv : 其他数增加多少
	// maxUpv    : 最大值达到过的最大提升幅度
	// otherUpv  : 其他数达到过的最大提升幅度
	static void lazy(int i, int n, long long maxAddv, long long otherAddv, long long maxUpv, long long otherUpv) {
		maxHistory[i] = std::max(maxHistory[i], maxv[i] + maxUpv);
		maxAddTop[i] = std::max(maxAddTop[i], maxAdd[i] + maxUpv);
		otherAddTop[i] = std::max(otherAddTop[i], otherAdd[i] + otherUpv);
		sum[i] += maxAddv * cnt[i] + otherAddv * (n - cnt[i]);
		maxv[i] += maxAddv;
		sem[i] += sem[i] == LOWEST ? 0 : otherAddv;
		maxAdd[i] += maxAddv;
		otherAdd[i] += otherAddv;
	}

	static void down(int i, int ln, int rn) {
		int l = i << 1;
		int r = i << 1 | 1;
		long long tmp = std::max(maxv[l], maxv[r]);
		if (maxv[l] == tmp) {
			lazy(l, ln, maxAdd[i], otherAdd[i], maxAddTop[i], otherAddTop[i]);
		} else {
			lazy(l, ln, otherAdd[i], otherAdd[i], otherAddTop[i], otherAddTop[i]);
		}
		if (maxv[r] == tmp) {
			lazy(r, rn, maxAdd[i], otherAdd[i], maxAddTop[i], otherAddTop[i]);
		} else {
			lazy(r, rn, otherAdd[i], otherAdd[i], otherAddTop[i], otherAddTop[i]);
		}
		maxAdd[i] = otherAdd[i] = maxAddTop[i] = otherAddTop[i] = 0;
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = maxv[i] = maxHistory[i] = arr[l];
			sem[i] = LOWEST;
			cnt[i] = 1;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		maxAdd[i] = otherAdd[i] = maxAddTop[i] = otherAddTop[i] = 0;
	}

	static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, r - l + 1, jobv, jobv, jobv, jobv);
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

	static void setMin(int jobl, int jobr, long long jobv, int l, int r, int i) {
		if (jobv >= maxv[i]) {
			return;
		}
		if (jobl <= l && r <= jobr && sem[i] < jobv) {
			lazy(i, r - l + 1, jobv - maxv[i], 0, jobv - maxv[i], 0);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				setMin(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				setMin(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static long long querySum(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			long long ans = 0;
			if (jobl <= mid) {
				ans += querySum(jobl, jobr, l, mid, i << 1);
			}
			if (jobr > mid) {
				ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
			}
			return ans;
		}
	}

	static long long queryMax(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return maxv[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			long long ans = LOWEST;
			if (jobl <= mid) {
				ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
			}
			if (jobr > mid) {
				ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
			}
			return ans;
		}
	}

	static long long queryHistoryMax(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return maxHistory[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			long long ans = LOWEST;
			if (jobl <= mid) {
				ans = std::max(ans, queryHistoryMax(jobl, jobr, l, mid, i << 1));
			}
			if (jobr > mid) {
				ans = std::max(ans, queryHistoryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
			}
			return ans;
		}
	}

	// 读写工具类
	struct FastReader {

		static const int SZ = 1 << 16;

		char buffer[SZ];

		int ptr = 0, len = 0;

		int readByte() {
			if (ptr >= len) {
				len = (int) fread(buffer, 1, SZ, stdin);
				ptr = 0;
				if (len <= 0) {
					return -1;
				}
			}
			return (unsigned char) buffer[ptr++];
		}

		int nextInt() {
			int c;
			do {
				c = readByte();
			} while (c <= ' ' && c != -1);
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

	static void solve() {
		FastReader in;
		n = in.nextInt();
		m = in.nextInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = in.nextInt();
		}
		build(1, n, 1);
		int op, jobl, jobr;
		long long jobv;
		for (int i = 1; i <= m; i++) {
			op = in.nextInt();
			jobl = in.nextInt();
			jobr = in.nextInt();
			if (op == 1) {
				jobv = in.nextInt();
				add(jobl, jobr, jobv, 1, n, 1);
			} else if (op == 2) {
				jobv = in.nextInt();
				setMin(jobl, jobr, jobv, 1, n, 1);
			} else if (op == 3) {
				printf("%lld\n", querySum(jobl, jobr, 1, n, 1));
			} else if (op == 4) {
				printf("%lld\n", queryMax(jobl, jobr, 1, n, 1));
			} else {
				printf("%lld\n", queryHistoryMax(jobl, jobr, 1, n, 1));
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code05_MaximumMinimumHistory1::solve();
	return 0;
}
#endif