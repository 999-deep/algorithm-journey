// 由乃打扑克，C++版
// 给定一个长度为n的数组arr，接下来有m条操作，操作类型如下
// 操作 1 l r v : 查询arr[l..r]范围上，第v小的数
// 操作 2 l r v : arr[l..r]范围上每个数加v，v可能是负数
// 1 <= n、m <= 10^5
// -2 * 10^4 <= 数组中的值 <= +2 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P5356
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// C++ 移植说明：
// 1）原版注释里的 #include <bits/stdc++.h> 换成显式头文件
// 2）（修正原版 bug：块长可能为 0）
//    blen = (int) sqrt(n / 2)，n = 1 时为 0，(i - 1) / blen 除零，
//    而题面允许 n = 1（样例就是 n = 1），这里 max(1, ...) 兜底
// 3）输入输出保持原版的 cin / cout（sync_with_stdio(false) + tie(nullptr)）

#include <iostream>
#include <algorithm>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 1001;

int n, m;

int arr[MAXN];

int sortv[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

int lazy[MAXB];

void init() {
	for (int i = 0; i < MAXB; i++) {
		lazy[i] = 0;
	}
}

void innerAdd(int l, int r, int v) {
	for (int i = l; i <= r; i++) {
		arr[i] += v;
	}
	for (int i = bl[bi[l]]; i <= br[bi[l]]; i++) {
		sortv[i] = arr[i];
	}
	std::sort(sortv + bl[bi[l]], sortv + br[bi[l]] + 1);
}

void add(int l, int r, int v) {
	if (bi[l] == bi[r]) {
		innerAdd(l, r, v);
	} else {
		innerAdd(l, br[bi[l]], v);
		innerAdd(bl[bi[r]], r, v);
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			lazy[i] += v;
		}
	}
}

int getMin(int l, int r) {
	int lb = bi[l], rb = bi[r], ans = 10000000;
	if (lb == rb) {
		for (int i = l; i <= r; i++) {
			ans = std::min(ans, arr[i] + lazy[lb]);
		}
	} else {
		for (int i = l; i <= br[lb]; i++) {
			ans = std::min(ans, arr[i] + lazy[lb]);
		}
		for (int i = bl[rb]; i <= r; i++) {
			ans = std::min(ans, arr[i] + lazy[rb]);
		}
		for (int i = lb + 1; i <= rb - 1; i++) {
			ans = std::min(ans, sortv[bl[i]] + lazy[i]);
		}
	}
	return ans;
}

int getMax(int l, int r) {
	int lb = bi[l], rb = bi[r], ans = -10000000;
	if (lb == rb) {
		for (int i = l; i <= r; i++) {
			ans = std::max(ans, arr[i] + lazy[lb]);
		}
	} else {
		for (int i = l; i <= br[lb]; i++) {
			ans = std::max(ans, arr[i] + lazy[lb]);
		}
		for (int i = bl[rb]; i <= r; i++) {
			ans = std::max(ans, arr[i] + lazy[rb]);
		}
		for (int i = lb + 1; i <= rb - 1; i++) {
			ans = std::max(ans, sortv[br[i]] + lazy[i]);
		}
	}
	return ans;
}

int blockCnt(int i, int v) {
	v -= lazy[i];
	int l = bl[i], r = br[i];
	if (sortv[l] > v) {
		return 0;
	}
	if (sortv[r] <= v) {
		return r - l + 1;
	}
	int find = l;
	while (l <= r) {
		int m = (l + r) >> 1;
		if (sortv[m] <= v) {
			find = m;
			l = m + 1;
		} else {
			r = m - 1;
		}
	}
	return find - bl[i] + 1;
}

int getCnt(int l, int r, int v) {
	int lb = bi[l], rb = bi[r], ans = 0;
	if (lb == rb) {
		for (int i = l; i <= r; i++) {
			if (arr[i] + lazy[lb] <= v) {
				ans++;
			}
		}
	} else {
		for (int i = l; i <= br[lb]; i++) {
			if (arr[i] + lazy[lb] <= v) {
				ans++;
			}
		}
		for (int i = bl[rb]; i <= r; i++) {
			if (arr[i] + lazy[rb] <= v) {
				ans++;
			}
		}
		for (int i = lb + 1; i <= rb - 1; i++) {
			ans += blockCnt(i, v);
		}
	}
	return ans;
}

int query(int l, int r, int k) {
	if (k < 1 || k > r - l + 1) {
		return -1;
	}
	int minv = getMin(l, r);
	int maxv = getMax(l, r);
	int ans = -1;
	while (minv <= maxv) {
		int midv = minv + (maxv - minv) / 2;
		if (getCnt(l, r, midv) >= k) {
			ans = midv;
			maxv = midv - 1;
		} else {
			minv = midv + 1;
		}
	}
	return ans;
}

void prepare() {
	blen = std::max(1, (int) std::sqrt(n / 2));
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

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	init();
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	prepare();
	for (int i = 1, op, l, r, v; i <= m; i++) {
		std::cin >> op >> l >> r >> v;
		if (op == 1) {
			std::cout << query(l, r, v) << '\n';
		} else {
			add(l, r, v);
		}
	}
	return 0;
}

#endif