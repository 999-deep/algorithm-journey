// ============================================================
// 第 109 集【扩展】树状数组相关题目  ·  Code01_NumberOfReversePair2
// 题目：逆序对数量（值域树状数组）
//   同一道题 P1908 的第二种解法：离散化 + 树状数组，从右往左数。
//   1 <= n <= 5*10^5，1 <= arr[i] <= 10^9。
// 题目链接：https://www.luogu.com.cn/problem/P1908
// 原文件  ：src/class109/Code01_NumberOfReversePair2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_NumberOfReversePair2.cpp -o Code01b
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 逆序对数量(值域树状数组)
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

struct Code01_NumberOfReversePair2 {
public:
	static const int MAXN = 500001;

	inline static int arr[MAXN];

	inline static int sortArr[MAXN];

	inline static int tree[MAXN];

	inline static int n, m;

	static int lowbit(int i) {
		return i & -i;
	}

	static void add(int i, int v) {
		while (i <= m) {
			tree[i] += v;
			i += lowbit(i);
		}
	}

	// 1~i范围的累加和
	static long long sum(int i) {
		long long ans = 0;
		while (i > 0) {
			ans += tree[i];
			i -= lowbit(i);
		}
		return ans;
	}

	static long long compute() {
		// Arrays.sort(sort, 1, n + 1)
		sort(sortArr + 1, sortArr + n + 1);
		m = 1;
		for (int i = 2; i <= n; i++) {
			if (sortArr[m] != sortArr[i]) {
				sortArr[++m] = sortArr[i];
			}
		}
		for (int i = 1; i <= n; i++) {
			arr[i] = rank(arr[i]);
		}
		// 树状数组里只放词频，最大值 n <= 5*10^5，int 够用；
		// 但答案最大 n*(n-1)/2 约 1.25*10^11，必须用 long long。
		fill(tree, tree + m + 1, 0);
		long long ans = 0;
		for (int i = n; i >= 1; i--) {
			// 右边有多少数字是 <= 当前数值 - 1
			ans += sum(arr[i] - 1);
			// 增加当前数字的词频
			add(arr[i], 1);
		}
		return ans;
	}

	// 给定原始值v
	// 返回排名值(排序部分1~m中的下标)
	static int rank(int v) {
		int l = 1, r = m, mid;
		int ans = 0;
		while (l <= r) {
			mid = (l + r) / 2;
			if (sortArr[mid] >= v) {
				ans = mid;
				r = mid - 1;
			} else {
				l = mid + 1;
			}
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code01_NumberOfReversePair2::n;
	for (int i = 1; i <= Code01_NumberOfReversePair2::n; i++) {
		cin >> Code01_NumberOfReversePair2::arr[i];
		Code01_NumberOfReversePair2::sortArr[i] = Code01_NumberOfReversePair2::arr[i];
	}
	cout << Code01_NumberOfReversePair2::compute() << '\n';
	return 0;
}
#endif