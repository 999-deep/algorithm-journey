// 大爷的字符串题，C++版
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，众数出现了几次，打印次数的相反数
// 1 <= n、m <= 2 * 10^5
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3709
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 移植说明：原 Java 文件里这段 C++ 是整段注释，本次取消注释并补成可编译文件，
//          去万能头与 using namespace std，包进 struct，逻辑逐行不变

#include <iostream>
#include <algorithm>
#include <cmath>

struct Code04_BloodyString2 {

	struct Query {
		int l, r, id;
	};

	inline static const int MAXN = 200001;
	inline static int n, m;
	inline static int arr[MAXN];
	inline static int sorted[MAXN];
	inline static Query query[MAXN];
	inline static int bi[MAXN];

	inline static int cnt1[MAXN];
	inline static int cnt2[MAXN];
	inline static int maxCnt = 0;

	inline static int ans[MAXN];

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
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

	static void del(int num) {
		if (cnt1[num] == maxCnt && cnt2[cnt1[num]] == 1) {
			maxCnt--;
		}
		cnt2[cnt1[num]]--;
		cnt1[num]--;
		cnt2[cnt1[num]]++;
	}

	static void add(int num) {
		cnt2[cnt1[num]]--;
		cnt1[num]++;
		cnt2[cnt1[num]]++;
		maxCnt = std::max(maxCnt, cnt1[num]);
	}

	static void prepare() {
		for (int i = 1; i <= n; i++) {
			sorted[i] = arr[i];
		}
		std::sort(sorted + 1, sorted + n + 1);
		int len = 1;
		for (int i = 2; i <= n; i++) {
			if (sorted[len] != sorted[i]) {
				sorted[++len] = sorted[i];
			}
		}
		for (int i = 1; i <= n; i++) {
			arr[i] = kth(len, arr[i]);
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
			ans[query[i].id] = maxCnt;
		}
	}

	static void mainIO() {
		std::ios::sync_with_stdio(false);
		std::cin.tie(nullptr);
		std::cin >> n >> m;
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
			std::cout << -ans[i] << '\n';
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code04_BloodyString2::mainIO();
	return 0;
}

#endif
