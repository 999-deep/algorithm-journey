// 小Z的袜子，C++版
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，随机选不同位置的两个数，打印数值相同的概率
//            概率用分数的形式表达，并且约分到最简的形式
// 1 <= n、m、arr[i] <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P1494
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 移植说明：原 Java 文件里这段 C++ 是整段注释，本次取消注释并补成可编译文件，
//          去万能头与 using namespace std，包进 struct，逻辑逐行不变

#include <iostream>
#include <algorithm>
#include <cmath>

struct Code03_SockFromZ2 {

	struct Query {
		int l, r, id;
	};

	inline static const int MAXN = 50001;
	inline static int n, m;
	inline static int arr[MAXN];
	inline static Query query[MAXN];

	inline static int bi[MAXN];
	inline static int cnt[MAXN];
	inline static long long sum = 0;
	inline static long long ans1[MAXN];
	inline static long long ans2[MAXN];

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
	}

	static long long gcd(long long a, long long b) {
		return b == 0 ? a : gcd(b, a % b);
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
			if (jobl == jobr) {
				ans1[id] = 0;
				ans2[id] = 1;
			} else {
				ans1[id] = sum - (jobr - jobl + 1);
				ans2[id] = 1LL * (jobr - jobl + 1) * (jobr - jobl);
				long long g = gcd(ans1[id], ans2[id]);
				ans1[id] /= g;
				ans2[id] /= g;
			}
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
			std::cout << ans1[i] << '/' << ans2[i] << '\n';
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code03_SockFromZ2::mainIO();
	return 0;
}

#endif
