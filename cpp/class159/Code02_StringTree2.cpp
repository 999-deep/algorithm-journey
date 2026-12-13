// 字符串树，C++版
// 一共有n个节点，n-1条边，组成一棵树，每条边的边权为字符串
// 一共有m条查询，每条查询的格式为
// u v s : 查询节点u到节点v的路径中，有多少边的字符串以字符串s作为前缀
// 1 <= n、m <= 10^5
// 所有字符串长度不超过10，并且都由字符a~z组成
// 测试链接 : https://www.luogu.com.cn/problem/P6088
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// C++ 移植说明：
// 1）原 Java 里这段 C++ 是被注释掉的，这里放开、补上 #include，逻辑一字未改
// 2）dfs 是递归版。本机跑 n = 1e5 的深链要加 "-Wl,--stack,268435456"，
//    否则会爆栈；这一点原 Java 注释里也写了（java 版因此改用迭代 dfs2）

#include <iostream>
#include <string>

static const int MAXN = 100001;
static const int MAXT = 1000001;
static const int MAXP = 20;
int n, m;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
std::string weight[MAXN << 1];
int cntg = 0;

int root[MAXN];
int tree[MAXT][27];
int pass[MAXT];
int cntt = 0;

int deep[MAXN];
int stjump[MAXN][MAXP];

void addEdge(int u, int v, const std::string &w) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	weight[cntg] = w;
	head[u] = cntg;
}

int num(char c) {
	return c - 'a' + 1;
}

int clone(int i) {
	int rt = ++cntt;
	for (int c = 1; c <= 26; c++) {
		tree[rt][c] = tree[i][c];
	}
	pass[rt] = pass[i];
	return rt;
}

int insert(const std::string &str, int i) {
	int rt = clone(i);
	pass[rt]++;
	int pre = rt;
	for (int j = 0; j < (int) str.size(); j++) {
		int path = num(str[j]);
		i = tree[i][path];
		int cur = clone(i);
		pass[cur]++;
		tree[pre][path] = cur;
		pre = cur;
	}
	return rt;
}

int query(const std::string &str, int i) {
	for (int j = 0; j < (int) str.size(); j++) {
		int path = num(str[j]);
		i = tree[i][path];
		if (!i) {
			return 0;
		}
	}
	return pass[i];
}

void dfs(int u, int fa, const std::string &path) {
	root[u] = insert(path, root[fa]);
	deep[u] = deep[fa] + 1;
	stjump[u][0] = fa;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e; e = nxt[e]) {
		if (to[e] != fa) {
			dfs(to[e], u, weight[e]);
		}
	}
}

int lca(int a, int b) {
	if (deep[a] < deep[b]) {
		std::swap(a, b);
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (deep[stjump[a][p]] >= deep[b]) {
			a = stjump[a][p];
		}
	}
	if (a == b) {
		return a;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (stjump[a][p] != stjump[b][p]) {
			a = stjump[a][p];
			b = stjump[b][p];
		}
	}
	return stjump[a][0];
}

int compute(int u, int v, const std::string &s) {
	return query(s, root[u]) + query(s, root[v]) - 2 * query(s, root[lca(u, v)]);
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	for (int i = 1; i < n; i++) {
		int u, v;
		std::string s;
		std::cin >> u >> v >> s;
		addEdge(u, v, s);
		addEdge(v, u, s);
	}
	dfs(1, 0, "");
	std::cin >> m;
	while (m--) {
		int u, v;
		std::string s;
		std::cin >> u >> v >> s;
		std::cout << compute(u, v, s) << "\n";
	}
	return 0;
}

#endif