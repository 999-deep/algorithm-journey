// 异或序列，java版
// 给定一个长度为n的数组arr，给定一个数字k，一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，有多少子数组的异或和为k，打印其数量
// 0 <= n、m、k、arr[i] <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4462
//
// C++ 移植说明：
// 1）static 字段改 struct 内 inline static，Comparator 改静态函数
// 2）窗口维护的是前缀异或和 pre[0..n]，所以查询左边界要 -1
// 3）cnt/num/ans 都是 long long；FastReader 用 fread 手写

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code05_XorSequence1 {

	inline static const int MAXN = 100001;
	inline static const int MAXS = 1 << 20;

	struct Query {
		int l, r, id;
	};

	inline static int n, m, k;
	inline static int arr[MAXN];
	inline static Query query[MAXN];
	inline static int bi[MAXN];

	// pre[i] == x，表示前i个数字的前缀异或和为x
	inline static int pre[MAXN];
	// cnt[x] = a，表示窗口内，前缀异或和x，一共有a个
	inline static long long cnt[MAXS];
	// num表示窗口内，异或和为k的子数组数量
	inline static long long num;
	inline static long long ans[MAXN];

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
	}

	// 前缀异或和x要删除一次
	static void del(int x) {
		if (k != 0) {
			num -= cnt[x] * cnt[x ^ k];
		} else {
			num -= (cnt[x] * (cnt[x] - 1)) >> 1;
		}
		cnt[x]--;
		if (k != 0) {
			num += cnt[x] * cnt[x ^ k];
		} else {
			num += (cnt[x] * (cnt[x] - 1)) >> 1;
		}
	}

	// 前缀异或和x要增加一次
	static void add(int x) {
		if (k != 0) {
			num -= cnt[x] * cnt[x ^ k];
		} else {
			num -= (cnt[x] * (cnt[x] - 1)) >> 1;
		}
		cnt[x]++;
		if (k != 0) {
			num += cnt[x] * cnt[x ^ k];
		} else {
			num += (cnt[x] * (cnt[x] - 1)) >> 1;
		}
	}

	static void prepare() {
		for (int i = 1; i <= n; i++) {
			pre[i] = pre[i - 1] ^ arr[i];
		}
		int blen = (int) std::sqrt(n);
		for (int i = 1; i <= n; i++) {
			bi[i] = (i - 1) / blen + 1;
		}
		std::sort(query + 1, query + m + 1, QueryCmp);
	}

	static void compute() {
		int winl = 1, winr = 0;
		for (int i = 1; i <= m; i++) {
			// 任务范围[jobl, jobr]，但是前缀可能性会多一种
			// 所以左边界-1
			int jobl = query[i].l - 1;
			int jobr = query[i].r;
			while (winl > jobl) {
				add(pre[--winl]);
			}
			while (winr < jobr) {
				add(pre[++winr]);
			}
			while (winl < jobl) {
				del(pre[winl++]);
			}
			while (winr > jobr) {
				del(pre[winr--]);
			}
			ans[query[i].id] = num;
		}
	}

	// 读写工具类
	struct FastReader {
		inline static const int SZ = 1 << 16;
		int idx = 0, len = 0;
		char buf[SZ];

		int readByte() {
			if (idx >= len) {
				len = (int) std::fread(buf, 1, SZ, stdin);
				idx = 0;
				if (len <= 0) {
					return -1;
				}
			}
			return (unsigned char) buf[idx++];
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

	static void mainIO() {
		FastReader in;
		n = in.nextInt();
		m = in.nextInt();
		k = in.nextInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = in.nextInt();
		}
		for (int i = 1; i <= m; i++) {
			query[i].l = in.nextInt();
			query[i].r = in.nextInt();
			query[i].id = i;
		}
		prepare();
		compute();
		for (int i = 1; i <= m; i++) {
			printf("%lld\n", ans[i]);
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code05_XorSequence1::mainIO();
	return 0;
}

#endif
