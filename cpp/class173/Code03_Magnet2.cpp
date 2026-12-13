// 磁力块，C++版
// 磁块有五个属性值，x、y、m、p、range，磁块在(x, y)位置、质量为m、磁力为p、吸引半径range
// 磁块A可以把磁块B吸到磁块A的位置，需要满足如下的条件
// A与B的距离不大于A的吸引半径，并且B的质量不大于A的磁力
// 你有一个初始磁块，给定初始磁块的4个属性值(不给质量，因为没用)，你永远在初始磁块的位置
// 接下来给定n个磁块各自的5个属性值，你可以用初始磁块，吸过来其中的磁块
// 吸过来的磁块可以被你随意使用，返回你最多能吸过来多少磁块
// 1 <= n <= 3 * 10^5    -10^9 <= x、y <= +10^9    1 <= m、p、range <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P10590
// 测试链接 : https://codeforces.com/problem/198/E
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// C++ 移植说明：
// 1）原版注释里的 #include <bits/stdc++.h> 换成显式头文件
// 2）C++ 版可以把磁块封装成 struct（不用像 java 那样怕对象开销），
//    所以这里是 Node + std::sort(cmp1 / cmp2)，逻辑与 Code03_Magnet1.cpp 逐行对应
// 3）range 与 dist 都存平方值，用 long long 承接 (2 * 10^9)^2 级别的运算

#include <iostream>
#include <algorithm>
#include <cmath>
#include <cstring>

const int MAXN = 300001;

const int MAXB = 601;

struct Node {
	int x, y, m, p;
	long long range;
	long long dist;
};

bool cmp1(Node &a, Node &b) {
	return a.m < b.m;
}

bool cmp2(Node &a, Node &b) {
	return a.dist < b.dist;
}

int n;

Node arr[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

int maxm[MAXB];

int que[MAXN];

bool vis[MAXN];

void init() {
	memset(vis, 0, sizeof(vis));
}

int bfs() {
	int ans = 0;
	vis[0] = true;
	int l = 1, r = 1;
	que[r++] = 0;
	while (l < r) {
		int cur = que[l++];
		for (int b = 1; b <= bnum; b++) {
			if (maxm[b] <= arr[cur].p) {
				while (bl[b] <= br[b] && arr[bl[b]].dist <= arr[cur].range) {
					int i = bl[b];
					if (!vis[i]) {
						vis[i] = true;
						que[r++] = i;
						ans++;
					}
					bl[b]++;
				}
			} else {
				for (int i = bl[b]; i <= br[b]; i++) {
					if (arr[i].dist <= arr[cur].range && arr[i].m <= arr[cur].p && !vis[i]) {
						vis[i] = true;
						que[r++] = i;
						ans++;
					}
				}
				break;
			}
		}
	}
	return ans;
}

void prepare() {
	blen = std::max(1, (int) std::sqrt(n));
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
	}
	std::sort(arr + 1, arr + n + 1, cmp1);
	for (int i = 1; i <= bnum; i++) {
		maxm[i] = arr[br[i]].m;
		std::sort(arr + bl[i], arr + br[i] + 1, cmp2);
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	int x, y, m, p, range;
	std::cin >> x >> y >> p >> range >> n;
	init();
	arr[0] = {x, y, 0, p, range, 0};
	for (int i = 1; i <= n; i++) {
		std::cin >> x >> y >> m >> p >> range;
		arr[i] = {x, y, m, p, range, 0};
	}
	long long xd, yd;
	for (int i = 0; i <= n; i++) {
		arr[i].range = arr[i].range * arr[i].range;
		xd = arr[0].x - arr[i].x;
		yd = arr[0].y - arr[i].y;
		arr[i].dist = xd * xd + yd * yd;
	}
	prepare();
	std::cout << bfs() << '\n';
	return 0;
}

#endif
