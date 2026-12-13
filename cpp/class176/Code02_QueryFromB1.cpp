// 小B的询问，java版
// 给定一个长度为n的数组arr，所有数字在[1..k]范围上
// 定义f(i) = i这种数的出现次数的平方
// 一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，打印 f(1) + f(2) + .. + f(k) 的值
// 1 <= n、m、k <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P2709
//
// C++ 移植说明：
// 1）原 Java 的 static 字段改成 struct 内 inline static，方法改 static
// 2）Comparator<int[]> 改成 Query 结构体 + 静态比较函数
// 3）FastReader 用 fread 手写，输出改成 printf
// 4）sum 沿用原 Java 的 int（与 C++ 注释版一致），理论极值见笔记

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code02_QueryFromB1 {

	inline static const int MAXN = 50001;

	struct Query {
		int l, r, id;
	};

	inline static int n, m, k;
	inline static int arr[MAXN];
	// jobl, jobr, 问题id
	inline static Query query[MAXN];

	inline static int bi[MAXN];
	inline static int cnt[MAXN];
	inline static int sum = 0;

	inline static int ans[MAXN];

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
	}

	static void del(int num) {
		sum -= cnt[num] * cnt[num];
		cnt[num]--;
		sum += cnt[num] * cnt[num];
	}

	static void add(int num) {
		sum -= cnt[num] * cnt[num];
		cnt[num]++;
		sum += cnt[num] * cnt[num];
	}

	static void prepare() {
		int blen = (int) std::sqrt(n);
		for (int i = 1; i <= n; i++) {
			bi[i] = (i - 1) / blen + 1;
		}
		std::sort(query + 1, query + m + 1, QueryCmp);
	}

	static void compute() {
		int winl = 1, winr = 0;
		for (int i = 1; i <= m; i++) {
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
			ans[query[i].id] = sum;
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
			printf("%d\n", ans[i]);
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code02_QueryFromB1::mainIO();
	return 0;
}

#endif
