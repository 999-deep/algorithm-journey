// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code04_Blocks2
// 题目：Y的积木（洛谷 P2409）—— 与 Code04_Blocks1 同一算法的第二个版本
// 原文件：src/class155/Code04_Blocks2.java（该 java 文件里原本只是一段注释掉的 C++）
// 编译：g++ -std=c++17 -O2 -Wall Code04_Blocks2.cpp -o Code04
// 提交时把结构体名改成 Main
// 与版本1的差别只在写法：孩子数组沿用原稿的 ls / rs，排序用 sort(arr+start, arr+boundary)。
// ============================================================
#include <iostream>
#include <algorithm>

using namespace std;

// Y的积木，可持久化左偏树实现最优解，C++版
// 一共有n个正数数组，给定每个数组的大小mi，以及每个数组的数字
// 每个数组必须选且只能选一个数字，就可以形成n个数字的挑选方案
// 所有这些方案中，有数字累加和第1小的方案、第2小的方案、第3小的方案...
// 打印，累加和前k小的方案，各自的累加和，要求实现O(k * log k)的解
// 1 <= n、mi <= 100
// 1 <= k <= 10^4
// 1 <= 数字 <= 100
// 测试链接 : https://www.luogu.com.cn/problem/P2409
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

struct Code04_Blocks2 {

	static const int MAXN = 101;
	static const int MAXM = 10001;
	static const int MAXK = 10001;
	static const int MAXT = 1000001;
	static const int INF = 10000001;

	static inline int n = 0, k = 0;

	static inline int arr[MAXM];
	static inline int start[MAXN];
	static inline int boundary[MAXN];

	static inline int idx[MAXT];
	static inline int jdx[MAXT];
	static inline int cost[MAXT];
	static inline int ls[MAXT];
	static inline int rs[MAXT];
	static inline int dist[MAXT];
	static inline int pre[MAXT];
	static inline int cnt = 0;

	static inline int heap[MAXK];
	static inline int heapSize = 0;

	static inline int ans[MAXK];

	static int init(int i, int j) {
		idx[++cnt] = i;
		jdx[cnt] = j;
		cost[cnt] = (j + 1 < boundary[i]) ? (arr[j + 1] - arr[j]) : INF;
		ls[cnt] = rs[cnt] = dist[cnt] = 0;
		// 原版靠数组全新保证 pre == 0，这里显式置 0
		pre[cnt] = 0;
		return cnt;
	}

	static int clone(int i) {
		idx[++cnt] = idx[i];
		jdx[cnt] = jdx[i];
		cost[cnt] = cost[i];
		ls[cnt] = ls[i];
		rs[cnt] = rs[i];
		dist[cnt] = dist[i];
		pre[cnt] = 0;
		return cnt;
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

	static int pop(int i) {
		if (ls[i] == 0 && rs[i] == 0) {
			return 0;
		}
		if (ls[i] == 0 || rs[i] == 0) {
			return clone(ls[i] + rs[i]);
		}
		return merge(ls[i], rs[i]);
	}

	static bool compare(int i, int j) {
		return pre[i] + cost[i] < pre[j] + cost[j];
	}

	static void heapAdd(int i) {
		heap[++heapSize] = i;
		int cur = heapSize, up = cur / 2;
		while (cur > 1 && compare(heap[cur], heap[up])) {
			swap(heap[cur], heap[up]);
			cur = up;
			up = cur / 2;
		}
	}

	static int heapPop() {
		int top = heap[1];
		heap[1] = heap[heapSize--];
		int cur = 1, l = 2, r = 3, best;
		while (l <= heapSize) {
			best = (r <= heapSize && compare(heap[r], heap[l])) ? r : l;
			best = compare(heap[best], heap[cur]) ? best : cur;
			if (best == cur) {
				break;
			}
			swap(heap[cur], heap[best]);
			cur = best;
			l = cur * 2;
			r = l + 1;
		}
		return top;
	}

	// 初始化入口
	static void reset() {
		cnt = 0;
		heapSize = 0;
		for (int i = 0; i < MAXK; i++) {
			ans[i] = 0;
		}
	}

	static void compute() {
		int first = 0;
		for (int i = 1; i <= n; i++) {
			sort(arr + start[i], arr + boundary[i]);
			first += arr[start[i]];
		}
		dist[0] = -1;
		int head = 0;
		for (int i = 1; i <= n; i++) {
			head = merge(head, init(i, start[i]));
		}
		pre[head] = first;
		ans[1] = first;
		heapAdd(head);
		for (int ansi = 2, h1, h2; ansi <= k; ++ansi) {
			// 题目保证 k 不超过方案总数，正常不会走到这里
			// 加一道防御：堆空了就停，剩余答案保持 0
			// （原版遇到越界输入时 heapPop 会读到残留的 heap[1]，给出的答案无意义）
			if (heapSize == 0) {
				break;
			}
			head = heapPop();
			ans[ansi] = pre[head] + cost[head];
			h1 = pop(head);
			if (h1 != 0) {
				pre[h1] = pre[head];
				heapAdd(h1);
			}
			if (jdx[head] + 1 < boundary[idx[head]]) {
				h2 = merge(h1, init(idx[head], jdx[head] + 1));
				pre[h2] = ans[ansi];
				heapAdd(h2);
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code04_Blocks2;
	cin >> T::n >> T::k;
	T::reset();
	int ai = 0;
	for (int i = 1; i <= T::n; i++) {
		int m;
		cin >> m;
		T::start[i] = ai + 1;
		for (int j = 1; j <= m; j++) {
			cin >> T::arr[++ai];
		}
		T::boundary[i] = T::start[i] + m;
	}
	T::compute();
	for (int i = 1; i <= T::k; i++) {
		cout << T::ans[i] << " ";
	}
	cout << "\n";
	return 0;
}
#endif