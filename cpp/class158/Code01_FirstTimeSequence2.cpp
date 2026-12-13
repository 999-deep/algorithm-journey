// 第一次出现位置的序列，C++版
// 给定一个长度为n的数组arr，下标1~n，一共有m条查询，每条查询格式如下
// l r : arr[l..r]范围上，每个数第一次出现的位置，把这些位置组成一个序列
//       假设该范围有s种不同的数，那么序列长度为s
//       打印该序列第s/2个位置(向上取整)，对应arr的什么位置
// 题目有强制在线的要求，上一次打印的答案为lastAns，初始时lastAns = 0
// 每次给定的l和r，按照如下方式得到真实的l和r，查询完成后更新lastAns
// a = (给定l + lastAns) % n + 1
// b = (给定r + lastAns) % n + 1
// 真实l = min(a, b)
// 真实r = max(a, b)
// 1 <= n、m <= 2 * 10^5    0 <= arr[i] <= 2 * 10^5
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=5919
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      另外按规范去掉了万能头、去掉了 using namespace std、把 memset 挪进 init()，
//      节点数上限从 37 倍放大到 41 倍（最坏情况整个数组只有一种数，详见
//      Code01_FirstTimeSequence1.cpp 里的说明）

#include <cstdio>
#include <iostream>
#include <algorithm>

const int MAXN = 200002;
const int MAXT = MAXN * 41;
int cases, n, m;
int arr[MAXN];
int pos[MAXN];
int root[MAXN];
int ls[MAXT];
int rs[MAXT];
int firstSize[MAXT];
int cnt;

void init() {
	cnt = 0;
	std::fill(pos, pos + MAXN, 0);
}

int build(int l, int r) {
	int rt = ++cnt;
	if (l < r) {
		int mid = (l + r) / 2;
		ls[rt] = build(l, mid);
		rs[rt] = build(mid + 1, r);
	}
	firstSize[rt] = 0;
	return rt;
}

int update(int jobi, int jobv, int l, int r, int i) {
	int rt = ++cnt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	firstSize[rt] = firstSize[i] + jobv;
	if (l == r) {
		return rt;
	}
	int mid = (l + r) / 2;
	if (jobi <= mid) {
		ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
	} else {
		rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
	}
	return rt;
}

int querySize(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return firstSize[i];
	}
	int mid = (l + r) / 2;
	int ans = 0;
	if (jobl <= mid) {
		ans += querySize(jobl, jobr, l, mid, ls[i]);
	}
	if (jobr > mid) {
		ans += querySize(jobl, jobr, mid + 1, r, rs[i]);
	}
	return ans;
}

int queryKth(int jobk, int l, int r, int i) {
	if (l == r) {
		return l;
	}
	int mid = (l + r) / 2;
	int lsize = firstSize[ls[i]];
	if (lsize >= jobk) {
		return queryKth(jobk, l, mid, ls[i]);
	} else {
		return queryKth(jobk - lsize, mid + 1, r, rs[i]);
	}
}

void prepare() {
	root[n + 1] = build(1, n);
	for (int i = n; i >= 1; i--) {
		if (pos[arr[i]] == 0) {
			root[i] = update(i, 1, 1, n, root[i + 1]);
		} else {
			root[i] = update(pos[arr[i]], -1, 1, n, root[i + 1]);
			root[i] = update(i, 1, 1, n, root[i]);
		}
		pos[arr[i]] = i;
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> cases;
	for (int t = 1; t <= cases; t++) {
		std::cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			std::cin >> arr[i];
		}
		init();
		prepare();
		std::cout << "Case #" << t << ":";
		for (int i = 1, a, b, l, r, k, lastAns = 0; i <= m; i++) {
			std::cin >> l >> r;
			a = (l + lastAns) % n + 1;
			b = (r + lastAns) % n + 1;
			l = std::min(a, b);
			r = std::max(a, b);
			k = (querySize(l, r, 1, n, root[l]) + 1) / 2;
			lastAns = queryKth(k, 1, n, root[l]);
			std::cout << " " << lastAns;
		}
		std::cout << "\n";
	}
	return 0;
}

#endif