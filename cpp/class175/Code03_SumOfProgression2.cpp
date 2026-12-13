// 等差数列求和，C++版
// 一共有t组测试，每组测试遵循同样的设定
// 给定一个长度为n的数组arr，接下来有q条查询，查询格式如下
// 查询 s d k : arr[s]作为第1项、arr[s + 1d]作为第2项、arr[s + 2d]作为第3项...
//             每项的值 * 项的编号，一共k项都累加起来，打印累加和
// 1 <= n <= 10^5
// 1 <= q <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1921F
// 测试链接 : https://codeforces.com/problemset/problem/1921/F
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：这是原 Java 文件里被注释掉的那段 C++ 放开后整理的版本
// 1）只用 cin / cout，靠 sync_with_stdio(false) 提速
// 2）数组布局、函数名、函数体与 java 版逐行对应，答案口径完全一致

#include <iostream>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 401;

int t, n, q, blen;

int arr[MAXN];

long long f[MAXB][MAXN];

long long g[MAXB][MAXN];

long long query(int s, int d, int k) {
	long long ans = 0;
	if (d <= blen) {
		ans = g[d][s];
		if (s + d * k <= n) {
			ans -= g[d][s + d * k] + f[d][s + d * k] * k;
		}
	} else {
		for (int i = 1; i <= k; i++) {
			ans += 1LL * arr[s + (i - 1) * d] * i;
		}
	}
	return ans;
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	for (int d = 1; d <= blen; d++) {
		for (int i = n; i >= 1; i--) {
			f[d][i] = arr[i] + (i + d > n ? 0 : f[d][i + d]);
		}
	}
	for (int d = 1; d <= blen; d++) {
		for (int i = n; i >= 1; i--) {
			g[d][i] = f[d][i] + (i + d > n ? 0 : g[d][i + d]);
		}
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> t;
	for (int c = 1; c <= t; c++) {
		std::cin >> n >> q;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		prepare();
		for (int i = 1, s, d, k; i <= q; i++) {
			std::cin >> s >> d >> k;
			std::cout << query(s, d, k) << '\n';
		}
	}
	return 0;
}

#endif
