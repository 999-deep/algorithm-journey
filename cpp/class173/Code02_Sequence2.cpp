// 序列，C++版
// 给定一个长度为n的数组arr，初始时刻认为是第0秒
// 接下来发生m条操作，第i条操作发生在第i秒，操作类型如下
// 操作 1 l r v : arr[l..r]范围上每个数加v，v可能是负数
// 操作 2 x v   : 不包括当前这一秒，查询过去多少秒内，arr[x] >= v
// 2 <= n、m <= 10^5
// -10^9 <= 数组中的值 <= +10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3863
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// C++ 移植说明：
// 1）原版注释里的 #include <bits/stdc++.h> 换成显式头文件
// 2）原版是结构体 Event + EventCmp，这里保留同样写法，与 java 版逻辑逐行对应
// 3）1.cpp 里用 std::stable_sort 保证稳定，这里用 std::sort，
//    因为同一 (x, t) 的事件顺序不影响答案（时刻 t 的修改作用在 [t..m]，查询只看 [1..t-1]）

#include <iostream>
#include <algorithm>
#include <cmath>
#include <cstring>

const int MAXN = 100001;

const int MAXB = 501;

struct Event {
	int op, x, t, v, q;
};

bool EventCmp(Event &a, Event &b) {
	return a.x != b.x ? a.x < b.x : a.t < b.t;
}

int n, m;

int arr[MAXN];

Event event[MAXN << 2];

int cnte, cntq;

long long tim[MAXN];

long long sortv[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

long long lazy[MAXB];

int ans[MAXN];

void init() {
	cnte = 0;
	cntq = 0;
	memset(lazy, 0, sizeof(lazy));
	memset(tim, 0, sizeof(tim));
	memset(ans, 0, sizeof(ans));
	for (int i = 0; i < (MAXN << 2); i++) {
		event[i].op = 0;
		event[i].q = 0;
	}
}

void innerAdd(int l, int r, long long v) {
	for (int i = l; i <= r; i++) {
		tim[i] += v;
	}
	for (int i = bl[bi[l]]; i <= br[bi[l]]; i++) {
		sortv[i] = tim[i];
	}
	std::sort(sortv + bl[bi[l]], sortv + br[bi[l]] + 1);
}

void add(int l, int r, long long v) {
	if (l > r) {
		return;
	}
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

int innerQuery(int l, int r, long long v) {
	v -= lazy[bi[l]];
	int ans = 0;
	for (int i = l; i <= r; i++) {
		if (tim[i] >= v) {
			ans++;
		}
	}
	return ans;
}

int getCnt(int i, long long v) {
	v -= lazy[i];
	int l = bl[i], r = br[i], m, pos = br[i] + 1;
	while (l <= r) {
		m = (l + r) >> 1;
		if (sortv[m] >= v) {
			pos = m;
			r = m - 1;
		} else {
			l = m + 1;
		}
	}
	return br[i] - pos + 1;
}

int query(int l, int r, long long v) {
	if (l > r) {
		return 0;
	}
	int ans = 0;
	if (bi[l] == bi[r]) {
		ans = innerQuery(l, r, v);
	} else {
		ans += innerQuery(l, br[bi[l]], v);
		ans += innerQuery(bl[bi[r]], r, v);
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			ans += getCnt(i, v);
		}
	}
	return ans;
}

void addChange(int x, int t, int v) {
	event[++cnte].op = 1;
	event[cnte].x = x;
	event[cnte].t = t;
	event[cnte].v = v;
}

void addQuery(int x, int t, int v) {
	event[++cnte].op = 2;
	event[cnte].x = x;
	event[cnte].t = t;
	event[cnte].v = v;
	event[cnte].q = ++cntq;
}

void prepare() {
	blen = std::max(1, (int) std::sqrt(m));
	bnum = (m + blen - 1) / blen;
	for (int i = 1; i <= m; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, m);
	}
	std::sort(event + 1, event + cnte + 1, EventCmp);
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
	m++;
	for (int t = 2, op, l, r, v, x; t <= m; t++) {
		std::cin >> op;
		if (op == 1) {
			std::cin >> l >> r >> v;
			addChange(l, t, v);
			addChange(r + 1, t, -v);
		} else {
			std::cin >> x >> v;
			addQuery(x, t, v);
		}
	}
	prepare();
	for (int i = 1; i <= cnte; i++) {
		if (event[i].op == 1) {
			add(event[i].t, m, event[i].v);
		} else {
			ans[event[i].q] = query(1, event[i].t - 1, 1LL * event[i].v - arr[event[i].x]);
		}
	}
	for (int i = 1; i <= cntq; i++) {
		std::cout << ans[i] << '\n';
	}
	return 0;
}

#endif