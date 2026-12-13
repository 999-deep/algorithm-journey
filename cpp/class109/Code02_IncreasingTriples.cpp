// ============================================================
// 第 109 集【扩展】树状数组相关题目  ·  Code02_IncreasingTriples
// 题目：升序三元组数量
//   给定数组 arr，若 i < j < k 且 arr[i] < arr[j] < arr[k]，则 (i,j,k) 是升序三元组，
//   返回数量。洛谷 P1637，n <= 30000。
// 题目链接：https://www.luogu.com.cn/problem/P1637
// 原文件  ：src/class109/Code02_IncreasingTriples.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_IncreasingTriples.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 升序三元组数量
// 给定一个数组arr，如果i < j < k且arr[i] < arr[j] < arr[k]
// 那么称(i, j, k)为一个升序三元组
// 返回arr中升序三元组的数量
// 测试链接 : https://www.luogu.com.cn/problem/P1637
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code02_IncreasingTriples {
public:
	static const int MAXN = 30001;

	inline static int arr[MAXN];

	// 原 Java 里这个数组叫 sort，与 std::sort 同名会冲突，
	// 这里改为 sortArr，只改名字，语义完全一致。
	inline static int sortArr[MAXN];

	// 维护信息 : 课上讲的up1数组
	// tree1不是up1数组，是up1数组的树状数组
	inline static long long tree1[MAXN];

	// 维护信息 : 课上讲的up2数组
	// tree2不是up2数组，是up2数组的树状数组
	inline static long long tree2[MAXN];

	inline static int n, m;

	static int lowbit(int i) {
		return i & -i;
	}

	static void add(long long* tree, int i, long long c) {
		while (i <= m) {
			tree[i] += c;
			i += lowbit(i);
		}
	}

	static long long sum(long long* tree, int i) {
		long long ans = 0;
		while (i > 0) {
			ans += tree[i];
			i -= lowbit(i);
		}
		return ans;
	}

	// 时间复杂度O(n * logn)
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
		// Java 的静态数组在一次运行里只用一次，C++ 的 tests 会反复调用 compute，
		// 这里显式清零，保证多组数据互不影响。
		fill(tree1, tree1 + m + 1, 0);
		fill(tree2, tree2 + m + 1, 0);
		long long ans = 0;
		for (int i = 1; i <= n; i++) {
			// 查询以当前值做结尾的升序三元组数量
			ans += sum(tree2, arr[i] - 1);
			// 更新以当前值做结尾的升序一元组数量
			add(tree1, arr[i], 1);
			// 更新以当前值做结尾的升序二元组数量
			add(tree2, arr[i], sum(tree1, arr[i] - 1));
		}
		return ans;
	}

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
	cin >> Code02_IncreasingTriples::n;
	for (int i = 1; i <= Code02_IncreasingTriples::n; i++) {
		cin >> Code02_IncreasingTriples::arr[i];
		Code02_IncreasingTriples::sortArr[i] = Code02_IncreasingTriples::arr[i];
	}
	cout << Code02_IncreasingTriples::compute() << '\n';
	return 0;
}
#endif