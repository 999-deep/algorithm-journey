// 区间内只出现一次的数，C++版
// 给定一个长度为n的数组arr，一共有m条操作，操作格式如下
// 操作 1 pos val : 把arr[pos]的值设置成val，注意pos和val都是0-based
// 操作 2 l r     : 打印arr[l..r]范围上，出现次数正好为1次的数，有几种，两边都是0-based
// 1 <= n、m、arr[i]、val <= 2 * 10^5
// 测试链接 : https://www.spoj.com/problems/ADAUNIQ/
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 移植说明：原 Java 文件里这段 C++ 是整段注释，本次取消注释并补成可编译文件，
//          去万能头与 using namespace std，包进 struct，逻辑逐行不变

#include <iostream>
#include <algorithm>
#include <cmath>

struct Code07_UniqueNumbers2 {

	struct Query {
		int l, r, t, id;
	};

	struct Update {
		int pos, val;
	};

	inline static const int MAXN = 200001;
	inline static int n, m;
	inline static int arr[MAXN];
	inline static Query query[MAXN];
	inline static Update update[MAXN];
	inline static int bi[MAXN];
	inline static int cnt[MAXN];
	inline static int ans[MAXN];
	inline static int cntq, cntu;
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

	static void mainIO() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		std::cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		int op, a, b;
		for (int i = 1; i <= m; i++) {
			std::cin >> op >> a >> b;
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
			std::cout << ans[i] << '\n';
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code07_UniqueNumbers2::mainIO();
	return 0;
}

#endif
