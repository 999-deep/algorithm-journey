// ============================================================
// 第 144 集【扩展】二项式定理证明和相关题目  ·  Code04_SplitWays1
// 题目：分割的方法数（真实大厂笔试题，对数器版本）
//   给定长度为 n 的数组 A，把它分成 B、C 两个数组，满足 A[i] = B[i] + C[i]，
//   B[i]、C[i] >= 1；要求 B 从左到右不降序，C 从左到右不升序。
//   返回有效划分的个数，对 1000000007 取模。
//   1 <= n <= 10^7，1 <= A[i] <= 10^7
// 题目链接：本题无洛谷链接；有同学找到的测试链接见 Code04_SplitWays2
// 原文件  ：src/class144/Code04_SplitWays1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SplitWays1.cpp -o Code04_1
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_SplitWays1 {

	// 暴力方法
	// 为了验证
	static int ways1(const vector<int>& arr) {
		int ans = 0;
		for (int b = 1, c = arr[0] - 1; b < arr[0]; b++, c--) {
			ans += f(arr, 1, b, c);
		}
		return ans;
	}

	static int f(const vector<int>& arr, int i, int preb, int prec) {
		if (i == (int) arr.size()) {
			return 1;
		}
		int ans = 0;
		for (int b = 1, c = arr[i] - 1; b < arr[i]; b++, c--) {
			if (preb <= b && prec >= c) {
				ans += f(arr, i + 1, b, c);
			}
		}
		return ans;
	}

	// 正式方法
	// 转化成杨辉三角
	static const int MOD = 1000000007;

	static int ways2(const vector<int>& arr) {
		int n = (int) arr.size();
		int k = arr[0] - 1;
		for (int i = 1; i < n && k > 0; i++) {
			if (arr[i - 1] > arr[i]) {
				k -= arr[i - 1] - arr[i];
			}
		}
		if (k <= 0) {
			return 0;
		}
		return c(k + n - 1, n);
	}

	// 组合公式
	static int c(int n, int k) {
		long long fac = 1;
		long long inv1 = 1;
		long long inv2 = 1;
		for (int i = 1; i <= n; i++) {
			fac = (fac * i) % MOD;
			if (i == k) {
				inv1 = power(fac, MOD - 2); // 费马小定理求逆元
			}
			if (i == n - k) {
				inv2 = power(fac, MOD - 2); // 费马小定理求逆元
			}
		}
		return (int) ((((fac * inv1) % MOD) * inv2) % MOD);
	}

	// 乘法快速幂
	static long long power(long long x, long long p) {
		long long ans = 1;
		while (p > 0) {
			if ((p & 1) == 1) {
				ans = (ans * x) % MOD;
			}
			x = (x * x) % MOD;
			p >>= 1;
		}
		return ans;
	}

	// 为了测试
	static vector<int> randomArray(int n, int v, mt19937& rng) {
		vector<int> ans(n);
		for (int i = 0; i < n; i++) {
			ans[i] = (int) (rng() % (unsigned) v) + 1;
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	// 原 java 用 Math.random()，这里换成 mt19937，行为一致（[1, v] 的均匀随机）
	mt19937 rng((unsigned) chrono::steady_clock::now().time_since_epoch().count());
	cout << "功能测试开始" << "\n";
	int N = 10;
	int V = 20;
	int test = 20000;
	for (int i = 0; i < test; i++) {
		int n = (int) (rng() % (unsigned) N) + 1;
		vector<int> arr = Code04_SplitWays1::randomArray(n, V, rng);
		int ans1 = Code04_SplitWays1::ways1(arr);
		int ans2 = Code04_SplitWays1::ways2(arr);
		if (ans1 != ans2) {
			cout << "出错了!" << "\n";
		}
	}
	cout << "功能测试结束" << "\n";

	cout << "==========" << "\n";

	cout << "性能测试开始" << "\n";
	int n = 10000000;
	int v = 10000000;
	long long start, end;
	vector<int> arr(n);
	cout << "随机生成的数据测试" << "\n";
	cout << "数组长度 : " << n << "\n";
	cout << "数值范围 : [" << 1 << "," << v << "]" << "\n";
	for (int i = 0; i < n; i++) {
		arr[i] = (int) (rng() % (unsigned) v) + 1;
	}
	start = (long long) chrono::duration_cast<chrono::milliseconds>(
			chrono::steady_clock::now().time_since_epoch()).count();
	// 原 java 直接调 ways2(arr) 丢掉返回值；C++ -O2 会把这种没有副作用的调用整个优化掉，
	// 计时就永远是 0，所以这里用一个 volatile 变量兜住返回值，保证真的跑了
	volatile int sink1 = Code04_SplitWays1::ways2(arr);
	(void) sink1;
	end = (long long) chrono::duration_cast<chrono::milliseconds>(
			chrono::steady_clock::now().time_since_epoch()).count();
	cout << "运行时间 : " << (end - start) << " 毫秒" << "\n";

	cout << "\n";

	cout << "运行最慢的数据测试" << "\n";
	cout << "数组长度 : " << n << "\n";
	cout << "数值都是 : " << v << "\n";
	cout << "这种情况其实是复杂度最高的情况" << "\n";
	for (int i = 0; i < n; i++) {
		arr[i] = v;
	}
	start = (long long) chrono::duration_cast<chrono::milliseconds>(
			chrono::steady_clock::now().time_since_epoch()).count();
	volatile int sink2 = Code04_SplitWays1::ways2(arr);
	(void) sink2;
	end = (long long) chrono::duration_cast<chrono::milliseconds>(
			chrono::steady_clock::now().time_since_epoch()).count();
	cout << "运行时间 : " << (end - start) << " 毫秒" << "\n";
	cout << "性能测试结束" << "\n";
	return 0;
}
#endif