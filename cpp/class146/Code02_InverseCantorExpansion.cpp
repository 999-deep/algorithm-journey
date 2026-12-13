// ============================================================
// 第 146 集【扩展】康托展开、约瑟夫环、完美洗牌  ·  Code02_InverseCantorExpansion
// 题目：逆康托展开（洛谷 U72177）
//   1~n 的一个排列 s，它的排名是 x；求第 x+m 名的排列。
//   1 <= n <= 10^5，1 <= m <= 10^15，保证 x+m 不超过 n!。
// 题目链接：https://www.luogu.com.cn/problem/U72177
// 原文件  ：src/class146/Code02_InverseCantorExpansion.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_InverseCantorExpansion.cpp -o Code02
// 提交    ：提交洛谷时把结构体名改成 Main（原 java 注释也是这么写的）
//
// 【C++ 移植要点：一处必要改名】
//   原 Java 里线段树的累加和数组叫 sum，同时还有一个同名的查询方法 sum(...)，
//   Java 的字段和方法分属不同命名空间所以能共存；C++ 同一个类作用域里
//   数据成员和成员函数不能重名（否则报 'sum' redeclared as different kind of symbol）。
//   这里保留方法名 sum（调用处一字不改），把数组改名为 sumv，逻辑完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_InverseCantorExpansion {

	static const int MAXN = 100001;

	inline static long long arr[MAXN];

	// 线段树
	// 这种使用线段树的方式叫线段树二分
	// 讲解169的题目1，也涉及线段树二分
	// 原 Java 数组名叫 sum，与同名方法 sum(...) 在 C++ 里不能共存，故改名 sumv
	inline static int sumv[MAXN << 2];

	inline static int n;

	inline static long long m;

	// 初始化线段树，单点范围的初始累加和为1，认为所有数字都可用
	static void build(int l, int r, int i) {
		if (l == r) {
			sumv[i] = 1;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			sumv[i] = sumv[i << 1] + sumv[i << 1 | 1];
		}
	}

	// 单点jobi上，增加jobv，因为是单点更新，所以不需要建立懒更新机制
	static void add(int jobi, int jobv, int l, int r, int i) {
		if (l == r) {
			sumv[i] += jobv;
		} else {
			int mid = (l + r) >> 1;
			if (jobi <= mid) {
				add(jobi, jobv, l, mid, i << 1);
			} else {
				add(jobi, jobv, mid + 1, r, i << 1 | 1);
			}
			sumv[i] = sumv[i << 1] + sumv[i << 1 | 1];
		}
	}

	// 查询jobl~jobr范围的累加和
	static int sum(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sumv[i];
		}
		int mid = (l + r) >> 1;
		int ans = 0;
		if (jobl <= mid) {
			ans += sum(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += sum(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

	// 线段树上找到第k名的是什么，找到后删掉词频，返回的过程修改累加和
	static int getAndDelete(int k, int l, int r, int i) {
		int ans;
		if (l == r) {
			sumv[i]--;
			ans = l;
		} else {
			int mid = (l + r) >> 1;
			if (sumv[i << 1] >= k) {
				ans = getAndDelete(k, l, mid, i << 1);
			} else {
				ans = getAndDelete(k - sumv[i << 1], mid + 1, r, i << 1 | 1);
			}
			sumv[i] = sumv[i << 1] + sumv[i << 1 | 1];
		}
		return ans;
	}

	static void compute() {
		// 当前排列转化为阶乘进制的排名
		build(1, n, 1);
		for (int i = 1, x; i <= n; i++) {
			x = (int) arr[i];
			if (x == 1) {
				arr[i] = 0;
			} else {
				arr[i] = sum(1, x - 1, 1, n, 1);
			}
			add(x, -1, 1, n, 1);
		}
		// 当前排名加上m之后，得到新的排名，用阶乘进制表示
		arr[n] += m; // 最低位获得增加的幅度
		for (int i = n; i >= 1; i--) {
			// 往上进位多少
			arr[i - 1] += arr[i] / (n - i + 1);
			// 当前位是多少
			arr[i] %= n - i + 1;
		}
		// 根据阶乘进制转化为具体的排列
		build(1, n, 1);
		for (int i = 1; i <= n; i++) {
			arr[i] = getAndDelete((int) arr[i] + 1, 1, n, 1);
		}
	}
};

#ifndef NO_MAIN
int main() {
	// 原 Java main：n, m, 然后 n 个数
	if (scanf("%d %lld", &Code02_InverseCantorExpansion::n, &Code02_InverseCantorExpansion::m) != 2) {
		return 0;
	}
	int n = Code02_InverseCantorExpansion::n;
	for (int i = 1; i <= n; i++) {
		if (scanf("%lld", &Code02_InverseCantorExpansion::arr[i]) != 1) {
			return 0;
		}
	}
	Code02_InverseCantorExpansion::compute();
	for (int i = 1; i <= n; i++) {
		printf("%lld ", Code02_InverseCantorExpansion::arr[i]);
	}
	return 0;
}
#endif