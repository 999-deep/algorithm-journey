// 同在最小生成树里，java版
// 一共有n个点，m条无向边，每条边有边权，图保证是连通的
// 一共有q次查询，每条查询都给定参数k，表示该查询涉及k条边
// 然后依次给出k条边的编号，打印这k条边能否同时出现在一颗最小生成树上
// 1 <= n、m、q、所有查询涉及边的总量 <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF891C
// 测试链接 : https://codeforces.com/problemset/problem/891/C
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）union 是 C++ 关键字，Java 的方法 union(x, y) 改名 unite(x, y)
// 2）Java 里是 int edge[MAXN][3] / int queries[MAXN][4] 的二维数组 +
//    Arrays.sort(数组, from, to, 比较器)；C++ 的 std::sort 要求元素类型可整体赋值，
//    int[3] / int[4] 是数组类型不满足（g++ 报 "array must be initialized with
//    a brace-enclosed initializer"），所以按值排序用 std::qsort + 比较器，
//    语义和 Java 完全一致（.2 版换成 struct + std::sort 做对照）
// 3）prepare() 里补一句 opsize = 0，方便测试程序反复调用；对单次运行没有影响

#include <iostream>
#include <cstdlib>

const int MAXN = 500001;

int n, m, q, k;

// 节点u、节点v、边权w
int edge[MAXN][3];
// 节点u、节点v、边权w、问题编号i
int queries[MAXN][4];

// 可撤销并查集
int father[MAXN];
int siz[MAXN];
int rollback[MAXN << 1][2];
int opsize;

// 答案数组
bool ans[MAXN];

int cmpEdge(const void* a, const void* b) {
	const int* x = (const int*) a;
	const int* y = (const int*) b;
	if (x[2] != y[2]) {
		return x[2] < y[2] ? -1 : 1;
	}
	return 0;
}

int cmpQuery(const void* a, const void* b) {
	const int* x = (const int*) a;
	const int* y = (const int*) b;
	if (x[2] != y[2]) {
		return x[2] < y[2] ? -1 : 1;
	}
	if (x[3] != y[3]) {
		return x[3] < y[3] ? -1 : 1;
	}
	return 0;
}

int find(int i) {
	while (i != father[i]) {
		i = father[i];
	}
	return i;
}

void unite(int x, int y) {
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
	std::qsort(edge + 1, m, sizeof(edge[0]), cmpEdge);
	std::qsort(queries + 1, k, sizeof(queries[0]), cmpQuery);
	for (int i = 1; i <= q; i++) {
		ans[i] = true;
	}
}

void compute() {
	int ei = 1, queryId, unionCnt;
	for (int l = 1, r = 1; l <= k; l = ++r) {
		while (r + 1 <= k && queries[l][2] == queries[r + 1][2] && queries[l][3] == queries[r + 1][3]) {
			r++;
		}
		// 添加小于当前边权的边，利用Kruskal算法增加连通性，ei是不回退的
		for (; ei <= m && edge[ei][2] < queries[l][2]; ei++) {
			if (find(edge[ei][0]) != find(edge[ei][1])) {
				unite(edge[ei][0], edge[ei][1]);
			}
		}
		queryId = queries[l][3];
		if (!ans[queryId]) {
			continue;
		}
		unionCnt = 0;
		for (int i = l; i <= r; i++) {
			if (find(queries[i][0]) == find(queries[i][1])) {
				ans[queryId] = false;
				break;
			} else {
				unite(queries[i][0], queries[i][1]);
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
		std::cin >> edge[i][0] >> edge[i][1] >> edge[i][2];
	}
	std::cin >> q;
	k = 0;
	for (int i = 1, s; i <= q; i++) {
		std::cin >> s;
		for (int j = 1, ei; j <= s; j++) {
			std::cin >> ei;
			queries[++k][0] = edge[ei][0];
			queries[k][1] = edge[ei][1];
			queries[k][2] = edge[ei][2];
			queries[k][3] = i;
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