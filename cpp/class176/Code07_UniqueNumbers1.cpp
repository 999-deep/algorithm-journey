// 区间内只出现一次的数，java版
// 给定一个长度为n的数组arr，一共有m条操作，操作格式如下
// 操作 1 pos val : 把arr[pos]的值设置成val，注意pos和val都是0-based
// 操作 2 l r     : 打印arr[l..r]范围上，出现次数正好为1次的数，有几种，两边都是0-based
// 1 <= n、m、arr[i]、val <= 2 * 10^5
// 测试链接 : https://www.spoj.com/problems/ADAUNIQ/
//
// C++ 移植说明：
// 1）static 字段改 struct 内 inline static，Comparator 改静态函数
// 2）输入下标是 0-based，建 query/update 时统一 +1 转成内部 1-based
// 3）FastReader 用 fread 手写；带修莫队块长 n^(2/3)

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code07_UniqueNumbers1 {

	inline static const int MAXN = 200001;

	struct Query {
		int l, r, t, id;
	};

	struct Update {
		int pos, val;
	};

	inline static int n, m;
	inline static int arr[MAXN];
	inline static Query query[MAXN];
	inline static Update update[MAXN];
	inline static int bi[MAXN];
	inline static int cnt[MAXN];
	inline static int ans[MAXN];
	inline static int cntq, cntu;
	// 窗口内，出现次数正好为1次的数，有几种
	inline static int curCnt;

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		if (bi[a.r] != bi[b.r]) {
			return bi[a.r] < bi[b.r];
		}
		return a.t < b.t;
	}

	static void add(int x) {
		if (cnt[x] == 0) {
			curCnt++;
		} else if (cnt[x] == 1) {
			curCnt--;
		}
		cnt[x]++;
	}

	static void del(int x) {
		cnt[x]--;
		if (cnt[x] == 1) {
			curCnt++;
		} else if (cnt[x] == 0) {
			curCnt--;
		}
	}

	static void moveTime(int jobl, int jobr, int tim) {
		int pos = update[tim].pos;
		int val = update[tim].val;
		if (jobl <= pos && pos <= jobr) {
			del(arr[pos]);
			add(val);
		}
		int tmp = arr[pos];
		arr[pos] = val;
		update[tim].val = tmp;
	}

	static void compute() {
		int winl = 1, winr = 0, wint = 0;
		for (int i = 1; i <= cntq; i++) {
			int jobl = query[i].l;
			int jobr = query[i].r;
			int jobt = query[i].t;
			int id = query[i].id;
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
			while (wint < jobt) {
				moveTime(jobl, jobr, ++wint);
			}
			while (wint > jobt) {
				moveTime(jobl, jobr, wint--);
			}
			ans[id] = curCnt;
		}
	}

	static void prepare() {
		int blen = std::max(1, (int) std::pow(n, 2.0 / 3));
		for (int i = 1; i <= n; i++) {
			bi[i] = (i - 1) / blen + 1;
		}
		std::sort(query + 1, query + cntq + 1, QueryCmp);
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
		for (int i = 1; i <= n; i++) {
			arr[i] = in.nextInt();
		}
		int op, a, b;
		for (int i = 1; i <= m; i++) {
			op = in.nextInt();
			a = in.nextInt();
			b = in.nextInt();
			if (op == 2) {
				cntq++;
				query[cntq].l = a + 1;
				query[cntq].r = b + 1;
				query[cntq].t = cntu;
				query[cntq].id = cntq;
			} else {
				cntu++;
				update[cntu].pos = a + 1;
				update[cntu].val = b;
			}
		}
		prepare();
		compute();
		for (int i = 1; i <= cntq; i++) {
			printf("%d\n", ans[i]);
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code07_UniqueNumbers1::mainIO();
	return 0;
}

#endif
