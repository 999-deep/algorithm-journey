// 小B的询问，C++版
// 给定一个长度为n的数组arr，所有数字在[1..k]范围上
// 定义f(i) = i这种数的出现次数的平方
// 一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，打印 f(1) + f(2) + .. + f(k) 的值
// 1 <= n、m、k <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P2709
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 移植说明：原 Java 文件里这段 C++ 是整段注释，本次取消注释并补成可编译文件，
//          去掉万能头与 using namespace std，包进 struct，逻辑逐行不变

#include <iostream>
#include <algorithm>
#include <cmath>

struct Code02_QueryFromB2 {

	struct Query {
		int l, r, id;
	};

	inline static const int MAXN = 50001;
	inline static int n, m, k;
	inline static int arr[MAXN];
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
	Code02_QueryFromB2::mainIO();
	return 0;
}

#endif
