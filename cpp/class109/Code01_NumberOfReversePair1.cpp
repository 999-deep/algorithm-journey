// ============================================================
// 第 109 集【扩展】树状数组相关题目  ·  Code01_NumberOfReversePair1
// 题目：逆序对数量（归并分治）
//   给定长度为 n 的数组 arr，若 i < j 且 arr[i] > arr[j]，则 (i,j) 是一个逆序对，
//   求 arr 中逆序对数量。1 <= n <= 5*10^5，1 <= arr[i] <= 10^9。
// 题目链接：https://www.luogu.com.cn/problem/P1908
// 原文件  ：src/class109/Code01_NumberOfReversePair1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_NumberOfReversePair1.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 逆序对数量(归并分治)
// 给定一个长度为n的数组arr
// 如果 i < j 且 arr[i] > arr[j]
// 那么(i,j)就是一个逆序对
// 求arr中逆序对的数量
// 1 <= n <= 5 * 10^5
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P1908
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code01_NumberOfReversePair1 {
public:
	static const int MAXN = 500001;

	inline static int arr[MAXN];

	inline static int help[MAXN];

	inline static int n;

	static long long compute() {
		return f(1, n);
	}

	// 归并分治
	// 1) 统计i、j来自l~r范围的情况下，逆序对数量
	// 2) 统计完成后，让arr[l...r]变成有序的
	static long long f(int l, int r) {
		if (l == r) {
			return 0;
		}
		int m = (l + r) / 2;
		// 注意：Java 的 + 是严格从左到右求值，C++ 里 a + b + c 的求值顺序未指定，
		// 而 merge 依赖左右两半都已排好序，所以必须拆成三条语句强制顺序。
		// 原版有"把三次调用写在一个表达式里"的隐患，这里改成顺序执行，原因就是求值顺序。
		long long left = f(l, m);
		long long right = f(m + 1, r);
		long long cross = merge(l, m, r);
		return left + right + cross;
	}

	static long long merge(int l, int m, int r) {
		// i来自l.....m
		// j来自m+1...r
		// 统计有多少逆序对
		long long ans = 0;
		for (int i = m, j = r; i >= l; i--) {
			while (j >= m + 1 && arr[i] <= arr[j]) {
				j--;
			}
			ans += j - m;
		}
		// 左右部分合并，整体变有序，归并排序的过程
		int i = l;
		int a = l;
		int b = m + 1;
		while (a <= m && b <= r) {
			help[i++] = arr[a] <= arr[b] ? arr[a++] : arr[b++];
		}
		while (a <= m) {
			help[i++] = arr[a++];
		}
		while (b <= r) {
			help[i++] = arr[b++];
		}
		for (i = l; i <= r; i++) {
			arr[i] = help[i];
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code01_NumberOfReversePair1::n;
	for (int i = 1; i <= Code01_NumberOfReversePair1::n; i++) {
		cin >> Code01_NumberOfReversePair1::arr[i];
	}
	cout << Code01_NumberOfReversePair1::compute() << '\n';
	return 0;
}
#endif