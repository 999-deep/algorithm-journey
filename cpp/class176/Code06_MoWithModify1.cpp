// 带修莫队入门题，java版
// 给定一个长度为n的数组arr，一共有m条操作，操作格式如下
// 操作 Q l r     : 打印arr[l..r]范围上有几种不同的数
// 操作 R pos val : 把arr[pos]的值设置成val
// 1 <= n、m <= 2 * 10^5
// 1 <= arr[i]、val <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P1903
//
// C++ 移植说明：
// 1）static 字段改 struct 内 inline static，Comparator 改静态函数
// 2）块长取 n^(2/3)；时间维 moveTime 用「arr 与 update 交换」实现前进/回退
// 3）FastReader 增加 nextChar，对应 Java 的 nextChar；输出 printf

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code06_MoWithModify1 {

	inline static const int MAXN = 200001;
	inline static const int MAXV = 1000001;

	// 每条查询 : jobl、jobr、jobt、id
	struct Query {
		int l, r, t, id;
	};

	// 每条修改 : pos、val
	struct Update {
		int pos, val;
	};

	inline static int n, m;
	inline static int arr[MAXN];
	inline static int bi[MAXN];

	inline static Query query[MAXN];
	inline static Update update[MAXN];
	inline static int cntq, cntu;

	inline static int cnt[MAXV];
	inline static int kind;

	inline static int ans[MAXN];

	// 带修莫队的任务排序
	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		if (bi[a.r] != bi[b.r]) {
			return bi[a.r] < bi[b.r];
		}
		return a.t < b.t;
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

	// jobl..jobr 数组范围
	// tim : 生效或者撤销的修改时间点
	static void moveTime(int jobl, int jobr, int tim) {
		int pos = update[tim].pos;
		int val = update[tim].val;
		if (jobl <= pos && pos <= jobr) {
			del(arr[pos]);
			add(val);
		}
		// 不管生效还是撤销，数据只要在arr和update之间交换即可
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
			ans[id] = kind;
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

		char nextChar() {
			int c;
			do {
				c = readByte();
				if (c == -1) {
					return 0;
				}
			} while (c <= ' ');
			char ret = 0;
			while (c > ' ') {
				ret = (char) c;
				c = readByte();
			}
			return ret;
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
		char op;
		int l, r, pos, val;
		for (int i = 1; i <= m; i++) {
			op = in.nextChar();
			if (op == 'Q') {
				l = in.nextInt();
				r = in.nextInt();
				cntq++;
				query[cntq].l = l;
				query[cntq].r = r;
				query[cntq].t = cntu;
				query[cntq].id = cntq;
			} else {
				pos = in.nextInt();
				val = in.nextInt();
				cntu++;
				update[cntu].pos = pos;
				update[cntu].val = val;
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
	Code06_MoWithModify1::mainIO();
	return 0;
}

#endif
