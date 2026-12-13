// 树上启发式合并模版题，java版
// 只需要关注有注释的代码
// 揭示了轻儿子取消自己的影响后
// 其实全局的信息统计就是空的
// 所以改成注释的代码也是正确的
// 测试链接 : https://www.luogu.com.cn/problem/U41492
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt
// 2）Java 的 StreamTokenizer 换成 cin（关同步）
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用
// 4）本版和 ...1.cpp 只差 cancel 的写法：
//    这里 cancel 直接把 colorCnt[arr[u]] 置 0，并且 keep == 0 时把 diffColors 也置 0，
//    依赖的结论是「轻儿子取消完后全局统计确实是空的」。两版答案必须完全一致，tests.cpp 里互相对拍。

#include <iostream>
#include <cstring>

const int MAXN = 100001;

int n, m;
int arr[MAXN];
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cnt = 0;
int fa[MAXN];
int siz[MAXN];
int son[MAXN];
int colorCnt[MAXN];
int ans[MAXN];
int diffColors = 0;

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
}

void dfs1(int u, int f) {
	fa[u] = f;
	siz[u] = 1;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

void effect(int u) {
	if (++colorCnt[arr[u]] == 1) {
		diffColors++;
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u]) {
			effect(v);
		}
	}
}

void cancel(int u) {
	colorCnt[arr[u]] = 0; // 出现任何颜色，直接把该颜色的计数重置为0
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u]) {
			cancel(v);
		}
	}
}

void dfs2(int u, int keep) {
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, 0);
		}
	}
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	if (++colorCnt[arr[u]] == 1) {
		diffColors++;
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			effect(v);
		}
	}
	ans[u] = diffColors;
	if (keep == 0) {
		diffColors = 0; // 直接把全局的不同颜色数量重置为0
		cancel(u);
	}
}

// 多组复用：把上一组留下的状态清干净
void init() {
	cnt = 0;
	diffColors = 0;
	std::memset(head, 0, sizeof(head));
	std::memset(fa, 0, sizeof(fa));
	std::memset(siz, 0, sizeof(siz));
	std::memset(son, 0, sizeof(son));
	std::memset(colorCnt, 0, sizeof(colorCnt));
	std::memset(ans, 0, sizeof(ans));
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	dfs1(1, 0);
	dfs2(1, 0);
	std::cin >> m;
	for (int i = 1, cur; i <= m; i++) {
		std::cin >> cur;
		std::cout << ans[cur] << "\n";
	}
	return 0;
}

#endif