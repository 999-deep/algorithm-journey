// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code05_KShortestPath2
// 题目：k 短路 / 魔法猪学院（洛谷 P2483）—— 与 Code05_KShortestPath1 同一算法的第二个版本
// 原文件：src/class155/Code05_KShortestPath2.java（该 java 文件里原本只是一段注释掉的 C++）
// 编译：g++ -std=c++17 -O2 -Wall Code05_KShortestPath2.cpp -o Code05
// 提交时把结构体名改成 Main
// 与版本1的差别只在写法：孩子数组沿用原稿的 ls / rs，交换用 std::swap；
// 原 C++ 参考实现用了 <bits/stdc++.h>，这里按本仓库规范改成显式 include。
// ============================================================
#include <iostream>
#include <algorithm>

using namespace std;

// k短路问题，可持久化左偏树实现最优解，C++版
// 有n个点编号1~n，有m条边，每条边都是正数边权，组成有向带权图
// 从1号点走到n号点，就认为是一次旅行
// 一次旅行中，边不能重复选，点可以重复经过，如果到达了n号点，那么旅行立刻停止
// 从1号点走到n号点，会有很多通路方案，通路方案的路费为选择边的边权累加和
// 虽然每次旅行都是从1号点到n号点，但是你希望每次旅行的通路方案都是不同的
// 任何两次旅行，只要选择的边稍有不同，就认为是不同的通路方案
// 你的钱数为money，用来支付路费，打印你一共能进行几次旅行
// 测试链接 : https://www.luogu.com.cn/problem/P2483
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

struct Code05_KShortestPath2 {

	static const int MAXN = 5001;
	static const int MAXM = 200001;
	static const int MAXT = 1000001;
	static const int MAXH = 4200001;
	static constexpr double INF = 1e18;

	static inline int n = 0, m = 0;
	static inline double money = 0;

	static inline int headg[MAXN];
	static inline int tog[MAXM];
	static inline int nextg[MAXM];
	static inline double weightg[MAXM];
	static inline int cntg = 0;

	static inline int headr[MAXN];
	static inline int tor[MAXM];
	static inline int nextr[MAXM];
	static inline double weightr[MAXM];
	static inline int cntr = 0;

	static inline int to[MAXT];
	static inline double cost[MAXT];
	static inline int ls[MAXT];
	static inline int rs[MAXT];
	static inline int dist[MAXT];
	static inline int cntt = 0;

	static inline int rt[MAXN];

	static inline int key[MAXH];
	static inline double val[MAXH];
	static inline int heap[MAXH];
	static inline int cntd = 0, cnth = 0;

	static inline bool vis[MAXN];
	static inline int path[MAXN];
	static inline double dis[MAXN];

	static void addEdgeG(int u, int v, double w) {
		nextg[++cntg] = headg[u];
		tog[cntg] = v;
		weightg[cntg] = w;
		headg[u] = cntg;
	}

	static void addEdgeR(int u, int v, double w) {
		nextr[++cntr] = headr[u];
		tor[cntr] = v;
		weightr[cntr] = w;
		headr[u] = cntr;
	}

	static int init(int t, double v) {
		to[++cntt] = t;
		cost[cntt] = v;
		ls[cntt] = rs[cntt] = dist[cntt] = 0;
		return cntt;
	}

	static int clone(int i) {
		to[++cntt] = to[i];
		cost[cntt] = cost[i];
		ls[cntt] = ls[i];
		rs[cntt] = rs[i];
		dist[cntt] = dist[i];
		return cntt;
	}

	static int merge(int i, int j) {
		if (i == 0 || j == 0) {
			return i + j;
		}
		if (cost[i] > cost[j]) {
			swap(i, j);
		}
		int h = clone(i);
		rs[h] = merge(rs[h], j);
		if (dist[ls[h]] < dist[rs[h]]) {
			swap(ls[h], rs[h]);
		}
		dist[h] = dist[rs[h]] + 1;
		return h;
	}

	static void heapAdd(int k, double v) {
		key[++cntd] = k;
		val[cntd] = v;
		heap[++cnth] = cntd;
		int cur = cnth, father = cur / 2;
		while (cur > 1 && val[heap[father]] > val[heap[cur]]) {
			swap(heap[father], heap[cur]);
			cur = father;
			father = cur / 2;
		}
	}

	static int heapPop() {
		int ans = heap[1];
		heap[1] = heap[cnth--];
		int cur = 1, l = cur * 2, r = l + 1, best;
		while (l <= cnth) {
			best = r <= cnth && val[heap[r]] < val[heap[l]] ? r : l;
			best = val[heap[best]] < val[heap[cur]] ? best : cur;
			if (best == cur) {
				break;
			}
			swap(heap[best], heap[cur]);
			cur = best;
			l = cur * 2;
			r = l + 1;
		}
		return ans;
	}

	static bool heapEmpty() {
		return cnth == 0;
	}

	static void dijkstra() {
		fill(dis + 1, dis + n, INF);
		dis[n] = 0;
		cntd = cnth = 0;
		heapAdd(n, 0.0);
		while (!heapEmpty()) {
			int top = heapPop();
			int u = key[top];
			double w = val[top];
			if (!vis[u]) {
				vis[u] = true;
				for (int e = headr[u], v; e > 0; e = nextr[e]) {
					v = tor[e];
					if (dis[v] > w + weightr[e]) {
						dis[v] = w + weightr[e];
						path[v] = e;
						heapAdd(v, dis[v]);
					}
				}
			}
		}
	}

	static void mergeRoad() {
		cntd = cnth = 0;
		for (int i = 1; i <= n; i++) {
			heapAdd(i, dis[i]);
		}
		dist[0] = -1;
		while (!heapEmpty()) {
			int top = heapPop();
			int u = key[top];
			for (int e = headg[u], v; e > 0; e = nextg[e]) {
				v = tog[e];
				if (e != path[u]) {
					rt[u] = merge(rt[u], init(v, weightg[e] + dis[v] - dis[u]));
				}
			}
			if (path[u] != 0) {
				rt[u] = merge(rt[u], rt[tog[path[u]]]);
			}
		}
	}

	static int expand() {
		int ans = 0;
		money -= dis[1];
		if (money >= 0) {
			ans++;
			cntd = cnth = 0;
			if (rt[1] != 0) {
				heapAdd(rt[1], dis[1] + cost[rt[1]]);
			}
			while (!heapEmpty()) {
				int top = heapPop();
				int h = key[top];
				double w = val[top];
				money -= w;
				if (money < 0) {
					break;
				}
				ans++;
				if (ls[h] != 0) {
					heapAdd(ls[h], w - cost[h] + cost[ls[h]]);
				}
				if (rs[h] != 0) {
					heapAdd(rs[h], w - cost[h] + cost[rs[h]]);
				}
				if (to[h] != 0 && rt[to[h]] != 0) {
					heapAdd(rt[to[h]], w + cost[rt[to[h]]]);
				}
			}
		}
		return ans;
	}

	// 初始化入口：清掉上一轮残留（图由调用方重新建）
	static void reset() {
		cntg = cntr = cntt = cntd = cnth = 0;
		for (int i = 0; i <= n; i++) {
			headg[i] = headr[i] = rt[i] = 0;
			vis[i] = false;
			path[i] = 0;
			dis[i] = INF;
		}
		dist[0] = -1;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code05_KShortestPath2;
	cin >> T::n >> T::m >> T::money;
	T::reset();
	for (int i = 1; i <= T::m; i++) {
		int u, v;
		double w;
		cin >> u >> v >> w;
		if (u != T::n) {
			T::addEdgeG(u, v, w);
			T::addEdgeR(v, u, w);
		}
	}
	T::dijkstra();
	T::mergeRoad();
	int ans = T::expand();
	cout << ans << "\n";
	return 0;
}
#endif