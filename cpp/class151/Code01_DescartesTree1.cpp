// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code01_DescartesTree1
// 题目：笛卡尔树模版（洛谷 P5854）
//   给定一个长度为 n 的数组 arr，下标从 1 开始；
//   构建一棵二叉树，下标按照搜索二叉树组织，值按照小根堆组织，
//   建树要求 O(n)；建树后打印 i*(left[i]+1) 的异或和、
//   i*(right[i]+1) 的异或和，用来验证树形。
//   1 <= n <= 10^7
// 题目链接：https://www.luogu.com.cn/problem/P5854
// 原文件  ：src/class151/Code01_DescartesTree1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DescartesTree1.cpp -o Code01
// 说明    ：原 java 注释就写明——该实现是正确的，但 java 版本过不了全部测试点，
//           是洛谷没有照顾各语言实现导致的；C++ 版见 Code01_DescartesTree2，
//           两者逻辑完全一样。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 笛卡尔树模版(java版)
// 给定一个长度为n的数组arr，下标从1开始
// 构建一棵二叉树，下标按照搜索二叉树组织，值按照小根堆组织
// 建树的过程要求时间复杂度O(n)
// 建树之后，为了验证
// 打印，i * (left[i] + 1)，所有信息异或起来的值
// 打印，i * (right[i] + 1)，所有信息异或起来的值
// 1 <= n <= 10^7
// 测试链接 : https://www.luogu.com.cn/problem/P5854

// 保留原 Java 类名
struct Code01_DescartesTree1 {

	static const int MAXN = 10000001;

	inline static int arr[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	// 单调栈：栈底到栈顶，arr 的值单调不减
	inline static int stack[MAXN];

	inline static int n;

	// 一次线性扫描建树
	// 栈里存的是「右链」上的节点，新节点 i 从栈顶往下找到第一个值 <= arr[i] 的位置 pos
	// 1) pos 存在时，stack[pos] 的右孩子改成 i
	// 2) 原来挂在 stack[pos] 右孩子上的那棵子树（栈里 pos+1 位置），改成 i 的左孩子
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
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code01_DescartesTree1;
	cin >> T::n;
	for (int i = 1; i <= T::n; i++) {
		cin >> T::arr[i];
	}
	T::build();
	long long ans1 = 0, ans2 = 0;
	for (int i = 1; i <= T::n; i++) {
		ans1 ^= (long long) i * (T::left[i] + 1);
		ans2 ^= (long long) i * (T::right[i] + 1);
	}
	cout << ans1 << " " << ans2 << "\n";
	return 0;
}
#endif