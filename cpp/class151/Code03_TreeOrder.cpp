// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code03_TreeOrder
// 题目：树的序（洛谷 P1377）
//   给定长度为 n 的数组 arr，表示依次插入数字，会形成一棵搜索二叉树；
//   同样形态的搜索二叉树可能对应很多插入序列，返回字典序最小的那个。
//   1 <= n <= 10^5（输入是 1..n 的一个排列）
// 题目链接：https://www.luogu.com.cn/problem/P1377
// 原文件  ：src/class151/Code03_TreeOrder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TreeOrder.cpp -o Code03
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树的序
// 给定一个长度为n的数组arr，表示依次插入数字，会形成一棵搜索二叉树
// 也许同样的一个序列，依次插入数字后，也能形成同样形态的搜索二叉树
// 请返回字典序尽量小的结果
// 1 <= n <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P1377
// 思路：arr[值] = 插入时刻，按「值」当下标建小根笛卡尔树，
//       堆序是插入时刻、中序是值的大小顺序 —— 这棵树就是那棵搜索二叉树；
//       它的先序（父先于子、且左子树全部比右子树小）就是字典序最小的插入序。

// 保留原 Java 类名
struct Code03_TreeOrder {

	static const int MAXN = 100001;

	inline static int arr[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int stack[MAXN];

	inline static int n;

	static void build() {
		for (int i = 1, top = 0, pos = 0; i <= n; i++) {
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

	// 防止递归爆栈用迭代的方式实现先序遍历
	// 遍历完 arr[1..n] 就是答案（原数组被覆盖，因为 arr 里的值已经用完了）
	static void pre() {
		int size = 1, i = 0, cur;
		while (size > 0) {
			cur = stack[size--];
			arr[++i] = cur;
			if (right[cur] != 0) {
				stack[++size] = right[cur];
			}
			if (left[cur] != 0) {
				stack[++size] = left[cur];
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code03_TreeOrder;
	cin >> T::n;
	for (int i = 1; i <= T::n; i++) {
		int v;
		cin >> v;
		T::arr[v] = i; // arr[值] = 插入时刻
	}
	T::build();
	T::pre();
	for (int i = 1; i <= T::n; i++) {
		cout << T::arr[i] << " ";
	}
	cout << "\n";
	return 0;
}
#endif