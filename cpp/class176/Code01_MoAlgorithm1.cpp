// 普通莫队入门题，java版
// 给定一个长度为n的数组arr，一共有q条查询，格式如下
// 查询 l r : 打印arr[l..r]范围上有几种不同的数字
// 1 <= n <= 3 * 10^4
// 1 <= arr[i] <= 10^6
// 1 <= q <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/SP3267
// 测试链接 : https://www.spoj.com/problems/DQUERY/
//
// C++ 移植说明：
// 1）原 Java 的类内 static 字段改成 struct 内 inline static，方法改 static
// 2）Comparator<int[]> 改成 Query 结构体 + 静态比较函数，query 仍从 1 开始
// 3）FastReader 保留原意，用 fread 手写；输出改成 printf
// 4）原注释里“提交时把类名改成 Main”只针对 Java，C++ 保留 struct 名

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code01_MoAlgorithm1 {

	inline static const int MAXN = 30001;
	inline static const int MAXV = 1000001;
	inline static const int MAXQ = 200001;

	struct Query {
		int l, r, id;
	};

	inline static int n, q;
	inline static int arr[MAXN];
	// jobl, jobr, 问题id
	inline static Query query[MAXQ];

	inline static int bi[MAXN];
	inline static int cnt[MAXV];
	inline static int kind = 0;

	inline static int ans[MAXQ];

	// 普通莫队经典排序
	static bool QueryCmp1(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
	}

	// 普通莫队奇偶排序
	static bool QueryCmp2(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		if ((bi[a.l] & 1) == 1) {
			return a.r < b.r;
		} else {
			return a.r > b.r;
		}
	}

	static void del(int num) {
		if (--cnt[num] == 0) {
			kind--;
		}
	}

	static void add(int num) {
		if (++cnt[num] == 1) {
			kind++;
		}
	}

	static void prepare() {
		int blen = (int) std::sqrt(n);
		for (int i = 1; i <= n; i++) {
			bi[i] = (i - 1) / blen + 1;
		}
		// std::sort(query + 1, query + q + 1, QueryCmp1);
		std::sort(query + 1, query + q + 1, QueryCmp2);
	}

	static void compute() {
		int winl = 1, winr = 0;
		for (int i = 1; i <= q; i++) {
			int jobl = query[i].l;
			int jobr = query[i].r;
			while (winl > jobl) {
				add(arr[--winl]);
			}
			while (winr < jobr) {
				add(arr[++winr]);
			}
			while (winl < jobl) {
				del(arr[winl++]);
			}
			while (winr > jobr) {
				del(arr[winr--]);
			}
			ans[query[i].id] = kind;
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
		for (int i = 1; i <= n; i++) {
			arr[i] = in.nextInt();
		}
		q = in.nextInt();
		for (int i = 1; i <= q; i++) {
			query[i].l = in.nextInt();
			query[i].r = in.nextInt();
			query[i].id = i;
		}
		prepare();
		compute();
		for (int i = 1; i <= q; i++) {
			printf("%d\n", ans[i]);
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code01_MoAlgorithm1::mainIO();
	return 0;
}

#endif
