// 打印所有合法数，C++版 -> C++17版（二版：std::bitset + cin/cout，逻辑同 java 版）
// 一个长度为n的序列，一开始所有值都是0
// 一共有q条操作，每条操作为 l r k : 序列[l..r]范围上，每个数字加k
// 你可以随意选择操作来执行，但是每条操作只能执行一次
// 如果你能让序列中的最大值正好为v，那么v就算一个合法数
// 打印1~n范围内有多少合法数，并且从小到大打印所有的合法数
// 1 <= k <= n、q <= 10^4
// 测试链接 : https://www.luogu.com.cn/problem/CF981E
// 测试链接 : https://codeforces.com/problemset/problem/981/E

#include <iostream>
#include <bitset>
#include <algorithm>

const int MAXN = 10001;
const int MAXT = 500001;
const int BIT = 10000;
const int DEEP = 20;

typedef std::bitset<BIT + 1> bs;

int n, q;
int head[MAXN << 2];
int nxt[MAXT];
int to[MAXT];
int cnt = 0;

bs dp;
bs backup[DEEP];
bs ans;

void init() {
	cnt = 0;
	std::fill(head, head + (MAXN << 2), 0);
	dp.reset();
	ans.reset();
	for (int i = 0; i < DEEP; i++) {
		backup[i].reset();
	}
}

void addEdge(int i, int v) {
	nxt[++cnt] = head[i];
	to[cnt] = v;
	head[i] = cnt;
}

void add(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		addEdge(i, jobv);
	} else {
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			add(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
	}
}

void dfs(int l, int r, int i, int dep) {
	backup[dep] = dp;
	for (int e = head[i]; e > 0; e = nxt[e]) {
		dp |= dp << to[e];
	}
	if (l == r) {
		ans |= dp;
	} else {
		int mid = (l + r) >> 1;
		dfs(l, mid, i << 1, dep + 1);
		dfs(mid + 1, r, i << 1 | 1, dep + 1);
	}
	dp = backup[dep];
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n >> q;
	for (int i = 1; i <= q; i++) {
		int l, r, k;
		std::cin >> l >> r >> k;
		add(l, r, k, 1, n, 1);
	}
	dp[0] = 1;
	dfs(1, n, 1, 1);
	int ansCnt = 0;
	for (int i = 1; i <= n; i++) {
		if (ans[i] == 1) {
			ansCnt++;
		}
	}
	std::cout << ansCnt << '\n';
	for (int i = 1; i <= n; i++) {
		if (ans[i] == 1) {
			std::cout << i << ' ';
		}
	}
	std::cout << '\n';
	return 0;
}

#endif
