// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code06_RemovingBlocks
// 题目：砖块消除（洛谷 AT_agc028_b / AtCoder AGC028 B）
//   给定长度为 n 的数组 arr，arr[i] 是 i 号砖块的重量。每次选一个还没消除的砖块消除，
//   收益为它所在「联通区域」的重量之和；arr = {3,5,2,1} 时先消 5 得 3+5+2+1，
//   再消 1 得 2+1，再消 2 得 2，再消 3 得 3。共有 n! 种消除方案，
//   返回所有方案的收益总和，答案对 1e9+7 取模。1 <= n <= 1e5，1 <= arr[i] <= 1e9
// 题目链接：https://www.luogu.com.cn/problem/AT_agc028_b
//           https://atcoder.jp/contests/agc028/tasks/agc028_b
// 原文件  ：src/class151/Code06_RemovingBlocks.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_RemovingBlocks.cpp -o Code06
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 砖块消除
// 给定一个长度为n的数组arr，arr[i]为i号砖块的重量
// 选择一个没有消除的砖块进行消除，收益为被消除砖块联通区域的重量之和，比如arr = {3,5,2,1}
// 如果先消除5，那么获得3+5+2+1的收益，arr = {3,X,2,1}
// 如果再消除1，那么获得2+1的收益，arr = {3,X,2,X}
// 如果再消除2，那么获得2的收益，arr = {3,X,X,X}
// 如果再消除3，那么获得3的收益，arr = {X,X,X,X}
// 一共有n!种消除方案，返回所有消除方案的收益总和，答案对 1000000007 取模
// 1 <= n <= 10^5    1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/AT_agc028_b
// 测试链接 : https://atcoder.jp/contests/agc028/tasks/agc028_b
// 思路：按位置线性拆贡献。i 号砖块在「i 左边连续未消除的长度为 L、右边连续未消除的长度为 R」
//       这一刻被算进收益，它对全部 n! 种方案的贡献是 (1/(L+1) + 1/(R+1) - 1/1 去重) * n! * arr[i]，
//       累加后乘上 n! 即可。1/x 用线性递推逆元。

// 保留原 Java 类名
struct Code06_RemovingBlocks {

	static const int MOD = 1000000007;

	static const int MAXN = 100001;

	// 所有数字
	inline static int arr[MAXN];

	// 连续数字逆元表
	inline static int inv[MAXN];

	// sum[i] = (1/1 + 1/2 + 1/3 + ... + 1/i)，%MOD意义下的余数
	inline static int sum[MAXN];

	inline static int n;

	static void build() {
		inv[1] = 1;
		for (int i = 2; i <= n; i++) {
			inv[i] = (int) (MOD - (long long) inv[MOD % i] * (MOD / i) % MOD);
		}
		for (int i = 1; i <= n; i++) {
			sum[i] = (int) ((sum[i - 1] + inv[i]) % MOD);
		}
	}

	static long long compute() {
		build();
		long long ans = 0;
		for (int i = 1; i <= n; i++) {
			ans = (ans + ((long long) sum[i] + sum[n - i + 1] - 1) * arr[i]) % MOD;
		}
		for (int i = 1; i <= n; i++) {
			ans = ans * i % MOD;
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code06_RemovingBlocks;
	cin >> T::n;
	for (int i = 1; i <= T::n; i++) {
		cin >> T::arr[i];
	}
	cout << T::compute() << "\n";
	return 0;
}
#endif