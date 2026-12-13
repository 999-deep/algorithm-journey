// ============================================================
// 第 129 集【扩展】动态规划优化专题3-倍增优化  ·  Code04_FindNear
// 题目：寻找最近和次近
//   长度为 n 的数组 arr（下标 1~n，无重复值）。对 i 位置的数，只看右侧，
//   差值绝对值越小越近，距离相同则数值越小越近；求每个位置的第一近、第二近的位置和距离。
// 题目链接：无（有序表 + 手搓双向链表 双解法 + 对数器验证）
// 原文件  ：src/class129/Code04_FindNear.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FindNear.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_FindNear {

	static const int MAXN = 10001;

	inline static int arr[MAXN];

	inline static int n;

	inline static int to1[MAXN];
	inline static int dist1[MAXN];
	inline static int to2[MAXN];
	inline static int dist2[MAXN];

	// 如下三个数组只有near2方法需要
	inline static int rank_[MAXN][2];
	inline static int last[MAXN];
	inline static int next_[MAXN];

	// 有序表的实现
	static void near1() {
		// Java 的 TreeSet<int[]> 按 arr 值排序，这里用 map<值, 下标> 等价替代
		map<int, int> set;
		for (int i = n; i >= 1; i--) {
			to1[i] = 0;
			dist1[i] = 0;
			to2[i] = 0;
			dist2[i] = 0;
			// 此时集合里只有 i 右侧的位置，且 arr[i] 还没进集合
			auto it = set.lower_bound(arr[i]);   // 第一个 > arr[i] 的值，即 ceiling
			int p1 = 0, p2 = 0, p3 = 0, p4 = 0;
			if (it != set.begin()) {
				auto f1 = std::prev(it);         // floor
				p1 = f1->second;
				if (f1 != set.begin()) {
					p2 = std::prev(f1)->second;
				}
			}
			if (it != set.end()) {
				p3 = it->second;                 // ceiling
				auto f3 = std::next(it);
				if (f3 != set.end()) {
					p4 = f3->second;
				}
			}
			update(i, p1);
			update(i, p2);
			update(i, p3);
			update(i, p4);
			set[arr[i]] = i;
		}
	}

	// 数组手搓双向链表的实现
	static void near2() {
		for (int i = 1; i <= n; i++) {
			rank_[i][0] = i;
			rank_[i][1] = arr[i];
		}
		// 等价于 Arrays.sort(rank, 1, n + 1, (a, b) -> a[1] - b[1])
		vector<int> order(n);
		iota(order.begin(), order.end(), 1);
		sort(order.begin(), order.end(), [](int a, int b) {
			return arr[a] < arr[b];
		});
		for (int i = 1; i <= n; i++) {
			rank_[i][0] = order[i - 1];
			rank_[i][1] = arr[order[i - 1]];
		}
		rank_[0][0] = 0;
		rank_[n + 1][0] = 0;
		for (int i = 1; i <= n; i++) {
			last[rank_[i][0]] = rank_[i - 1][0];
			next_[rank_[i][0]] = rank_[i + 1][0];
		}
		for (int i = 1; i <= n; i++) {
			to1[i] = 0;
			dist1[i] = 0;
			to2[i] = 0;
			dist2[i] = 0;
			update(i, last[i]);
			update(i, last[last[i]]);
			update(i, next_[i]);
			update(i, next_[next_[i]]);
			del(i);
		}
	}

	// i位置右侧的j位置
	// 看看能不能更新i右侧的最近或者次近
	// 如果j==0则不更新
	static void update(int i, int j) {
		if (j == 0) {
			return;
		}
		int dist = (int)llabs((long long)arr[i] - (long long)arr[j]);
		if (to1[i] == 0 || dist < dist1[i] || (dist == dist1[i] && arr[j] < arr[to1[i]])) {
			to2[i] = to1[i];
			dist2[i] = dist1[i];
			to1[i] = j;
			dist1[i] = dist;
		} else if (to2[i] == 0 || dist < dist2[i] || (dist == dist2[i] && arr[j] < arr[to2[i]])) {
			to2[i] = j;
			dist2[i] = dist;
		}
	}

	// 双向链表中删掉i位置
	// 原方法名 delete 是 C++ 关键字，这里改名为 del（行为完全一致）
	static void del(int i) {
		int l = last[i];
		int r = next_[i];
		if (l != 0) {
			next_[l] = r;
		}
		if (r != 0) {
			last[r] = l;
		}
	}

	// 随机生成arr[1...n]确保没有重复数值
	// 为了测试
	static void random(int v) {
		unordered_set<int> set;
		for (int i = 1, cur; i <= n; i++) {
			do {
				cur = (int)(rand() % (2 * v)) - v;
			} while (set.count(cur));
			set.insert(cur);
			arr[i] = cur;
		}
	}

	// 如下四个数组用来做备份
	inline static int a[MAXN];
	inline static int b[MAXN];
	inline static int c[MAXN];
	inline static int d[MAXN];

	// 验证的过程
	// 为了测试
	static bool check() {
		// near1方法会设置to1、dist1、to2、dist2
		near1();
		// 把near1方法的结果备份
		for (int i = 1; i <= n; i++) {
			a[i] = to1[i];
			b[i] = dist1[i];
			c[i] = to2[i];
			d[i] = dist2[i];
		}
		// near2方法会再次设置to1、dist1、to2、dist2
		near2();
		// a、b、c、d，是near1生成的结果
		// to1、dist1、to2、dist2，是near2生成的结果
		for (int i = 1; i <= n; i++) {
			if (a[i] != to1[i] || b[i] != dist1[i]) {
				return false;
			}
		}
		for (int i = 1; i <= n; i++) {
			if (c[i] != to2[i] || d[i] != dist2[i]) {
				return false;
			}
		}
		return true;
	}
};

#ifndef NO_MAIN
// 对数器
// 为了测试
int main() {
	// 一定要确保arr中的数字无重复，所以让v大于n
	Code04_FindNear::n = 100;
	int v = 500;
	int testTime = 10000;
	srand((unsigned)time(nullptr));
	cout << "测试开始" << "\n";
	for (int i = 1; i <= testTime; i++) {
		Code04_FindNear::random(v);
		if (!Code04_FindNear::check()) {
			cout << "出错了!" << "\n";
		}
	}
	cout << "测试结束" << "\n";
	return 0;
}
#endif