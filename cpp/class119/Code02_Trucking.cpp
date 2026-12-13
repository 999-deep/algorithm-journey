// ============================================================
// 第 119 集【扩展】树上问题专题2-树上倍增和LCA-下  ·  Code02_Trucking
// 题目：货车运输（洛谷 P1967）
//   n 个城市、m 条带限重 w 的双向道路，q 次询问 (a,b)：
//   a 到 b 的路线中汽车允许的最大载重；不可达输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P1967
// 原文件  ：src/class119/Code02_Trucking.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Trucking.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 货车运输
// 一共有n座城市，编号1 ~ n
// 一共有m条双向道路，每条道路(u, v, w)表示有一条限重为w，从u到v的双向道路
// 从一点到另一点的路途中，汽车载重不能超过每一条道路的限重
// 每条查询(a, b)表示从a到b的路线中，汽车允许的最大载重是多少
// 如果从a到b无法到达，那么认为答案是-1
// 一共有q条查询，返回答案数组
// 1 <= n <= 10^4
// 1 <= m <= 5 * 10^4
// 1 <= q <= 3 * 10^4
// 0 <= w <= 10^5
// 1 <= u, v, a, b <= n
// 测试链接 : https://www.luogu.com.cn/problem/P1967
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code02_Trucking {

	static const int MAXN = 10001;

	static const int MAXM = 50001;

	static const int LIMIT = 21;

	inline static int power;

	// 原 java 是 int[MAXM][3]；C++ 用 array<int,3> 才能交给 std::sort，
	// 裸的 int[][3] 元素不可赋值，std::sort 无法编译
	inline static array<int, 3> edges[MAXM];

	// 并查集
	inline static int father[MAXN];

	// 给的树有可能是森林，所以需要判断节点是否访问过了
	inline static bool visited[MAXN];

	// 最大生成树建图
	inline static int head[MAXN];

	inline static int next[MAXM << 1];

	inline static int to[MAXM << 1];

	inline static int weight[MAXM << 1];

	inline static int cnt;

	inline static int deep[MAXN];

	// stjump[u][p] : u节点往上跳2的次方步，到达什么节点
	inline static int stjump[MAXN][LIMIT];

	// stmin[u][p] : u节点往上跳2的次方步的路径中，最小的权值
	inline static int stmin[MAXN][LIMIT];

	static int log2(int n) {
		int ans = 0;
		while ((1 << ans) <= (n >> 1)) {
			ans++;
		}
		return ans;
	}

	static void build(int n) {
		power = log2(n);
		cnt = 1;
		for (int i = 1; i <= n; i++) {
			father[i] = i;
		}
		fill(visited + 1, visited + n + 1, false);
		fill(head + 1, head + n + 1, 0);
	}

	static void kruskal(int n, int m) {
		// 按边权从大到小排，等价于原 java 的 (a, b) -> b[2] - a[2]
		sort(edges + 1, edges + m + 1,
			 [](const array<int, 3> &a, const array<int, 3> &b) { return a[2] > b[2]; });
		for (int i = 1, a, b, fa, fb; i <= m; i++) {
			a = edges[i][0];
			b = edges[i][1];
			fa = find(a);
			fb = find(b);
			if (fa != fb) {
				father[fa] = fb;
				addEdge(a, b, edges[i][2]);
				addEdge(b, a, edges[i][2]);
			}
		}
	}

	static int find(int i) {
		if (i != father[i]) {
			father[i] = find(father[i]);
		}
		return father[i];
	}

	static void addEdge(int u, int v, int w) {
		next[cnt] = head[u];
		to[cnt] = v;
		weight[cnt] = w;
		head[u] = cnt++;
	}

	static void dfs(int u, int w, int f) {
		visited[u] = true;
		if (f == 0) {
			deep[u] = 1;
			stjump[u][0] = u;
			stmin[u][0] = INT_MAX;
		} else {
			deep[u] = deep[f] + 1;
			stjump[u][0] = f;
			stmin[u][0] = w;
		}
		for (int p = 1; p <= power; p++) {
			stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
			stmin[u][p] = min(stmin[u][p - 1], stmin[stjump[u][p - 1]][p - 1]);
		}
		for (int e = head[u]; e != 0; e = next[e]) {
			if (!visited[to[e]]) {
				dfs(to[e], weight[e], u);
			}
		}
	}

	static int lca(int a, int b) {
		if (find(a) != find(b)) {
			return -1;
		}
		if (deep[a] < deep[b]) {
			int tmp = a;
			a = b;
			b = tmp;
		}
		int ans = INT_MAX;
		for (int p = power; p >= 0; p--) {
			if (deep[stjump[a][p]] >= deep[b]) {
				ans = min(ans, stmin[a][p]);
				a = stjump[a][p];
			}
		}
		if (a == b) {
			return ans;
		}
		for (int p = power; p >= 0; p--) {
			if (stjump[a][p] != stjump[b][p]) {
				ans = min(ans, min(stmin[a][p], stmin[b][p]));
				a = stjump[a][p];
				b = stjump[b][p];
			}
		}
		ans = min(ans, min(stmin[a][0], stmin[b][0]));
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	// 原版 StreamTokenizer，这里用解绑 cin
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> Code02_Trucking::edges[i][0] >> Code02_Trucking::edges[i][1] >> Code02_Trucking::edges[i][2];
	}
	Code02_Trucking::build(n);
	Code02_Trucking::kruskal(n, m);
	for (int i = 1; i <= n; i++) {
		if (!Code02_Trucking::visited[i]) {
			Code02_Trucking::dfs(i, 0, 0);
		}
	}
	int q;
	cin >> q;
	for (int i = 1, a, b; i <= q; i++) {
		cin >> a >> b;
		cout << Code02_Trucking::lca(a, b) << '\n';
	}
	return 0;
}
#endif