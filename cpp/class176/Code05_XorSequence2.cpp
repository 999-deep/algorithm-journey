// 异或序列，C++版
// 给定一个长度为n的数组arr，给定一个数字k，一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，有多少子数组的异或和为k，打印其数量
// 0 <= n、m、k、arr[i] <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4462
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 移植说明：原 Java 文件里这段 C++ 是整段注释，本次取消注释并补成可编译文件，
//          去万能头与 using namespace std，包进 struct，逻辑逐行不变

#include <iostream>
#include <algorithm>
#include <cmath>

struct Code05_XorSequence2 {

	struct Query {
		int l, r, id;
	};

	inline static const int MAXN = 100001;
	inline static const int MAXS = 1 << 20;
	inline static int n, m, k;
	inline static int arr[MAXN];
	inline static Query query[MAXN];
	inline static int bi[MAXN];

	inline static int pre[MAXN];
	inline static long long cnt[MAXS];
	inline static long long num;
	inline static long long ans[MAXN];

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
	}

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

	static void mainIO() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		std::cin >> n >> m >> k;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		for (int i = 1; i <= m; i++) {
			std::cin >> query[i].l;
			std::cin >> query[i].r;
			query[i].id = i;
		}
		prepare();
		compute();
		for (int i = 1; i <= m; i++) {
			std::cout << ans[i] << '\n';
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code05_XorSequence2::mainIO();
	return 0;
}

#endif
