// 机器学习，java版
// 给定一个长度为n的数组arr，一共有m条操作，操作格式如下
// 操作 1 l r : 只看arr[l..r]范围，每种数都有一个出现次数
//             把这些出现次数看成集合，打印集合中没出现过的最小正数，注意l、r是1-based
// 操作 2 pos val : 把arr[pos]的值设置成val，pos是1-based
// 1 <= n、m <= 10^5
// 1 <= arr[i]、val <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/CF940F
//
// C++ 移植说明：
// 1）static 字段改 struct 内 inline static，Comparator 改静态函数
// 2）离散化要同时收集 arr 的初值、所有修改操作的 val，再去重二分
// 3）带修莫队块长 n^(2/3)；答案用 cnt2 从 1 开始扫（均摊 O(√n)）

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code08_MachineLearning1 {

	inline static const int MAXN = 100001;

	struct Query {
		int l, r, t, id;
	};

	struct Update {
		int pos, val;
	};

	inline static int n, m;
	inline static int arr[MAXN];
	inline static int sorted[MAXN << 1];
	inline static Query query[MAXN];
	inline static Update update[MAXN];
	inline static int bi[MAXN];

	// cnt1[i] = j，表示窗口内，数字i出现了j次
	// cnt2[i] = j，表示窗口内，出现了i次的数，有j种
	inline static int cnt1[MAXN << 1];
	inline static int cnt2[MAXN];
	inline static int ans[MAXN];
	inline static int cntq, cntu;

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		if (bi[a.r] != bi[b.r]) {
			return bi[a.r] < bi[b.r];
		}
		return a.t < b.t;
	}

	static int kth(int len, int num) {
		int left = 1, right = len, mid, ret = 0;
		while (left <= right) {
			mid = (left + right) >> 1;
			if (sorted[mid] <= num) {
				ret = mid;
				left = mid + 1;
			} else {
				right = mid - 1;
			}
		}
		return ret;
	}

	static void add(int num) {
		cnt2[cnt1[num]]--;
		cnt1[num]++;
		cnt2[cnt1[num]]++;
	}

	static void del(int num) {
		cnt2[cnt1[num]]--;
		cnt1[num]--;
		cnt2[cnt1[num]]++;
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
			// 看似暴力，其实均摊是O(√n)
			int ret = 1;
			while (ret <= n && cnt2[ret] > 0) {
				ret++;
			}
			ans[id] = ret;
		}
	}

	static void prepare() {
		int len = 0;
		for (int i = 1; i <= n; i++) {
			sorted[++len] = arr[i];
		}
		for (int i = 1; i <= cntu; i++) {
			sorted[++len] = update[i].val;
		}
		std::sort(sorted + 1, sorted + len + 1);
		int sz = 1;
		for (int i = 2; i <= len; i++) {
			if (sorted[sz] != sorted[i]) {
				sorted[++sz] = sorted[i];
			}
		}
		for (int i = 1; i <= n; i++) {
			arr[i] = kth(sz, arr[i]);
		}
		for (int i = 1; i <= cntu; i++) {
			update[i].val = kth(sz, update[i].val);
		}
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
			if (op == 1) {
				cntq++;
				query[cntq].l = a;
				query[cntq].r = b;
				query[cntq].t = cntu;
				query[cntq].id = cntq;
			} else {
				cntu++;
				update[cntu].pos = a;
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
	Code08_MachineLearning1::mainIO();
	return 0;
}

#endif
