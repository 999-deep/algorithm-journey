// ============================================================
// 第 117 集【扩展】倍增算法和ST表  ·  Code01_FlagPlan
// 题目：国旗计划（洛谷 P4155 [SCOI2015] 国旗计划）
//   m 个点围成一个环，n 条线段 (a,b) 表示从 a 顺时针到 b；
//   保证所有线段能覆盖整个环、且线段之间互不包含（可重合）。
//   ans[x] = 一定选 x 号线段时，至少选几条线段能覆盖整个环。
// 题目链接：https://www.luogu.com.cn/problem/P4155
// 原文件  ：src/class117/Code01_FlagPlan.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_FlagPlan.cpp -o Code01
// 提交    ：把结构体名改成 Main 即可（原 java 注释也是这么说的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 国旗计划
// 给定点的数量m，点的编号1~m，所有点围成一个环
// i号点一定顺时针到达i+1号点，最终m号点顺指针回到1号点
// 给定n条线段，每条线段(a, b)，表示线段从点a顺时针到点b
// 输入数据保证所有线段可以把整个环覆盖
// 输入数据保证每条线段不会完全在另一条线段的内部
// 也就是线段之间可能有重合但一定互不包含
// 返回一个长度为n的结果数组ans，ans[x]表示一定选x号线段的情况下
// 至少选几条线段能覆盖整个环
// 测试链接 : https://www.luogu.com.cn/problem/P4155
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code01_FlagPlan {

	static const int MAXN = 200001;

	static const int LIMIT = 18;

	inline static int power;

	// 每条线段3个信息 : 线段编号、线段左边界、线段右边界
	inline static int line[MAXN << 1][3];

	// stjump[i][p] : 从i号线段出发，跳的次数是2的p次方，能到达的最右线段的编号
	inline static int stjump[MAXN << 1][LIMIT];

	inline static int ans[MAXN];

	inline static int n, m;

	// 排序辅助：下标数组 + 行缓存
	// Java 里 Arrays.sort(line, 1, n + 1, (a, b) -> a[1] - b[1]) 直接按行排序；
	// C++ 里 int[3] 不是可移动赋值的类型，std::sort 排不了行，
	// 所以先排下标、再用缓存 buf 按顺序写回 line[1..n]，结果与 Java 完全一致
	inline static int idx[MAXN];

	inline static int buf[MAXN][3];

	static void compute() {
		power = log2(n);
		build();
		for (int i = 1; i <= n; i++) {
			ans[line[i][0]] = jump(i);
		}
	}

	// <=n最接近的2的幂，是2的几次方
	static int log2(int n) {
		int ans = 0;
		while ((1 << ans) <= (n >> 1)) {
			ans++;
		}
		return ans;
	}

	static void build() {
		for (int i = 1; i <= n; i++) {
			if (line[i][1] > line[i][2]) {
				line[i][2] += m;
			}
		}
		for (int i = 1; i <= n; i++) {
			idx[i] = i;
		}
		sort(idx + 1, idx + n + 1, [](int a, int b) { return line[a][1] < line[b][1]; });
		for (int i = 1; i <= n; i++) {
			buf[i][0] = line[i][0];
			buf[i][1] = line[i][1];
			buf[i][2] = line[i][2];
		}
		for (int i = 1; i <= n; i++) {
			int from = idx[i];
			line[i][0] = buf[from][0];
			line[i][1] = buf[from][1];
			line[i][2] = buf[from][2];
		}
		for (int i = 1; i <= n; i++) {
			line[i + n][0] = line[i][0];
			line[i + n][1] = line[i][1] + m;
			line[i + n][2] = line[i][2] + m;
		}
		int e = n << 1;
		for (int i = 1, arrive = 1; i <= e; i++) {
			while (arrive + 1 <= e && line[arrive + 1][1] <= line[i][2]) {
				arrive++;
			}
			stjump[i][0] = arrive;
		}
		for (int p = 1; p <= power; p++) {
			for (int i = 1; i <= e; i++) {
				stjump[i][p] = stjump[stjump[i][p - 1]][p - 1];
			}
		}
	}

	static int jump(int i) {
		int aim = line[i][1] + m, cur = i, next, ans = 0;
		for (int p = power; p >= 0; p--) {
			next = stjump[cur][p];
			if (next != 0 && line[next][2] < aim) {
				ans += 1 << p;
				cur = next;
			}
		}
		return ans + 1 + 1;
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using S = Code01_FlagPlan;
	cin >> S::n >> S::m;
	if (!cin) {
		return 0;
	}
	for (int i = 1; i <= S::n; i++) {
		S::line[i][0] = i;
		cin >> S::line[i][1] >> S::line[i][2];
	}
	Code01_FlagPlan::compute();
	cout << Code01_FlagPlan::ans[1];
	for (int i = 2; i <= Code01_FlagPlan::n; i++) {
		cout << ' ' << Code01_FlagPlan::ans[i];
	}
	cout << '\n';
	return 0;
}
#endif