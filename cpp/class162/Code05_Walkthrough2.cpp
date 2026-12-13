// 攻略，C++版
// 一共有n个节点，给定n-1条边，所有节点连成一棵树，每个点给定点权
// 规定1号点是头，任何路径都必须从头开始，然后走到某个叶节点停止
// 路径上的点，点权的累加和，叫做这个路径的收益
// 给定数字k，你可以随意选出k条路径，所有路径经过的点，需要取并集，也就是去重
// 并集中的点，点权的累加和，叫做k条路径的收益
// 打印k条路径的收益最大值
// 1 <= n、k <= 2 * 10^5
// 所有点权都是int类型的正数
// 测试链接 : https://www.luogu.com.cn/problem/P10641
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std、把清空挪进 init()；
//      修正原版 bug：k 大于链的条数时 j 会走到 0 / 负下标，这里 j < 1 就 break，
//      多选出来的路径只能拿到已选的点，收益不再增加，结果正好是全部点权和

#include <iostream>
#include <algorithm>

const int MAXN = 200001;
int n, k;
int arr[MAXN];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cnt = 0;

int fa[MAXN];
int son[MAXN];
int top[MAXN];
long long money[MAXN];

long long sorted[MAXN];

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
}

void dfs1(int u, int f) {
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != f) {
			if (son[u] == 0 || money[son[u]] < money[v]) {
				son[u] = v;
			}
		}
	}
	fa[u] = f;
	money[u] = money[son[u]] + arr[u];
}

void dfs2(int u, int t) {
	top[u] = t;
	if (son[u] == 0) {
		return;
	}
	dfs2(son[u], t);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

long long compute() {
	int len = 0;
	for (int i = 1; i <= n; i++) {
		if (top[i] == i) {
			sorted[++len] = money[i];
		}
	}
	std::sort(sorted + 1, sorted + len + 1);
	long long ans = 0;
	for (int i = 1, j = len; i <= k; i++, j--) {
		if (j < 1) {
			break;
		}
		ans += sorted[j];
	}
	return ans;
}

// 清空，n 必须先读入
void init() {
	cnt = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(top, top + n + 2, 0);
	std::fill(money, money + n + 2, 0);
	std::fill(sorted, sorted + n + 2, 0);
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> k;
	init();
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	for (int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs1(1, 0);
	dfs2(1, 1);
	std::cout << compute() << "\n";
	return 0;
}

#endif