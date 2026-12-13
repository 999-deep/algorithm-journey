// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code05_Periodni
// 题目：表格填数（洛谷 P6453 / Periodni）
//   给定长度为 n 的数组 arr，arr[i] 表示 i 位置上方正方形格子的数量，
//   1..n 每个位置是一根柱子，所有柱子紧靠在一起形成一个柱状图区域。
//   在这片区域里放 k 个相同的数字，要求没有任意两个数字在同一行或同一列；
//   但某一行中间断开（两个数字在这一行不连通）则不算同一行。返回方案数 % 1e9+7。
//   1 <= n、k <= 500，0 <= arr[i] <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P6453
// 原文件  ：src/class151/Code05_Periodni.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Periodni.cpp -o Code05
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 表格填数
// 给定一个长度为n的数组arr，arr[i]表示i位置上方的正方形格子数量
// 那么从1位置到n位置，每个位置就是一个直方图，所有的直方图紧靠在一起
// 在这片区域中，你要放入k个相同数字，不能有任意两个数字在同一行或者同一列
// 注意在这片区域中，如果某一行中间断开了，使得两个数字无法在这一行连通，则不算违规
// 返回填入数字的方法数，答案对 1000000007 取模
// 1 <= n、k <= 500    0 <= arr[i] <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P6453
// 因为本题给定的可用空间很少，所以数组为int类型，不用long类型
// 思路：小根笛卡尔树（根 = 整段最低的柱子），
//       把 [0, 柱高] 这些行按「高度差」分段，逐层做 dp：先合并左右子树的方案数(tmp)，
//       再在 [arr[fa]+1, arr[u]] 这些整行里挑 i-p 个不同列放数字，组合数是 C(width, i-p)*C(size[u]-p, i-p)*(i-p)!

// 保留原 Java 类名
struct Code05_Periodni {

	static const int MOD = 1000000007;

	static const int MAXN = 501;

	static const int MAXH = 1000000;

	// 所有数字
	inline static int arr[MAXN];

	// 阶乘余数表
	inline static int fac[MAXH + 1];

	// 阶乘逆元表
	inline static int inv[MAXH + 1];

	// 笛卡尔树需要
	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int stack[MAXN];

	// dfs需要
	inline static int size[MAXN];

	// dp是动态规划表
	inline static int dp[MAXN][MAXN];

	// tmp是动态规划的临时结果
	inline static int tmp[MAXN];

	inline static int n, k;

	static int power(long long x, long long p) {
		long long ans = 1;
		while (p > 0) {
			if ((p & 1) == 1) {
				ans = (ans * x) % MOD;
			}
			x = (x * x) % MOD;
			p >>= 1;
		}
		return (int) ans;
	}

	static int c(int n, int k) {
		return n < k ? 0 : (int) ((long long) fac[n] * inv[k] % MOD * inv[n - k] % MOD);
	}

	static void build() {
		fac[0] = fac[1] = inv[0] = 1;
		for (int i = 2; i <= MAXH; i++) {
			fac[i] = (int) ((long long) fac[i - 1] * i % MOD);
		}
		inv[MAXH] = power(fac[MAXH], MOD - 2);
		for (int i = MAXH - 1; i >= 1; i--) {
			inv[i] = (int) ((long long) inv[i + 1] * (i + 1) % MOD);
		}
		for (int i = 1, top = 0, pos; i <= n; i++) {
			pos = top;
			while (pos > 0 && arr[stack[pos]] > arr[i]) {
				pos--;
			}
			if (pos > 0) {
				right[stack[pos]] = i;
			}
			if (pos < top) {
				left[i] = stack[pos + 1];
			}
			stack[++pos] = i;
			top = pos;
		}
	}

	static void dfs(int u, int fa) {
		if (u == 0) {
			return;
		}
		dfs(left[u], u);
		dfs(right[u], u);
		size[u] = size[left[u]] + size[right[u]] + 1;
		fill(tmp, tmp + k + 1, 0);
		// 所有dfs过程都算上，这一部分的总复杂度O(n^2)
		for (int l = 0; l <= min(size[left[u]], k); l++) {
			for (int r = 0; r <= min(size[right[u]], k - l); r++) {
				tmp[l + r] = (int) (tmp[l + r] + (long long) dp[left[u]][l] * dp[right[u]][r] % MOD) % MOD;
			}
		}
		// 所有dfs过程都算上，这一部分的总复杂度O(min(n的3次方, n * k平方))
		for (int i = 0; i <= min(size[u], k); i++) {
			for (int p = 0; p <= i; p++) {
				dp[u][i] = (int) (dp[u][i] + (long long) c(size[u] - p, i - p) * c(arr[u] - arr[fa], i - p) % MOD
						* fac[i - p] % MOD * tmp[p] % MOD) % MOD;
			}
		}
	}

	static int compute() {
		build();
		dp[0][0] = 1;
		dfs(stack[1], 0);
		return dp[stack[1]][k];
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code05_Periodni;
	cin >> T::n >> T::k;
	for (int i = 1; i <= T::n; i++) {
		cin >> T::arr[i];
	}
	cout << T::compute() << "\n";
	return 0;
}
#endif