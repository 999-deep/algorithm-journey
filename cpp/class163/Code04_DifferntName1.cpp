// 不同名字数量，java版
// 一共有n个节点，编号1~n，给定每个节点的名字和父亲节点编号
// 名字是string类型，如果父亲节点编号为0，说明当前节点是某棵树的头节点
// 注意，n个节点组成的是森林结构，可能有若干棵树
// 一共有m条查询，每条查询 x k，含义如下
// 以x为头的子树上，到x距离为k的所有节点中，打印不同名字的数量
// 1 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF246E
// 测试链接 : https://codeforces.com/problemset/problem/246/E
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt（本文件里是 nextg / nextq，本来就不冲突，保持原名）
// 2）Java 的 Kattio（按行 readLine + StringTokenizer）换成 cin（关同步），按空白切词，效果一致
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用
// 4）HashMap<String,Integer> → unordered_map<string,int>；ArrayList<HashSet<Integer>> → vector<unordered_set<int>>
//    depSet 在 main 里 resize(n + 1)，dfs2 之前必须先 resize，否则 addId 会越界
// 5）dfs1 / dfs2 / effect / cancel 都是递归，深链要加 -Wl,--stack,268435456

#include <iostream>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

const int MAXN = 100001;
int n, m;

std::unordered_map<std::string, int> nameId;
bool root[MAXN];
int id[MAXN];

// 链式前向星
int headg[MAXN];
int nextg[MAXN];
int tog[MAXN];
int cntg;

// 问题列表
int headq[MAXN];
int nextq[MAXN];
int ansiq[MAXN];
int kq[MAXN];
int cntq;

// 树链剖分
int fa[MAXN];
int siz[MAXN];
int dep[MAXN];
int son[MAXN];

// 树上启发式合并
std::vector<std::unordered_set<int>> depSet;
int ans[MAXN];

int getNameId(const std::string &name) {
	auto it = nameId.find(name);
	if (it != nameId.end()) {
		return it->second;
	}
	int newId = (int) nameId.size() + 1;
	nameId[name] = newId;
	return newId;
}

void addId(int deep, int x) {
	depSet[deep].insert(x);
}

void removeId(int deep, int x) {
	depSet[deep].erase(x);
}

int sizeOfDeep(int deep) {
	if (deep > n) {
		return 0;
	}
	return (int) depSet[deep].size();
}

void addEdge(int u, int v) {
	nextg[++cntg] = headg[u];
	tog[cntg] = v;
	headg[u] = cntg;
}

void addQuestion(int u, int ansi, int k) {
	nextq[++cntq] = headq[u];
	ansiq[cntq] = ansi;
	kq[cntq] = k;
	headq[u] = cntq;
}

void dfs1(int u, int f) {
	fa[u] = f;
	siz[u] = 1;
	dep[u] = dep[f] + 1;
	for (int e = headg[u]; e > 0; e = nextg[e]) {
		dfs1(tog[e], u);
	}
	for (int e = headg[u], v; e > 0; e = nextg[e]) {
		v = tog[e];
		siz[u] += siz[v];
		if (son[u] == 0 || siz[son[u]] < siz[v]) {
			son[u] = v;
		}
	}
}

void effect(int u) {
	addId(dep[u], id[u]);
	for (int e = headg[u]; e > 0; e = nextg[e]) {
		effect(tog[e]);
	}
}

void cancel(int u) {
	removeId(dep[u], id[u]);
	for (int e = headg[u]; e > 0; e = nextg[e]) {
		cancel(tog[e]);
	}
}

void dfs2(int u, int keep) {
	for (int e = headg[u], v; e > 0; e = nextg[e]) {
		v = tog[e];
		if (v != son[u]) {
			dfs2(v, 0);
		}
	}
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	addId(dep[u], id[u]);
	for (int e = headg[u], v; e > 0; e = nextg[e]) {
		v = tog[e];
		if (v != son[u]) {
			effect(v);
		}
	}
	for (int i = headq[u]; i > 0; i = nextq[i]) {
		ans[ansiq[i]] = sizeOfDeep(dep[u] + kq[i]);
	}
	if (keep == 0) {
		cancel(u);
	}
}

// 多组复用：把上一组留下的状态清干净
void init() {
	nameId.clear();
	depSet.clear();
	cntg = 0;
	cntq = 0;
	std::memset(root, 0, sizeof(root));
	std::memset(id, 0, sizeof(id));
	std::memset(headg, 0, sizeof(headg));
	std::memset(nextg, 0, sizeof(nextg));
	std::memset(tog, 0, sizeof(tog));
	std::memset(headq, 0, sizeof(headq));
	std::memset(nextq, 0, sizeof(nextq));
	std::memset(ansiq, 0, sizeof(ansiq));
	std::memset(kq, 0, sizeof(kq));
	std::memset(fa, 0, sizeof(fa));
	std::memset(siz, 0, sizeof(siz));
	std::memset(dep, 0, sizeof(dep));
	std::memset(son, 0, sizeof(son));
	std::memset(ans, 0, sizeof(ans));
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	std::string name;
	int father;
	for (int i = 1; i <= n; i++) {
		std::cin >> name >> father;
		id[i] = getNameId(name);
		if (father == 0) {
			root[i] = true;
		} else {
			addEdge(father, i);
		}
	}
	for (int i = 1; i <= n; i++) {
		if (root[i]) {
			dfs1(i, 0);
		}
	}
	depSet.resize(n + 1);
	std::cin >> m;
	for (int i = 1, node, k; i <= m; i++) {
		std::cin >> node >> k;
		addQuestion(node, i, k);
	}
	for (int i = 1; i <= n; i++) {
		if (root[i]) {
			dfs2(i, 0);
		}
	}
	for (int i = 1; i <= m; i++) {
		std::cout << ans[i] << "\n";
	}
	return 0;
}

#endif