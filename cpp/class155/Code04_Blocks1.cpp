// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code04_Blocks1
// 题目：Y的积木（洛谷 P2409）
//   n 个数组，每个数组必须选且只能选一个数，得到 n 个数的累加和；
//   打印所有方案中累加和前 k 小的方案各自的累加和，要求 O(k log k)。
//   1 <= n、mi <= 100，1 <= k <= 10^4，1 <= 数字 <= 100。
// 题目链接：https://www.luogu.com.cn/problem/P2409
// 原文件  ：src/class155/Code04_Blocks1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Blocks1.cpp -o Code04
// 提交时把结构体名改成 Main
// 思路    ：先把每个数组排序、取最小值当基准方案（累加和 first）；
//           左偏树的一个节点 = "把某个数组的选择从第 j 个换成第 j+1 个"这个行动的额外代价，
//           每次 clone 保证旧方案不被破坏（可持久化）；
//           小根堆里放各版本左偏树的头，堆顶就是下一个最小方案。
// ============================================================
#include <iostream>
#include <algorithm>

using namespace std;

// Y的积木，可持久化左偏树实现最优解，java版
// 一共有n个正数数组，给定每个数组的大小mi，以及每个数组的数字
// 每个数组必须选且只能选一个数字，就可以形成n个数字的挑选方案
// 所有这些方案中，有数字累加和第1小的方案、第2小的方案、第3小的方案...
// 打印，累加和前k小的方案，各自的累加和，要求实现O(k * log k)的解
// 1 <= n、mi <= 100
// 1 <= k <= 10^4
// 1 <= 数字 <= 100
// 测试链接 : https://www.luogu.com.cn/problem/P2409
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

struct Code04_Blocks1 {

	static const int MAXN = 101;
	static const int MAXM = 10001;
	static const int MAXK = 10001;
	static const int MAXT = 1000001;
	static const int INF = 10000001;

	static inline int n = 0, k = 0;

	// 所有数组的所有数字放在arr中
	static inline int arr[MAXM];
	// start[i] : 第i个数组的第一个数字在arr中的什么位置
	static inline int start[MAXN];
	// boundary[i] : 第i个数组的越界位置在arr中的什么位置
	static inline int boundary[MAXN];

	// 左偏树代表基于之前的某个方案，做出行动的可能性
	// 左偏树的头就代表这个最优行动，假设编号为h的节点是头
	// idx[h] : 最优行动来自哪个数组
	static inline int idx[MAXT];
	// jdx[h] : 最优行动要替换掉idx[h]数组中什么位置的数
	static inline int jdx[MAXT];
	// cost[h] : 基于之前的某个方案，最优行动会让累加和增加多少
	static inline int cost[MAXT];
	static inline int left[MAXT];
	static inline int right[MAXT];
	static inline int dist[MAXT];
	// pre[h] : 基于之前的某个方案，这个方案的累加和，标签信息
	static inline int pre[MAXT];
	static inline int cnt = 0;

	// heap是经典的小根堆，放着所有版本左偏树的头
	// 哪个左偏树的头节点，所代表方案的累加和最小，谁就放在heap的顶部
	static inline int heap[MAXK];
	static inline int heapSize = 0;

	// 收集答案
	static inline int ans[MAXK];

	static int init(int i, int j) {
		idx[++cnt] = i;
		jdx[cnt] = j;
		cost[cnt] = j + 1 < boundary[i] ? (arr[j + 1] - arr[j]) : INF;
		left[cnt] = right[cnt] = dist[cnt] = 0;
		// 原版靠数组全新保证 pre == 0，这里显式置 0，重复跑不串
		pre[cnt] = 0;
		return cnt;
	}

	static int clone(int i) {
		idx[++cnt] = idx[i];
		jdx[cnt] = jdx[i];
		cost[cnt] = cost[i];
		left[cnt] = left[i];
		right[cnt] = right[i];
		dist[cnt] = dist[i];
		pre[cnt] = 0;
		return cnt;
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

	static int pop(int i) {
		if (left[i] == 0 && right[i] == 0) {
			return 0;
		}
		if (left[i] == 0 || right[i] == 0) {
			return clone(left[i] + right[i]);
		}
		return merge(left[i], right[i]);
	}

	static bool compare(int i, int j) {
		return pre[i] + cost[i] < pre[j] + cost[j];
	}

	static void heapAdd(int i) {
		heap[++heapSize] = i;
		int cur = heapSize, up = cur / 2, tmp;
		while (cur > 1 && compare(heap[cur], heap[up])) {
			tmp = heap[up];
			heap[up] = heap[cur];
			heap[cur] = tmp;
			cur = up;
			up = cur / 2;
		}
	}

	static int heapPop() {
		int ans = heap[1];
		heap[1] = heap[heapSize--];
		int cur = 1, l = cur * 2, r = l + 1, best, tmp;
		while (l <= heapSize) {
			best = (r <= heapSize && compare(heap[r], heap[l])) ? r : l;
			best = compare(heap[best], heap[cur]) ? best : cur;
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

	// 初始化入口：清掉上一轮残留（arr/start/boundary 由调用方填）
	static void reset() {
		cnt = 0;
		heapSize = 0;
		fill(ans, ans + MAXK, 0);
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
		for (int ansi = 2, h1, h2; ansi <= k; ansi++) {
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
	using T = Code04_Blocks1;
	cin >> T::n >> T::k;
	T::reset();
	for (int i = 1, m, ai = 0; i <= T::n; i++) {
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