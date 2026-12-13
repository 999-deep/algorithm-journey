// 国家集训队旅游，C++版
// 一共有n个节点，节点编号从0到n-1，所有节点连成一棵树
// 给定n-1条边，边的编号从1到n-1，每条边给定初始边权
// 一共有m条操作，每条操作的类型是如下5种类型中的一种
// 操作 C x y   : 第x条边的边权改成y
// 操作 N x y   : x号点到y号点的路径上，所有边权变成相反数
// 操作 SUM x y : x号点到y号点的路径上，查询所有边权的累加和
// 操作 MAX x y : x号点到y号点的路径上，查询所有边权的最大值
// 操作 MIN x y : x号点到y号点的路径上，查询所有边权的最小值
// 1 <= n、m <= 2 * 10^5
// -1000 <= 任何时候的边权 <= +1000
// 测试链接 : https://www.luogu.com.cn/problem/P1505
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std、把清空挪进 init()；
//      原注释里的 main 里 string op 声明了两次（外层一次、循环里又一次），
//      外层那个没被用到，这里只留循环内一次，行为不变

#include <iostream>
#include <string>
#include <algorithm>

const int MAXN = 200001;
int n, m;
int arr[MAXN][3];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int cntd = 0;

int sumv[MAXN << 2];
int maxv[MAXN << 2];
int minv[MAXN << 2];
bool negativeTag[MAXN << 2];

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != f) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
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

void up(int i) {
	int l = i << 1, r = i << 1 | 1;
	sumv[i] = sumv[l] + sumv[r];
	maxv[i] = std::max(maxv[l], maxv[r]);
	minv[i] = std::min(minv[l], minv[r]);
}

void lazy(int i) {
	sumv[i] = -sumv[i];
	int tmp = maxv[i];
	maxv[i] = -minv[i];
	minv[i] = -tmp;
	negativeTag[i] = !negativeTag[i];
}

void down(int i) {
	if (negativeTag[i]) {
		lazy(i << 1);
		lazy(i << 1 | 1);
		negativeTag[i] = false;
	}
}

void update(int jobi, int jobv, int l, int r, int i) {
	if (l == r) {
		sumv[i] = maxv[i] = minv[i] = jobv;
	} else {
		down(i);
		int mid = (l + r) >> 1;
		if (jobi <= mid) {
			update(jobi, jobv, l, mid, i << 1);
		} else {
			update(jobi, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

void negative(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i);
	} else {
		down(i);
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			negative(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			negative(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

int querySum(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return sumv[i];
	}
	down(i);
	int mid = (l + r) >> 1;
	int ans = 0;
	if (jobl <= mid) {
		ans += querySum(jobl, jobr, l, mid, i << 1);
	}
	if (jobr > mid) {
		ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
	}
	return ans;
}

int queryMax(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return maxv[i];
	}
	down(i);
	int mid = (l + r) >> 1;
	int ans = -2147483647 - 1;
	if (jobl <= mid) {
		ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

int queryMin(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return minv[i];
	}
	down(i);
	int mid = (l + r) >> 1;
	int ans = 2147483647;
	if (jobl <= mid) {
		ans = std::min(ans, queryMin(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::min(ans, queryMin(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

void edgeUpdate(int ei, int val) {
	int x = arr[ei][0];
	int y = arr[ei][1];
	int downv = std::max(dfn[x], dfn[y]);
	update(downv, val, 1, n, 1);
}

void pathNegative(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			negative(dfn[top[y]], dfn[y], 1, n, 1);
			y = fa[top[y]];
		} else {
			negative(dfn[top[x]], dfn[x], 1, n, 1);
			x = fa[top[x]];
		}
	}
	negative(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1);
}

int pathSum(int x, int y) {
	int ans = 0;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans += querySum(dfn[top[y]], dfn[y], 1, n, 1);
			y = fa[top[y]];
		} else {
			ans += querySum(dfn[top[x]], dfn[x], 1, n, 1);
			x = fa[top[x]];
		}
	}
	ans += querySum(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1);
	return ans;
}

int pathMax(int x, int y) {
	int ans = -2147483647 - 1;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = std::max(ans, queryMax(dfn[top[y]], dfn[y], 1, n, 1));
			y = fa[top[y]];
		} else {
			ans = std::max(ans, queryMax(dfn[top[x]], dfn[x], 1, n, 1));
			x = fa[top[x]];
		}
	}
	ans = std::max(ans, queryMax(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1));
	return ans;
}

int pathMin(int x, int y) {
	int ans = 2147483647;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = std::min(ans, queryMin(dfn[top[y]], dfn[y], 1, n, 1));
			y = fa[top[y]];
		} else {
			ans = std::min(ans, queryMin(dfn[top[x]], dfn[x], 1, n, 1));
			x = fa[top[x]];
		}
	}
	ans = std::min(ans, queryMin(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1));
	return ans;
}

void prepare() {
	for (int i = 1; i < n; i++) {
		addEdge(arr[i][0], arr[i][1]);
		addEdge(arr[i][1], arr[i][0]);
	}
	dfs1(1, 0);
	dfs2(1, 1);
	for (int i = 1; i < n; i++) {
		edgeUpdate(i, arr[i][2]);
	}
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(top, top + n + 2, 0);
	std::fill(dfn, dfn + n + 2, 0);
	int lim = (n + 2) << 2;
	if (lim > (MAXN << 2)) {
		lim = MAXN << 2;
	}
	std::fill(sumv, sumv + lim, 0);
	std::fill(maxv, maxv + lim, 0);
	std::fill(minv, minv + lim, 0);
	std::fill(negativeTag, negativeTag + lim, false);
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1; i < n; i++) {
		std::cin >> arr[i][0] >> arr[i][1] >> arr[i][2];
		arr[i][0]++;
		arr[i][1]++;
	}
	prepare();
	std::cin >> m;
	for (int i = 1, x, y; i <= m; i++) {
		std::string op;
		std::cin >> op;
		if (op == "C") {
			std::cin >> x >> y;
			edgeUpdate(x, y);
		} else {
			std::cin >> x >> y;
			x++;
			y++;
			if (op == "N") {
				pathNegative(x, y);
			} else if (op == "SUM") {
				std::cout << pathSum(x, y) << "\n";
			} else if (op == "MAX") {
				std::cout << pathMax(x, y) << "\n";
			} else {
				std::cout << pathMin(x, y) << "\n";
			}
		}
	}
	return 0;
}

#endif
