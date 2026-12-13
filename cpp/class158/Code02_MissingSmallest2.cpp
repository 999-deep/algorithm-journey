// 区间内没有出现的最小自然数，C++版
// 给定一个长度为n的数组arr，下标1~n，一共有m条查询
// 每条查询 l r : 打印arr[l..r]内没有出现过的最小自然数，注意0是自然数
// 请用在线算法解决该问题，因为可以设计强制在线的要求，让离线算法失效
// 1 <= n、m <= 2 * 10^5
// 0 <= arr[i] <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4137
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std、把清空挪进 init()

#include <iostream>
#include <algorithm>

const int MAXN = 200001;
const int MAXT = MAXN * 22;
int n, m;
int arr[MAXN];
int root[MAXN];
int ls[MAXT];
int rs[MAXT];
int lateLeft[MAXT];
int cnt;

void init() {
	cnt = 0;
}

int build(int l, int r) {
	int rt = ++cnt;
	lateLeft[rt] = 0;
	if (l < r) {
		int mid = (l + r) / 2;
		ls[rt] = build(l, mid);
		rs[rt] = build(mid + 1, r);
	}
	return rt;
}

int update(int jobi, int jobv, int l, int r, int i) {
	int rt = ++cnt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	lateLeft[rt] = lateLeft[i];
	if (l == r) {
		lateLeft[rt] = jobv;
	} else {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
		} else {
			rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
		}
		lateLeft[rt] = std::min(lateLeft[ls[rt]], lateLeft[rs[rt]]);
	}
	return rt;
}

int query(int pos, int l, int r, int i) {
	if (l == r) {
		return l;
	}
	int mid = (l + r) / 2;
	if (lateLeft[ls[i]] < pos) {
		return query(pos, l, mid, ls[i]);
	} else {
		return query(pos, mid + 1, r, rs[i]);
	}
}

void prepare() {
	root[0] = build(0, n);
	for (int i = 1; i <= n; i++) {
		if (arr[i] > n || arr[i] < 0) {
			root[i] = root[i - 1];
		} else {
			root[i] = update(arr[i], i, 0, n, root[i - 1]);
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
	init();
	prepare();
	for (int i = 1, l, r; i <= m; i++) {
		std::cin >> l >> r;
		std::cout << query(l, 0, n, root[r]) << "\n";
	}
	return 0;
}

#endif