// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  Code03_CornField
// 题目：方伯伯的玉米田
//   长度为 n 的数组 arr，每次可选一个区间 [l,r] 让区间内数字都 +1，最多 k 次；
//   执行完后求最长不下降子序列的长度。
// 题目链接：https://www.luogu.com.cn/problem/P3287
// 原文件  ：src/class131/Code03_CornField.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CornField.cpp -o Code03
// 提交洛谷时把结构体名改成 Main，可以通过所有用例
// 数据范围：1 <= n <= 10^4，1 <= arr[i] <= 5000，2 <= k <= 500
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_CornField {

	static const int MAXN = 10001;

	static const int MAXK = 501;

	static const int MAXH = 5500;

	inline static int arr[MAXN];

	// 二维树状数组：第一维是高度（值），第二维是修改次数
	inline static int tree[MAXH + 1][MAXK + 1];

	inline static int n, k;

	static void update(int x, int y, int v) {
		for (int i = x; i <= MAXH; i += i & -i) {
			for (int j = y; j <= k + 1; j += j & -j) {
				tree[i][j] = std::max(tree[i][j], v);
			}
		}
	}

	static int max(int x, int y) {
		int ans = 0;
		for (int i = x; i > 0; i -= i & -i) {
			for (int j = y; j > 0; j -= j & -j) {
				ans = std::max(ans, tree[i][j]);
			}
		}
		return ans;
	}

	static int compute() {
		// 注意这里第二层for循环，j一定是从k~0的枚举
		// 课上进行了重点图解，防止同一个i产生的记录之间相互影响
		int v, dp;
		for (int i = 1; i <= n; i++) {
			for (int j = k; j >= 0; j--) {
				v = arr[i] + j;
				// 修改次数j，树状数组中对应的下标是j+1
				dp = max(v, j + 1) + 1;
				update(v, j + 1, dp);
			}
		}
		// 修改次数k，树状数组中对应的下标是k+1
		return max(MAXH, k + 1);
	}
};

#ifndef NO_MAIN
// 原 Java 的 main，输入输出格式完全保持一致
int main() {
	using S = Code03_CornField;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> S::n >> S::k)) return 0;
	for (int i = 1; i <= S::n; i++) {
		cin >> S::arr[i];
	}
	cout << S::compute() << "\n";
	return 0;
}
#endif