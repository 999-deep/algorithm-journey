// ============================================================
// 第 143 集【扩展】同余最短路  ·  Code03_SmallMultiple
// 题目：正整数倍的最小数位和（AtCoder ARC084 B / 洛谷 AT_arc084_b）
//   给定整数 k，求 k 的某个正整数倍 s，使十进制下 s 的数位累加和最小。
//   不返回 s，只返回这个最小的数位和。2 <= k <= 10^5。
// 题目链接：https://www.luogu.com.cn/problem/AT_arc084_b
// 题目链接：https://atcoder.jp/contests/abc077/tasks/arc084_b
// 原文件  ：src/class143/Code03_SmallMultiple.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SmallMultiple.cpp -o Code03
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_SmallMultiple {

	static const int MAXK = 100001;

	inline static int k;

	// 01bfs需要
	// 原 Java 是 ArrayDeque<int[]>，元素为 {余数, 代价}
	inline static std::deque<std::pair<int, int>> dq;

	inline static bool visit[MAXK];

	// 来自讲解062，01bfs
	// 构造方式：从数字 1 出发，末尾添 0 代价 0、末尾加 1 代价 1，
	// 于是「数位和」就是路径代价，第一个走到余数 0 的代价就是答案
	static int bfs() {
		dq.clear();
		dq.push_front({ 1, 1 });
		while (!dq.empty()) {
			pair<int, int> cur = dq.front();
			dq.pop_front();
			int mod = cur.first;
			int cost = cur.second;
			if (!visit[mod]) {
				visit[mod] = true;
				if (mod == 0) {
					return cost;
				}
				dq.push_front({ (mod * 10) % k, cost });
				dq.push_back({ (mod + 1) % k, cost + 1 });
			}
		}
		return -1;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code03_SmallMultiple::k;
	cout << Code03_SmallMultiple::bfs() << "\n";
	return 0;
}
#endif