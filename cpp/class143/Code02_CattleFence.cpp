// ============================================================
// 第 143 集【扩展】同余最短路  ·  Code02_CattleFence
// 题目：牛场围栏（洛谷 P2662）
//   给定 n 种木棍长度 arr[i]，每种无穷多根；每根木棍最多可以消去 m 的长度
//   （同一种木棍可以消去不同的长度），随意拼接木棍得到一个长度。
//   返回不能拼出来的长度中的最大值；如果任何长度都能拼出、或不能拼出的长度
//   有无穷多，都返回 -1。1 <= n <= 100，1 <= arr[i] <= 3000，1 <= m <= 3000。
// 题目链接：https://www.luogu.com.cn/problem/P2662
// 原文件  ：src/class143/Code02_CattleFence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CattleFence.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_CattleFence {

	static const int MAXN = 101;

	static const int MAXV = 3001;

	// 原 Java 写的是 MAXM = 30001，但边数是 x * (可消出的不同长度个数)：
	// 每个长度 j 都满足 j >= x，所以不同 j 的个数 <= 3001 - x，
	// 边数上界 max{x*(3001-x)} = 1500*1501 = 2251500，原来的 30001 在极端数据下会越界。
	// 这里按上界放大（这是对原版数组大小的修正，算法本身没变）
	static const int MAXM = 2251501;

	// 原 Java 是 Integer.MAX_VALUE；C++ 里用 0x3f3f3f3f 避免 w + weight 溢出
	static const int inf = 0x3f3f3f3f;

	inline static int n, m, x;

	inline static int arr[MAXN];

	inline static bool set[MAXV];

	// 链式前向星需要
	inline static int head[MAXV];

	inline static int next[MAXM];

	inline static int to[MAXM];

	inline static int weight[MAXM];

	inline static int cnt;

	// dijkstra算法需要
	// 0 : 当前节点
	// 1 : 源点到当前点距离
	inline static priority_queue<pair<int, int>, vector<pair<int, int>>,
			greater<pair<int, int>>> heap;

	inline static int distance[MAXV];

	inline static bool visited[MAXV];

	static void prepare() {
		cnt = 1;
		heap = {};
		fill(set, set + MAXV, false);
		fill(head, head + x, 0);
		fill(distance, distance + x, inf);
		fill(visited, visited + x, false);
	}

	static void addEdge(int u, int v, int w) {
		next[cnt] = head[u];
		to[cnt] = v;
		weight[cnt] = w;
		head[u] = cnt++;
	}

	// 来自讲解064，dijkstra算法
	static void dijkstra() {
		heap.push({ 0, 0 });
		distance[0] = 0;
		while (!heap.empty()) {
			pair<int, int> cur = heap.top();
			heap.pop();
			int w = cur.first;
			int u = cur.second;
			if (visited[u]) {
				continue;
			}
			visited[u] = true;
			for (int ei = head[u], v; ei > 0; ei = next[ei]) {
				v = to[ei];
				if (!visited[v] && distance[v] > w + weight[ei]) {
					distance[v] = w + weight[ei];
					heap.push({ distance[v], v });
				}
			}
		}
	}

	static int compute() {
		int ans = 0;
		if (x == 1) {
			// 能拼出 1，就能拼出所有长度
			ans = -1;
		} else {
			for (int i = 1; i <= n; i++) {
				for (int j = max(1, arr[i] - m); j <= arr[i]; j++) {
					if (!set[j]) {
						set[j] = true;
						for (int k = 0; k < x; k++) {
							addEdge(k, (k + j) % x, j);
						}
					}
				}
			}
			dijkstra();
			for (int i = 1; i < x; i++) {
				if (distance[i] == inf) {
					// 有同余类永远到不了，说明不能拼出的长度有无穷多
					ans = -1;
					break;
				}
				ans = max(ans, distance[i] - x);
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code02_CattleFence::n >> Code02_CattleFence::m;
	Code02_CattleFence::x = Code02_CattleFence::inf;
	for (int i = 1; i <= Code02_CattleFence::n; i++) {
		cin >> Code02_CattleFence::arr[i];
		Code02_CattleFence::x = min(Code02_CattleFence::x,
				max(1, Code02_CattleFence::arr[i] - Code02_CattleFence::m));
	}
	Code02_CattleFence::prepare();
	cout << Code02_CattleFence::compute() << "\n";
	return 0;
}
#endif