// Give Away，C++版
// 给定一个长度为n的数组arr，接下来有m条操作，每条操作是如下两种类型中的一种
// 操作 0 a b c : 打印arr[a..b]范围上>=c的数字个数
// 操作 1 a b   : 把arr[a]的值改成b
// 1 <= n <= 5 * 10^5
// 1 <= m <= 10^5
// 1 <= 数组中的值 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/SP18185
// 测试链接 : https://www.spoj.com/problems/GIVEAWAY
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：这是原 Java 文件里被注释掉的那段 C++ 放开后整理的版本
// 1）只用 cin / cout，靠 sync_with_stdio(false) 提速，不再手写快读
// 2）数组布局、函数名、函数体与 java 版逐行对应，答案口径完全一致

#include <iostream>
#include <cmath>
#include <algorithm>

const int MAXN = 500001;

const int MAXB = 1001;

int n, m;

int arr[MAXN];

int sortv[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

void build() {
	blen = (int) std::sqrt((double) n);
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
	}
	for (int i = 1; i <= n; i++) {
		sortv[i] = arr[i];
	}
	for (int i = 1; i <= bnum; i++) {
		std::sort(sortv + bl[i], sortv + br[i] + 1);
	}
}

int getCnt(int i, int v) {
	int l = bl[i], r = br[i], mid, ans = 0;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (sortv[mid] >= v) {
			ans += r - mid + 1;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	return ans;
}

int query(int l, int r, int v) {
	int ans = 0;
	if (bi[l] == bi[r]) {
		for (int i = l; i <= r; i++) {
			if (arr[i] >= v) {
				ans++;
			}
		}
	} else {
		for (int i = l; i <= br[bi[l]]; i++) {
			if (arr[i] >= v) {
				ans++;
			}
		}
		for (int i = bl[bi[r]]; i <= r; i++) {
			if (arr[i] >= v) {
				ans++;
			}
		}
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			ans += getCnt(i, v);
		}
	}
	return ans;
}

void update(int i, int v) {
	int l = bl[bi[i]];
	int r = br[bi[i]];
	arr[i] = v;
	for (int j = l; j <= r; j++) {
		sortv[j] = arr[j];
	}
	std::sort(sortv + l, sortv + r + 1);
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	build();
	std::cin >> m;
	int op, a, b, c;
	for (int i = 1; i <= m; i++) {
		std::cin >> op >> a >> b;
		if (op == 0) {
			std::cin >> c;
			std::cout << query(a, b, c) << '\n';
		} else {
			update(a, b);
		}
	}
	return 0;
}

#endif