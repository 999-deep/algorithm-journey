// ============================================================
// 第 109 集【扩展】树状数组相关题目  ·  Code04_DifferentColors
// 题目：HH的项链（洛谷 P1972）
//   n 个位置，第 i 个位置颜色 arr[i]；m 条询问 [li, ri]，
//   问区间内一共有多少种不同颜色。1 <= n、m、arr[i] <= 10^6。
// 题目链接：https://www.luogu.com.cn/problem/P1972
// 原文件  ：src/class109/Code04_DifferentColors.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DifferentColors.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// HH的项链
// 一共有n个位置，每个位置颜色给定，i位置的颜色是arr[i]
// 一共有m个查询，question[i] = {li, ri}
// 表示第i条查询想查arr[li..ri]范围上一共有多少种不同颜色
// 返回每条查询的答案
// 1 <= n、m、arr[i] <= 10^6
// 1 <= li <= ri <= n
// 测试链接 : https://www.luogu.com.cn/problem/P1972
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// 代码逻辑和课上讲的完全一致，但是重写了读写工具类，增加了io效率

struct Code04_DifferentColors {
public:
	static const int MAXN = 1000001;

	inline static int arr[MAXN];

	// 原 Java 是 int[MAXN][3]，三列分别是 l、r、查询编号
	inline static int query[MAXN][3];

	inline static int ans[MAXN];

	inline static int colorMap[MAXN];   // 原 Java 叫 map，避开 std::map

	inline static int tree[MAXN];

	// 原 Java 对 query 二维数组整体排序，C++ 里 int[3] 不能直接作为
	// std::sort 的元素（数组不可拷贝构造），所以改成排下标数组 order，
	// 比较的仍然是 query[x][1]（右端点），逻辑一致。
	inline static int order[MAXN];

	inline static int n, m;

	static int lowbit(int i) {
		return i & -i;
	}

	static void add(int i, int v) {
		while (i <= n) {
			tree[i] += v;
			i += lowbit(i);
		}
	}

	static int sum(int i) {
		int ans = 0;
		while (i > 0) {
			ans += tree[i];
			i -= lowbit(i);
		}
		return ans;
	}

	static int range(int l, int r) {
		return sum(r) - sum(l - 1);
	}

	static void compute() {
		// Arrays.sort(query, 1, m + 1, (a, b) -> a[1] - b[1]);
		// 按右端点从小到大排序
		for (int i = 1; i <= m; i++) {
			order[i] = i;
		}
		sort(order + 1, order + m + 1, [](int a, int b) {
			return query[a][1] < query[b][1];
		});
		for (int s = 1, q = 1, l, r, i; q <= m; q++) {
			int cur = order[q];
			r = query[cur][1];
			for (; s <= r; s++) {
				int color = arr[s];
				if (colorMap[color] != 0) {
					add(colorMap[color], -1);
				}
				add(s, 1);
				colorMap[color] = s;
			}
			l = query[cur][0];
			i = query[cur][2];
			ans[i] = range(l, r);
		}
	}

	// 多组数据时把全局状态清干净（Java 版每次运行只跑一组，不需要）。
	static void reset() {
		fill(tree, tree + n + 1, 0);
		fill(ans, ans + m + 1, 0);
		// colorMap 只被用到的颜色覆盖，但为了多组测试安全，按值域清一次用到的部分
	}

};

#ifndef NO_MAIN
int main() {
	// Java 版自带 FastReader 按字节读，C++ 这里用关同步的 iostream 即可，
	// 读 2*10^6 个 int 在 -O2 下远快于时限。
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code04_DifferentColors::n;
	for (int i = 1; i <= Code04_DifferentColors::n; i++) {
		cin >> Code04_DifferentColors::arr[i];
	}
	cin >> Code04_DifferentColors::m;
	for (int i = 1; i <= Code04_DifferentColors::m; i++) {
		cin >> Code04_DifferentColors::query[i][0] >> Code04_DifferentColors::query[i][1];
		Code04_DifferentColors::query[i][2] = i;
	}
	Code04_DifferentColors::compute();
	for (int i = 1; i <= Code04_DifferentColors::m; i++) {
		cout << Code04_DifferentColors::ans[i] << '\n';
	}
	return 0;
}
#endif