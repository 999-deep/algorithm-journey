// 同在最小生成树里，C++版
// 一共有n个点，m条无向边，每条边有边权，图保证是连通的
// 一共有q次查询，每条查询都给定参数k，表示该查询涉及k条边
// 然后依次给出k条边的编号，打印这k条边能否同时出现在一颗最小生成树上
// 1 <= n、m、q、所有查询涉及边的总量 <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF891C
// 测试链接 : https://codeforces.com/problemset/problem/891/C
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 本文件 = 原 Java 源码里被注释掉的 C++ 段原样放开，只做三处规范化：
// 1）补上 #include <iostream>，using namespace std 换成显式 std::
// 2）prepare() 里补一句 opsize = 0（方便测试程序反复调用，单次运行无影响）
// 3）函数名 Union 保留；排序用它自己的 struct Edge / struct Query + std::sort

#include <iostream>
#include <algorithm>

struct Edge {
	int u, v, w;
};

bool EdgeCmp(Edge x, Edge y) {
	return x.w < y.w;
}

struct Query {
	int u, v, w, i;
};

bool QueryCmp(Query x, Query y) {
	if (x.w != y.w) {
		return x.w < y.w;
	} else {
		return x.i < y.i;
	}
}

const int MAXN = 500001;
int n, m, q, k;

Edge edge[MAXN];
Query queries[MAXN];

int father[MAXN];
int siz[MAXN];
int rollback[MAXN << 1][2];
int opsize;

bool ans[MAXN];

int find(int i) {
	while (i != father[i]) {
		i = father[i];
	}
	return i;
}

void Union(int x, int y) {
	int fx = find(x);
	int fy = find(y);
	if (siz[fx] < siz[fy]) {
		int tmp = fx;
		fx = fy;
		fy = tmp;
	}
	father[fy] = fx;
	siz[fx] += siz[fy];
	rollback[++opsize][0] = fx;
	rollback[opsize][1] = fy;
}

void undo() {
	int fx = rollback[opsize][0];
	int fy = rollback[opsize--][1];
	father[fy] = fy;
	siz[fx] -= siz[fy];
}

void prepare() {
	opsize = 0;
	for (int i = 1; i <= n; i++) {
		father[i] = i;
		siz[i] = 1;
	}
	std::sort(edge + 1, edge + m + 1, EdgeCmp);
	std::sort(queries + 1, queries + k + 1, QueryCmp);
	for (int i = 1; i <= q; i++) {
		ans[i] = true;
	}
}

void compute() {
	int ei = 1, queryId, unionCnt;
	for (int l = 1, r = 1; l <= k; l = ++r) {
		while (r + 1 <= k && queries[l].w == queries[r + 1].w && queries[l].i == queries[r + 1].i) {
			r++;
		}
		for (; ei <= m && edge[ei].w < queries[l].w; ei++) {
			if (find(edge[ei].u) != find(edge[ei].v)) {
				Union(edge[ei].u, edge[ei].v);
			}
		}
		queryId = queries[l].i;
		if (!ans[queryId]) {
			continue;
		}
		unionCnt = 0;
		for (int i = l; i <= r; i++) {
			if (find(queries[i].u) == find(queries[i].v)) {
				ans[queryId] = false;
				break;
			} else {
				Union(queries[i].u, queries[i].v);
				unionCnt++;
			}
		}
		for (int i = 1; i <= unionCnt; i++) {
			undo();
		}
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		std::cin >> edge[i].u >> edge[i].v >> edge[i].w;
	}
	std::cin >> q;
	k = 0;
	for (int i = 1, s; i <= q; i++) {
		std::cin >> s;
		for (int j = 1, ei; j <= s; j++) {
			std::cin >> ei;
			queries[++k].u = edge[ei].u;
			queries[k].v = edge[ei].v;
			queries[k].w = edge[ei].w;
			queries[k].i = i;
		}
	}
	prepare();
	compute();
	for (int i = 1; i <= q; i++) {
		if (ans[i]) {
			std::cout << "YES" << "\n";
		} else {
			std::cout << "NO" << "\n";
		}
	}
	return 0;
}

#endif