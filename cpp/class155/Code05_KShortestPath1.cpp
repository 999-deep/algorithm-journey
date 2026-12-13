// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code05_KShortestPath1
// 题目：k 短路 / 魔法猪学院（洛谷 P2483）
//   n 个点、m 条正权有向边，从 1 号点走到 n 号点算一次旅行（到达 n 立刻停）；
//   每次旅行的通路方案都必须不同（边序列稍有不同就算不同方案）；
//   总钱数 money，支付路费，问最多能旅行几次。
//   2 <= n <= 5000，1 <= m <= 200000，1 <= money <= 10^7，边权为实数。
// 题目链接：https://www.luogu.com.cn/problem/P2483
// 原文件  ：src/class155/Code05_KShortestPath1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_KShortestPath1.cpp -o Code05
// 提交时把结构体名改成 Main
// 思路    ：反图跑 dijkstra 得到每个点到 n 的最短路（最短路树）；
//           每个节点把自己"不在最短路树上的出边"做成可持久化左偏树，
//           并沿最短路树父亲方向合并（可持久化 merge，儿子版本不动）；
//           然后把"非树边替换"当决策展开：每次弹出当前最小路费，
//           再生成三个后继（换左儿子、换右儿子、跳到边的终点后继续取非树边），
//           这就是 O((n+m)log n + k log k) 的 k 短路做法。
// ============================================================
#include <iostream>
#include <algorithm>

using namespace std;

// k短路问题，可持久化左偏树实现最优解，java版
// 有n个点编号1~n，有m条边，每条边都是正数边权，组成有向带权图
// 从1号点走到n号点，就认为是一次旅行
// 一次旅行中，边不能重复选，点可以重复经过，如果到达了n号点，那么旅行立刻停止
// 从1号点走到n号点，会有很多通路方案，通路方案的路费为选择边的边权累加和
// 虽然每次旅行都是从1号点到n号点，但是你希望每次旅行的通路方案都是不同的
// 任何两次旅行，只要选择的边稍有不同，就认为是不同的通路方案
// 你的钱数为money，用来支付路费，打印你一共能进行几次旅行
// 测试链接 : https://www.luogu.com.cn/problem/P2483
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

struct Code05_KShortestPath1 {

	static const int MAXN = 5001;
	static const int MAXM = 200001;
	static const int MAXT = 1000001;
	static const int MAXH = 4200001;
	static constexpr double INF = 1e18;

	static inline int n = 0, m = 0;
	static inline double money = 0;

	// 关于正反图有一个非常值得注意的地方
	// 如果正图中，a到b的边，编号为x
	// 那么反图中，b到a的边，编号也是x
	// 因为每一条边，正图建立的同时，反图也同步建立
	// 所以正反图中这条边分配的编号也是一样的
	// 正图
	static inline int headg[MAXN];
	static inline int tog[MAXM];
	static inline int nextg[MAXM];
	static inline double weightg[MAXM];
	static inline int cntg = 0;

	// 反图
	static inline int headr[MAXN];
	static inline int tor[MAXM];
	static inline int nextr[MAXM];
	static inline double weightr[MAXM];
	static inline int cntr = 0;

	// 左偏树代表基于之前的通路方案，选择非树边的可能性
	// 左偏树的头就代表最优的选择，假设编号为h的节点是头
	// to[h] : 选择最优非树边，这个非树边在正图里指向哪个节点
	static inline int to[MAXT];
	// cost[h] : 基于之前的通路方案，最优选择会让路费增加多少
	static inline double cost[MAXT];
	static inline int left[MAXT];
	static inline int right[MAXT];
	static inline int dist[MAXT];
	static inline int cntt = 0;

	// rt[u] : 在最短路树上，节点u及其所有祖先节点，所拥有的全部非树边，组成的左偏树
	static inline int rt[MAXN];

	// heap是经典的小根堆，放着很多(key, val)数据，根据val来组织小根堆
	static inline int key[MAXH];
	static inline double val[MAXH];
	static inline int heap[MAXH];
	static inline int cntd = 0, cnth = 0;

	// dijkstra算法需要，根据反图跑dijkstra，生成从节点n开始的最短路树
	// vis[u] : 节点u到节点n的最短距离，是否已经计算过了
	static inline bool vis[MAXN];
	// path[u] : 最短路树上，到达节点u的树边，编号是什么，也代表正图上，所对应的边
	static inline int path[MAXN];
	// dis[u] : 最短路树上，节点n到节点u的最短距离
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

	static int init(int t, double c) {
		to[++cntt] = t;
		cost[cntt] = c;
		left[cntt] = right[cntt] = dist[cntt] = 0;
		return cntt;
	}

	static int clone(int i) {
		to[++cntt] = to[i];
		cost[cntt] = cost[i];
		left[cntt] = left[i];
		right[cntt] = right[i];
		dist[cntt] = dist[i];
		return cntt;
	}

	static int merge(int i, int j) {
		if (i == 0 || j == 0) {
			return i + j;
		}
		int tmp;
		if (cost[i] > cost[j]) {
			tmp = i;
			i = j;
			j = tmp;
		}
		int h = clone(i);
		right[h] = merge(right[h], j);
		if (dist[left[h]] < dist[right[h]]) {
			tmp = left[h];
			left[h] = right[h];
			right[h] = tmp;
		}
		dist[h] = dist[right[h]] + 1;
		return h;
	}

	// (k, v)组成一个数据，放到堆上，根据v来组织小根堆
	static void heapAdd(int k, double v) {
		key[++cntd] = k;
		val[cntd] = v;
		heap[++cnth] = cntd;
		int cur = cnth, father = cur / 2, tmp;
		while (cur > 1 && val[heap[father]] > val[heap[cur]]) {
			tmp = heap[father];
			heap[father] = heap[cur];
			heap[cur] = tmp;
			cur = father;
			father = cur / 2;
		}
	}

	// 小根堆上，堆顶的数据(k, v)弹出，并返回数据所在的下标ans
	// 根据返回值ans，key[ans]得到k，val[ans]得到v
	static int heapPop() {
		int ans = heap[1];
		heap[1] = heap[cnth--];
		int cur = 1, l = cur * 2, r = l + 1, best, tmp;
		while (l <= cnth) {
			best = r <= cnth && val[heap[r]] < val[heap[l]] ? r : l;
			best = val[heap[best]] < val[heap[cur]] ? best : cur;
			if (best == cur) {
				break;
			}
			tmp = heap[best];
			heap[best] = heap[cur];
			heap[cur] = tmp;
			cur = best;
			l = cur * 2;
			r = l + 1;
		}
		return ans;
	}

	static bool heapEmpty() {
		return cnth == 0;
	}

	// 根据反图跑dijkstra算法
	// 得到从节点n出发的最短路树、每个节点到节点n的最短距离信息
	// 最短路树如果有多个，找到任何一个即可
	static void dijkstra() {
		fill(dis + 1, dis + n, INF);
		dis[n] = 0;
		cntd = cnth = 0;
		heapAdd(n, 0);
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

	// 在最短路树上的每个节点，生成自己的左偏树
	// 节点u的左偏树 = 节点u自己的非树边左偏树 + 节点u在最短路树上的父亲的左偏树
	// 课上重点解释了这么做的意义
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
				// path[u]既是边在反图中的编号，也是边在正图中的编号
				// 因为正反图同步建立，边的正图编号 == 边的反图编号
				if (e != path[u]) {
					rt[u] = merge(rt[u], init(v, weightg[e] + dis[v] - dis[u]));
				}
			}
			if (path[u] != 0) {
				rt[u] = merge(rt[u], rt[tog[path[u]]]);
			}
		}
	}

	// 从路费第1小的方案开始，逐渐找到第2小、第3小...
	// 看看money能够覆盖几次旅行，返回旅行的次数
	static int expand() {
		int ans = 0;
		money -= dis[1];
		if (money >= 0) {
			ans++;
			cntd = cnth = 0;
			if (rt[1] != 0) {
				// 开始阶段
				// 1号节点左偏树的堆顶，代表增加代价最小的非树边，放入决策堆
				// 目前路通方案的路费，同步放入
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
				// 当前选择的非树边，被左偏树上的左儿子替换
				if (left[h] != 0) {
					heapAdd(left[h], w - cost[h] + cost[left[h]]);
				}
				// 当前选择的非树边，被左偏树上的右儿子替换
				if (right[h] != 0) {
					heapAdd(right[h], w - cost[h] + cost[right[h]]);
				}
				// 当前选择的非树边，指向节点to[h]，那么从to[h]的左偏树里，新增一个最优的非树边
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
	using T = Code05_KShortestPath1;
	cin >> T::n >> T::m >> T::money;
	T::reset();
	for (int i = 1, u, v; i <= T::m; i++) {
		double w;
		cin >> u >> v >> w;
		// 题目说了，一旦到达节点n，旅行立刻停止
		// 所以从节点n出发的边，一律忽略
		if (u != T::n) {
			T::addEdgeG(u, v, w); // 建立正图
			T::addEdgeR(v, u, w); // 建立反图
		}
	}
	T::dijkstra();
	T::mergeRoad();
	int ans = T::expand();
	cout << ans << "\n";
	return 0;
}
#endif