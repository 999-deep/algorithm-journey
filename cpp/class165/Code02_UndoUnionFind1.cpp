// 可撤销并查集模版题，java版
// 一共有n个点，每个点有两个小球，每个点给定两个小球的编号
// 一共有n-1条无向边，所有节点连成一棵树
// 对i号点，2 <= i <= n，都计算如下问题的答案并打印
// 从1号点到i号点的最短路径上，每个点只能拿一个小球，最多能拿几个编号不同的小球
// 1 <= n <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/AT_abc302_h
// 测试链接 : https://atcoder.jp/contests/abc302/tasks/abc302_h
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）next 和 std::next 同名，按规范改名为 nxt，含义不变
// 2）union 是 C++ 关键字，Java 的方法 union(x, y) 改名 unite(x, y)
// 3）n 从 main 里的局部变量提升为全局变量，这样 init() 才能按 n 初始化并查集；
//    语义完全不变（原 main 里 n 也没有第二处作用域）
// 4）dfs 保持原样的递归：n = 2e5 的链会用到约 2e5 层栈，
//    Linux 评测机默认栈 8 MB 会爆，所以本机用 -Wl,--stack,268435456 编译
// 5）原 main 的输出写法照抄：先打印 ans[2..n-1] 每个后面带空格，最后单独打印 ans[n]
//    （题面保证 n >= 2，所以 n = 1 时那行会多打印一个 ans[1]，属于题面外的情形）

#include <iostream>

const int MAXN = 200001;

int n;

int arr[MAXN][2];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cnt;

int father[MAXN];
int siz[MAXN];
int edgeCnt[MAXN];

int rollback[MAXN][2];
int opsize = 0;

int ans[MAXN];
int ball = 0;

void init() {
	cnt = 0;
	opsize = 0;
	ball = 0;
	for (int i = 1; i <= n; i++) {
		father[i] = i;
		siz[i] = 1;
		edgeCnt[i] = 0;
		// 链式前向星的表头也要清（程序中只建一次树时靠静态零初始化就够，
		// 测试程序会反复建不同的树，所以显式清掉）
		head[i] = 0;
	}
}

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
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
	edgeCnt[fx] += edgeCnt[fy] + 1;
	rollback[++opsize][0] = fx;
	rollback[opsize][1] = fy;
}

void undo() {
	int fx = rollback[opsize][0];
	int fy = rollback[opsize--][1];
	father[fy] = fy;
	siz[fx] -= siz[fy];
	edgeCnt[fx] -= edgeCnt[fy] + 1;
}

void dfs(int u, int fa) {
	int fx = find(arr[u][0]);
	int fy = find(arr[u][1]);
	bool added = false;
	bool unioned = false;
	if (fx == fy) {
		if (edgeCnt[fx] < siz[fx]) {
			ball++;
			added = true;
		}
		edgeCnt[fx]++;
	} else {
		if (edgeCnt[fx] < siz[fx] || edgeCnt[fy] < siz[fy]) {
			ball++;
			added = true;
		}
		unite(fx, fy);
		unioned = true;
	}
	ans[u] = ball;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		if (to[e] != fa) {
			dfs(to[e], u);
		}
	}
	if (added) {
		ball--;
	}
	if (unioned) {
		undo();
	} else {
		edgeCnt[fx]--;
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i][0] >> arr[i][1];
	}
	init();
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs(1, 0);
	for (int i = 2; i < n; i++) {
		std::cout << ans[i] << " ";
	}
	std::cout << ans[n] << "\n";
	return 0;
}

#endif