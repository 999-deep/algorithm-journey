// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code01_DescartesTree2
// 题目：笛卡尔树模版（洛谷 P5854，C++ 提交版）
//   同 Code01_DescartesTree1：O(n) 建小根笛卡尔树，
//   输出 i*(left[i]+1) 与 i*(right[i]+1) 的异或和。1 <= n <= 10^7
// 题目链接：https://www.luogu.com.cn/problem/P5854
// 原文件  ：src/class151/Code01_DescartesTree2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DescartesTree2.cpp -o Code02
// 说明    ：原 java 文件里放的是一段被整体注释掉的 C++ 参考实现，
//           本文件先把那段原文原样保留在注释里（见下），再给出可编译的同逻辑实现。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 笛卡尔树模版(C++版)
// 给定一个长度为n的数组arr，下标从1开始
// 构建一棵二叉树，下标按照搜索二叉树组织，值按照小根堆组织
// 建树的过程要求时间复杂度O(n)
// 建树之后，为了验证
// 打印，i * (left[i] + 1)，所有信息异或起来的值
// 打印，i * (right[i] + 1)，所有信息异或起来的值
// 1 <= n <= 10^7
// 测试链接 : https://www.luogu.com.cn/problem/P5854
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <vector>
//#include <stack>
//#include <cstdio>
//
//#define LL long long
//
//using namespace std;
//
//const int MAXN = 10000001;
//
//int arr[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int sta[MAXN];
//int n;
//
//void build() {
//    int top = 0;
//    for (int i = 1; i <= n; i++) {
//        int pos = top;
//        while (pos > 0 && arr[sta[pos]] > arr[i]) {
//            pos--;
//        }
//        if (pos > 0) {
//            rs[sta[pos]] = i;
//        }
//        if (pos < top) {
//            ls[i] = sta[pos + 1];
//        }
//        sta[++pos] = i;
//        top = pos;
//    }
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    cin >> n;
//    for (int i = 1; i <= n; i++) {
//        cin >> arr[i];
//    }
//    build();
//    long long ans1 = 0, ans2 = 0;
//    for (int i = 1; i <= n; i++) {
//        ans1 ^= 1LL * i * (ls[i] + 1);
//        ans2 ^= 1LL * i * (rs[i] + 1);
//    }
//    cout << ans1 << " " << ans2 << endl;
//    return 0;
//}

// ------------------------------------------------------------
// 上面这段就是原文件内容，下面按同一逻辑写成课程用的 struct 形式
// ------------------------------------------------------------
// 保留原 Java 类名
struct Code01_DescartesTree2 {

	static const int MAXN = 10000001;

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
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code01_DescartesTree2;
	cin >> T::n;
	for (int i = 1; i <= T::n; i++) {
		cin >> T::arr[i];
	}
	T::build();
	long long ans1 = 0, ans2 = 0;
	for (int i = 1; i <= T::n; i++) {
		ans1 ^= 1LL * i * (T::left[i] + 1);
		ans2 ^= 1LL * i * (T::right[i] + 1);
	}
	cout << ans1 << " " << ans2 << "\n";
	return 0;
}
#endif