// 最少划分，C++版
// 给定一个长度为n的数组arr，考虑如下问题的解
// 数组arr划分成若干段子数组，保证每段不同数字的种类 <= k，返回至少划分成几段
// 打印k = 1, 2, 3..n时，所有的答案
// 1 <= arr[i] <= n <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF786C
// 测试链接 : https://codeforces.com/problemset/problem/786/C
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：这是原 Java 文件里被注释掉的那段 C++ 放开后整理的版本
// 1）只用 cin / cout，靠 sync_with_stdio(false) 提速
// 2）数组布局、函数名、函数体与 java 版逐行对应，答案口径完全一致
// 3）唯一差别：这里沿用注释版的 blen = sqrt(n * log2(n))，java 版是数 log2n 再乘

#include <iostream>
#include <cmath>
#include <algorithm>

const int MAXN = 100001;

int n, blen;

int arr[MAXN];

bool vis[MAXN];

int ans[MAXN];

int query(int limit) {
	int kind = 0, cnt = 0, start = 1;
	for (int i = 1; i <= n; i++) {
		if (!vis[arr[i]]) {
			kind++;
			if (kind > limit) {
				cnt++;
				for (int j = start; j < i; j++) {
					vis[arr[j]] = false;
				}
				start = i;
				kind = 1;
			}
			vis[arr[i]] = true;
		}
	}
	if (kind > 0) {
		cnt++;
		for (int j = start; j <= n; j++) {
			vis[arr[j]] = false;
		}
	}
	return cnt;
}

int jump(int l, int r, int curAns) {
	int find = l;
	while (l <= r) {
		int mid = (l + r) >> 1;
		int check = query(mid);
		if (check < curAns) {
			r = mid - 1;
		} else if (check > curAns) {
			l = mid + 1;
		} else {
			find = mid;
			l = mid + 1;
		}
	}
	return find + 1;
}

void compute() {
	for (int i = 1; i <= blen; i++) {
		ans[i] = query(i);
	}
	for (int i = blen + 1; i <= n; i = jump(i, n, ans[i])) {
		ans[i] = query(i);
	}
}

void prepare() {
	blen = std::max(1, (int) std::sqrt((double) n * std::log2((double) n)));
	std::fill(ans + 1, ans + n + 1, -1);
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
	compute();
	for (int i = 1; i <= n; i++) {
		if (ans[i] == -1) {
			ans[i] = ans[i - 1];
		}
		std::cout << ans[i] << ' ';
	}
	std::cout << '\n';
	return 0;
}

#endif
