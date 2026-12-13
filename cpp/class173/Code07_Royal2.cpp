// 王室联邦，C++版
// 一共有n个城市，编号1~n，给定n-1条边，所有城市连成一棵树
// 给定数值b，请把树划分成若干个省，划分要求如下
// 每个省至少要有b个城市，最多有3 * b个城市，每个省必须有一个省会
// 省会可在省内也可在省外，一个城市可以是多个省的省会
// 一个省里，任何城市到达省会的路径上，除了省会之外的其他城市，必须都在省内
// 根据要求完成一种有效划分即可，先打印划分了多少个省，假设数量为k
// 然后打印n个数字，范围[1, k]，表示每个城市被划分给了哪个省
// 最后打印k个数字，表示每个省会的城市编号
// 1 <= n、b <= 10^3
// 测试链接 : https://www.luogu.com.cn/problem/P2325
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// C++ 移植说明：
// 1）原版注释里的 #include <bits/stdc++.h> 换成显式头文件
// 2）（重名改名：next → nxt，stack → sta）
//    C++ 的 <algorithm> 有 std::next，<stack> 有 std::stack，
//    链式前向星的 next 与手写栈 stack 统一改名，避免和标准库名字混
// 3）这题是 special judge，合法划分不唯一，对拍要写校验器而不是逐字比较

#include <iostream>
#include <algorithm>
#include <cstring>

const int MAXN = 1001;

int n, b;

int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg;

int capital[MAXN];

int belong[MAXN];

int cntb;

int sta[MAXN];

int siz;

void init() {
	cntg = 0;
	cntb = 0;
	siz = 0;
	memset(head, 0, sizeof(head));
	memset(capital, 0, sizeof(capital));
	memset(belong, 0, sizeof(belong));
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs(int u, int f) {
	int x = siz;
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs(v, u);
			if (siz - x >= b) {
				capital[++cntb] = u;
				while (siz != x) {
					belong[sta[siz--]] = cntb;
				}
			}
		}
	}
	sta[++siz] = u;
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> b;
	init();
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs(1, 0);
	if (cntb == 0) {
		capital[++cntb] = 1;
	}
	while (siz > 0) {
		belong[sta[siz--]] = cntb;
	}
	std::cout << cntb << '\n';
	for (int i = 1; i <= n; i++) {
		std::cout << belong[i] << ' ';
	}
	std::cout << '\n';
	for (int i = 1; i <= cntb; i++) {
		std::cout << capital[i] << ' ';
	}
	std::cout << '\n';
	return 0;
}

#endif