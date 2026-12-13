// 数组查询，C++版
// 给定一个长度为n的数组arr，接下来有q条查询，查询格式如下
// 查询 p k : p 不断变成 p + arr[p] + k，直到 p > n 停止，打印操作次数
// 1 <= n、q <= 10 ^ 5
// 1 <= arr[i] <= n
// 测试链接 : https://www.luogu.com.cn/problem/CF797E
// 测试链接 : https://codeforces.com/problemset/problem/797/E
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

int n, q, blen;

int arr[MAXN];

int dp[MAXN][MAXB];

int query(int p, int k) {
	if (k <= blen) {
		return dp[p][k];
	}
	int ans = 0;
	while (p <= n) {
		ans++;
		p += arr[p] + k;
	}
	return ans;
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	for (int p = n; p >= 1; p--) {
		for (int k = 1; k <= blen; k++) {
			dp[p][k] = 1 + (p + arr[p] + k > n ? 0 : dp[p + arr[p] + k][k]);
		}
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	prepare();
	std::cin >> q;
	for (int i = 1, p, k; i <= q; i++) {
		std::cin >> p >> k;
		std::cout << query(p, k) << '\n';
	}
	return 0;
}

#endif
