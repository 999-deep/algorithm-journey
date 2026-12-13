// ============================================================
// 第 119 集【扩展】树上问题专题2-树上倍增和LCA-下  ·  Code01_EmergencyAssembly1
// 题目：紧急集合（洛谷 P4281）
//   n 个点的树，m 次询问 (a,b,c)，三个人各自走到树上同一点集合，
//   求总花费金币最少的集合点编号与最少总花费（每条边 1 金币）。
// 题目链接：https://www.luogu.com.cn/problem/P4281
// 原文件  ：src/class119/Code01_EmergencyAssembly1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_EmergencyAssembly1.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 紧急集合
// 一共有n个节点，编号1 ~ n，一定有n-1条边连接形成一颗树
// 从一个点到另一个点的路径上有几条边，就需要耗费几个金币
// 每条查询(a, b, c)表示有三个人分别站在a、b、c点上
// 他们想集合在树上的某个点，并且想花费的金币总数最少
// 一共有m条查询，打印m个答案
// 1 <= n <= 5 * 10^5
// 1 <= m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4281
// 如下实现是正确的，但是洛谷平台对空间卡的很严，只有使用C++能全部通过
// C++版本就是本节代码中的Code01_EmergencyAssembly2文件
// C++版本和java版本逻辑完全一样，但只有C++版本可以通过所有测试用例
// 这是洛谷平台没有照顾各种语言的实现所导致的
// 在真正笔试、比赛时，一定是兼顾各种语言的，该实现是一定正确的
// 提交以下的code，提交时请把类名改成"Main"

struct Code01_EmergencyAssembly1 {

	static const int MAXN = 500001;

	static const int LIMIT = 19;

	inline static int power;

	inline static int head[MAXN];

	// 注意：C++ 里 next 与 std::next 同名，但它是 struct 的静态成员，
	// 成员名查找优先，故保留原名
	inline static int next[MAXN << 1];

	inline static int to[MAXN << 1];

	inline static int cnt;

	// deep[i] : i节点在第几层，算距离用
	inline static int deep[MAXN];

	// 利用stjump求最低公共祖先
	inline static int stjump[MAXN][LIMIT];

	inline static int togather;

	inline static long long cost;

	static void build(int n) {
		power = log2(n);
		cnt = 1;
		fill(head + 1, head + n + 1, 0);
	}

	static int log2(int n) {
		int ans = 0;
		while ((1 << ans) <= (n >> 1)) {
			ans++;
		}
		return ans;
	}

	static void addEdge(int u, int v) {
		next[cnt] = head[u];
		to[cnt] = v;
		head[u] = cnt++;
	}

	static void dfs(int u, int f) {
		deep[u] = deep[f] + 1;
		stjump[u][0] = f;
		for (int p = 1; p <= power; p++) {
			stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
		}
		for (int e = head[u]; e != 0; e = next[e]) {
			if (to[e] != f) {
				dfs(to[e], u);
			}
		}
	}

	static int lca(int a, int b) {
		if (deep[a] < deep[b]) {
			int tmp = a;
			a = b;
			b = tmp;
		}
		for (int p = power; p >= 0; p--) {
			if (deep[stjump[a][p]] >= deep[b]) {
				a = stjump[a][p];
			}
		}
		if (a == b) {
			return a;
		}
		for (int p = power; p >= 0; p--) {
			if (stjump[a][p] != stjump[b][p]) {
				a = stjump[a][p];
				b = stjump[b][p];
			}
		}
		return stjump[a][0];
	}

	static void compute(int a, int b, int c) {
		// 来自对结构关系的深入分析，课上重点解释
		int h1 = lca(a, b), h2 = lca(a, c), h3 = lca(b, c);
		int high = h1 != h2 ? (deep[h1] < deep[h2] ? h1 : h2) : h1;
		int low = h1 != h2 ? (deep[h1] > deep[h2] ? h1 : h2) : h3;
		togather = low;
		cost = (long long) deep[a] + deep[b] + deep[c] - deep[high] * 2 - deep[low];
	}

};

#ifndef NO_MAIN
int main() {
	// 原版用 StreamTokenizer 读入，C++ 用解绑后的 cin 等价
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	Code01_EmergencyAssembly1::build(n);
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		Code01_EmergencyAssembly1::addEdge(u, v);
		Code01_EmergencyAssembly1::addEdge(v, u);
	}
	Code01_EmergencyAssembly1::dfs(1, 0);
	for (int i = 1, a, b, c; i <= m; i++) {
		cin >> a >> b >> c;
		Code01_EmergencyAssembly1::compute(a, b, c);
		cout << Code01_EmergencyAssembly1::togather << " " << Code01_EmergencyAssembly1::cost << '\n';
	}
	return 0;
}
#endif
