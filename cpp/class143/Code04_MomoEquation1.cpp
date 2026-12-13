// ============================================================
// 第 143 集【扩展】同余最短路  ·  Code04_MomoEquation1
// 题目：墨墨的等式（洛谷 P2371）—— dijkstra 实现同余最短路
//   一共有 n 种正数，每种数可以选任意个（个数不能是负数），
//   问 [l...r] 范围内有多少个数能被这些数字累加得到。
//   0 <= n <= 12，0 <= 数值 <= 5*10^5，1 <= l <= r <= 10^12。
// 题目链接：https://www.luogu.com.cn/problem/P2371
// 原文件  ：src/class143/Code04_MomoEquation1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MomoEquation1.cpp -o Code04
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// 说明：本题共 3 个版本，本文件是「dijkstra 建图」版；
//       Code04_MomoEquation2 是「排序 + 两次转圈法」版；
//       Code04_MomoEquation3 是「不排序 + 两次转圈法」版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MomoEquation1 {

	static const int MAXN = 500001;

	// 原 Java 是 MAXM = 5000001，但边数 = (不同数值个数 - 1) * x，
	// n <= 12 且 x <= 5*10^5，上界 11 * 500000 = 5500000，原来的 5000001 会差一点。
	// 这里按上界放大（数组大小修正，算法不变）
	static const int MAXM = 5500005;

	inline static int n, x;

	inline static long long l, r;

	// 链式前向星需要
	inline static int head[MAXN];

	inline static int next[MAXM];

	inline static int to[MAXM];

	inline static long long weight[MAXM];

	inline static int cnt;

	// dijkstra算法需要
	// 0 : 当前节点
	// 1 : 源点到当前点距离
	inline static priority_queue<pair<long long, int>, vector<pair<long long, int>>,
			greater<pair<long long, int>>> heap;

	inline static long long distance[MAXN];

	inline static bool visited[MAXN];

	static void prepare() {
		cnt = 1;
		heap = {};
		fill(head, head + x, 0);
		fill(distance, distance + x, LLONG_MAX);
		fill(visited, visited + x, false);
	}

	static void addEdge(int u, int v, long long w) {
		next[cnt] = head[u];
		to[cnt] = v;
		weight[cnt] = w;
		head[u] = cnt++;
	}

	static void dijkstra() {
		heap.push({ 0, 0 });
		distance[0] = 0;
		while (!heap.empty()) {
			pair<long long, int> cur = heap.top();
			heap.pop();
			long long w = cur.first;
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

	// 对每个余数 i，distance[i] 是「余数为 i 的最小可达数值」，
	// 之后不断 +x 得到同一余数类里所有可达数
	static long long compute() {
		dijkstra();
		long long ans = 0;
		for (int i = 0; i < x; i++) {
			if (r >= distance[i]) {
				ans += (r - distance[i]) / x + 1;
			}
			if (l >= distance[i]) {
				ans -= (l - distance[i]) / x + 1;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code04_MomoEquation1::n >> Code04_MomoEquation1::l >> Code04_MomoEquation1::r;
	// 原 java：l = io.nextLong() - 1，答案用「<= r 的个数 - <= l-1 的个数」
	Code04_MomoEquation1::l -= 1;
	Code04_MomoEquation1::x = 0;
	for (int i = 1, vi; i <= Code04_MomoEquation1::n; i++) {
		cin >> vi;
		if (vi != 0) {
			if (Code04_MomoEquation1::x == 0) {
				Code04_MomoEquation1::x = vi;
				Code04_MomoEquation1::prepare();
			} else {
				for (int j = 0; j < Code04_MomoEquation1::x; j++) {
					Code04_MomoEquation1::addEdge(j, (j + vi) % Code04_MomoEquation1::x, vi);
				}
			}
		}
	}
	cout << Code04_MomoEquation1::compute() << "\n";
	return 0;
}
#endif