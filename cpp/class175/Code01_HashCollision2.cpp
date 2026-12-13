// 哈希冲突，C++版
// 给定一个长度为n的数组arr，接下来有m条操作，操作格式如下
// 操作 A x y : 下标 % x == y，符合要求的下标，把对应的值累加起来，打印结果
// 操作 C x y : arr[x]的值改成y
// 1 <= n、m <= 1.5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3396
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：这是原 Java 文件里被注释掉的那段 C++ 放开后整理的版本
// 1）只用 cin / cout，靠 sync_with_stdio(false) 提速
// 2）数组布局、函数名、函数体与 java 版逐行对应，答案口径完全一致

#include <iostream>
#include <cmath>

const int MAXN = 150001;

const int MAXB = 401;

int n, m, blen;

int arr[MAXN];

long long dp[MAXB][MAXB];

long long query(int x, int y) {
	if (x <= blen) {
		return dp[x][y];
	}
	long long ans = 0;
	for (int i = y; i <= n; i += x) {
		ans += arr[i];
	}
	return ans;
}

void update(int i, int v) {
	int delta = v - arr[i];
	arr[i] = v;
	for (int x = 1; x <= blen; x++) {
		dp[x][i % x] += delta;
	}
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	for (int x = 1; x <= blen; x++) {
		for (int i = 1; i <= n; i++) {
			dp[x][i % x] += arr[i];
		}
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	prepare();
	char op;
	int x, y;
	for (int i = 1; i <= m; i++) {
		std::cin >> op >> x >> y;
		if (op == 'A') {
			std::cout << query(x, y) << '\n';
		} else {
			update(x, y);
		}
	}
	return 0;
}

#endif
