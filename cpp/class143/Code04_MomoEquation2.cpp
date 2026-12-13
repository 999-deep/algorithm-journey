// ============================================================
// 第 143 集【扩展】同余最短路  ·  Code04_MomoEquation2
// 题目：墨墨的等式（洛谷 P2371）—— 排序 + 两次转圈法
//   一共有 n 种正数，每种数可以选任意个（个数不能是负数），
//   问 [l...r] 范围内有多少个数能被这些数字累加得到。
//   0 <= n <= 12，0 <= 数值 <= 5*10^5，1 <= l <= r <= 10^12。
// 题目链接：https://www.luogu.com.cn/problem/P2371
// 原文件  ：src/class143/Code04_MomoEquation2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MomoEquation2.cpp -o Code04
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// 说明：本文件是「两次转圈法」版；Code04_MomoEquation1 是 dijkstra 版，
//       Code04_MomoEquation3 是去掉排序的两次转圈法版，三个版本答案一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MomoEquation2 {

	static const int MAXN = 500001;

	inline static long long inf = LLONG_MAX;

	inline static int v[MAXN];

	inline static long long dist[MAXN];

	inline static int n, x;

	inline static long long l, r;

	static int gcd(int a, int b) {
		return b == 0 ? a : gcd(b, a % b);
	}

	static long long compute() {
		sort(v + 1, v + n + 1);
		int size = 0;
		for (int i = 1; i <= n; i++) {
			if (v[i] != 0) {
				v[++size] = v[i];
			}
		}
		if (size == 0) {
			return 0;
		}
		x = v[1];
		fill(dist, dist + x, inf);
		dist[0] = 0;
		for (int i = 2, d; i <= size; i++) { // 出现基准数之外的其他数，更新最短路
			d = gcd(v[i], x); // 求最大公约数
			for (int j = 0; j < d; j++) { // j是每个子环的起点
				// 子环起点不一定是点权最小的点，所以转两圈
				for (int cur = j, next, circle = 0; circle < 2; circle += cur == j ? 1 : 0) {
					next = (cur + v[i]) % x;
					if (dist[cur] != inf) {
						dist[next] = min(dist[next], dist[cur] + v[i]);
					}
					cur = next;
				}
			}
		}
		long long ans = 0;
		for (int i = 0; i < x; i++) {
			if (r >= dist[i]) {
				ans += max(0LL, (r - dist[i]) / x + 1);
			}
			if (l >= dist[i]) {
				ans -= max(0LL, (l - dist[i]) / x + 1);
			}
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code04_MomoEquation2::n >> Code04_MomoEquation2::l >> Code04_MomoEquation2::r;
	Code04_MomoEquation2::l -= 1;
	for (int i = 1; i <= Code04_MomoEquation2::n; i++) {
		cin >> Code04_MomoEquation2::v[i];
	}
	cout << Code04_MomoEquation2::compute() << "\n";
	return 0;
}
#endif