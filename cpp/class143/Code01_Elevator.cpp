// ============================================================
// 第 143 集【扩展】同余最短路  ·  Code01_Elevator
// 题目：跳楼机（洛谷 P3403）
//   一座大楼一共有 h 层，楼层编号 1~h，有四种移动方式：向上 x 层、向上 y 层、
//   向上 z 层、回到 1 层。从 1 层出发，问大楼里有多少楼层可以到达。
//   1 <= h <= 2^63-1，1 <= x、y、z <= 10^5。
// 题目链接：https://www.luogu.com.cn/problem/P3403
// 原文件  ：src/class143/Code01_Elevator.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Elevator.cpp -o Code01
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Elevator {

	static const int MAXN = 100001;

	static const int MAXM = 200001;

	inline static long long h;

	inline static int x, y, z;

	// 链式前向星需要
	inline static int head[MAXN];

	inline static int next[MAXM];

	inline static int to[MAXM];

	inline static long long weight[MAXM];

	inline static int cnt;

	// dijkstra算法需要
	// 0 : 当前节点
	// 1 : 源点到当前点距离
	// 原 Java 用 PriorityQueue<long[]> 按 x[1]（距离）比较，
	// C++ 这里换成 pair<距离, 节点> 的小根堆，语义完全一致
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

	// 来自讲解064，dijkstra算法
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

	static long long compute() {
		dijkstra();
		long long ans = 0;
		for (int i = 0; i < x; i++) {
			if (distance[i] <= h) {
				ans += (h - distance[i]) / x + 1;
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code01_Elevator::h >> Code01_Elevator::x
		>> Code01_Elevator::y >> Code01_Elevator::z;
	// 原 java：h = io.nextLong() - 1，把「1层到 h层」平移成「0 到 h-1」
	Code01_Elevator::h -= 1;
	Code01_Elevator::prepare();
	for (int i = 0; i < Code01_Elevator::x; i++) {
		Code01_Elevator::addEdge(i, (i + Code01_Elevator::y) % Code01_Elevator::x,
				Code01_Elevator::y);
		Code01_Elevator::addEdge(i, (i + Code01_Elevator::z) % Code01_Elevator::x,
				Code01_Elevator::z);
	}
	cout << Code01_Elevator::compute() << "\n";
	return 0;
}
#endif