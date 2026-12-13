// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code04_CountingProblem
// 题目：序列计数（洛谷 CF1748E / Codeforces 1748E）
//   定义「最左端最大值位置」：一段范围上若有多个最大值，取最左那个的位置。
//   给定长度 n 的数组 A，求长度为 n、每个值都在 [1,m] 内的数组 B 的个数，
//   使得任意子范围上 A、B 的「最左端最大值位置」都相同，答案 % 1e9+7。
//   2 <= n、m <= 2*10^5，1 <= A[i] <= m，n*m <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/CF1748E
//           https://codeforces.com/problemset/problem/1748/E
// 原文件  ：src/class151/Code04_CountingProblem.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_CountingProblem.cpp -o Code04
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 序列计数
// 有一个概念叫，最左端最大值位置，表示一段范围上
// 如果最大值有一个，那么最大值所在的位置，就是最左端最大值位置
// 如果最大值有多个，最左的那个所在的位置，就是最左端最大值位置
// 给定一个长度为n的数组A，那么必然存在等长的数组B，当选择同样的子范围时
// 两者在这段范围上，最左端最大值位置是相同的，不仅存在这样的数组B，而且数量无限多
// 现在要求，数组B中的每个值都在[1,m]范围，返回有多少个这样的数组，答案对 1000000007 取模
// 2 <= n、m <= 2 * 10^5    1 <= A[i] <= m    n * m <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/CF1748E
// 测试链接 : https://codeforces.com/problemset/problem/1748/E

// 保留原 Java 类名
struct Code04_CountingProblem {

	static const int MOD = 1000000007;

	static const int MAXN = 1000001;

	// 所有数字
	inline static int arr[MAXN];

	// 笛卡尔树需要
	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int stack[MAXN];

	// tmp是动态规划的临时结果
	inline static long long tmp[MAXN];

	inline static int n, m;

	// 大根笛卡尔树：栈里保留 >= arr[i] 的，所以栈底是最大值，
	// 相等的值不会被弹掉，天然做到「最左端最大值」当根
	static void build() {
		for (int i = 1, top = 0, pos; i <= n; i++) {
			pos = top;
			while (pos > 0 && arr[stack[pos]] < arr[i]) {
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

	// dp[u][j]：子树 u 里，每个位置的值都 <= j 且保持同一棵最左最大笛卡尔树时的方案数
	// 转移：u 的值取 v（1..j），左边全部 <= v-1，右边全部 <= v
	//       dp[u][j] = dp[u][j-1] + dp[left][j-1] * dp[right][j]
	static void dfs(int u, vector<vector<int>>& dp) {
		if (u == 0) {
			return;
		}
		dfs(left[u], dp);
		dfs(right[u], dp);
		for (int j = 1; j <= m; j++) {
			tmp[j] = (long long) dp[left[u]][j - 1] * dp[right[u]][j] % MOD;
		}
		for (int j = 1; j <= m; j++) {
			dp[u][j] = (int) ((dp[u][j - 1] + tmp[j]) % MOD);
		}
	}

	static void clear() {
		fill(left + 1, left + n + 1, 0);
		fill(right + 1, right + n + 1, 0);
	}

	static long long compute() {
		build();
		// 虽然n * m <= 10^6，但是n和m，单独都是2 * 10^5规模
		// 所以提前准备固定大小的表是不可能的，空间根本接受不了
		// 所以根据此时具体的n和m的大小，临时申请动态规划表，总大小不超过10^6
		vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
		for (int j = 0; j <= m; j++) {
			// 没有节点时，不管要求节点值是什么，都默认有1种形态
			// 因为没有节点时，根本不影响任何决策
			dp[0][j] = 1;
		}
		dfs(stack[1], dp);
		clear();
		return dp[stack[1]][m];
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code04_CountingProblem;
	int cases;
	cin >> cases;
	for (int t = 1; t <= cases; t++) {
		cin >> T::n >> T::m;
		for (int i = 1; i <= T::n; i++) {
			cin >> T::arr[i];
		}
		cout << T::compute() << "\n";
	}
	return 0;
}
#endif