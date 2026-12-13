// 普通莫队入门题，C++版
// 给定一个长度为n的数组arr，一共有q条查询，格式如下
// 查询 l r : 打印arr[l..r]范围上有几种不同的数字
// 1 <= n <= 3 * 10^4
// 1 <= arr[i] <= 10^6
// 1 <= q <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/SP3267
// 测试链接 : https://www.spoj.com/problems/DQUERY/
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 移植说明：原 Java 文件里这段 C++ 是整段注释，本次取消注释并补成可编译文件；
//          按仓库规范去掉万能头与 using namespace std，代码包进 struct，
//          逻辑与注释版逐行一致

#include <iostream>
#include <algorithm>
#include <cmath>

struct Code01_MoAlgorithm2 {

	struct Query {
		int l, r, id;
	};

	inline static const int MAXN = 30001;
	inline static const int MAXV = 1000001;
	inline static const int MAXQ = 200001;
	inline static int n, q;
	inline static int arr[MAXN];
	inline static Query query[MAXQ];

	inline static int bi[MAXN];
	inline static int cnt[MAXV];
	inline static int kind = 0;

	inline static int ans[MAXQ];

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

	static void mainIO() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		std::cin >> n;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		std::cin >> q;
		for (int i = 1; i <= q; i++) {
			std::cin >> query[i].l;
			std::cin >> query[i].r;
			query[i].id = i;
		}
		prepare();
		compute();
		for (int i = 1; i <= q; i++) {
			std::cout << ans[i] << '\n';
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code01_MoAlgorithm2::mainIO();
	return 0;
}

#endif
