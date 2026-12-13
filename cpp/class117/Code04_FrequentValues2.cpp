// ============================================================
// 第 117 集【扩展】倍增算法和ST表  ·  Code04_FrequentValues2
// 题目：出现次数最多的数有几个（UVA 11235 Frequent values）
//   多组数据：每组 n 个**非降序**的数 + m 次询问，
//   每次问 arr[l..r] 上出现次数最多的数出现了几次；n = 0 结束。
// 题目查看：https://www.luogu.com.cn/problem/UVA11235
// 题目提交：https://vjudge.net/problem/UVA-11235
// 原文件  ：src/class117/Code04_FrequentValues2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FrequentValues2.cpp -o Code04_2
// 提交    ：把结构体名改成 Main 即可（原 java 注释也是这么说的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 出现次数最多的数有几个
// 给定一个长度为n的数组arr，该数组一定是有序的
// 一共有m次查询，每次查询arr[l~r]上出现次数最多的数有几个
// 题目查看 : https://www.luogu.com.cn/problem/UVA11235
// 题目提交 : https://vjudge.net/problem/UVA-11235
// 洛谷上提交会发生远程连接错误，需要绑定一个UVA账号再提交
// 也可以注册一个vjudge账号来提交，不过如果UVA链接不上就需要等
// 其实用对数器验证即可，我肯定是提交通过测试了的
// 提交以下的code，提交时请把类名改成"Main"

struct Code04_FrequentValues2 {

	static const int MAXN = 100001;

	static const int LIMIT = 17;

	inline static int arr[MAXN];

	inline static int log2[MAXN];

	inline static int bucket[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int stmax[MAXN][LIMIT];

	static void build(int n) {
		// 题目给定的数值范围-100000 ~ +100000
		// 把arr[0]设置成不会到达的数字即可
		arr[0] = -23333333;
		int cnt = 0;
		for (int i = 1; i <= n; i++) {
			if (arr[i - 1] != arr[i]) {
				right[cnt] = i - 1;
				left[++cnt] = i;
			}
			bucket[i] = cnt;
		}
		right[cnt] = n;
		log2[0] = -1;
		for (int i = 1; i <= cnt; i++) {
			log2[i] = log2[i >> 1] + 1;
			stmax[i][0] = right[i] - left[i] + 1;
		}
		for (int p = 1; p <= log2[cnt]; p++) {
			for (int i = 1; i + (1 << p) - 1 <= cnt; i++) {
				stmax[i][p] = max(stmax[i][p - 1], stmax[i + (1 << (p - 1))][p - 1]);
			}
		}
	}

	static int query(int l, int r) {
		if (l > r) {
			int tmp = l;
			l = r;
			r = tmp;
		}
		int lbucket = bucket[l];
		int rbucket = bucket[r];
		if (lbucket == rbucket) {
			return r - l + 1;
		}
		int a = right[lbucket] - l + 1, b = r - left[rbucket] + 1, c = 0;
		if (lbucket + 1 < rbucket) {
			int from = lbucket + 1, to = rbucket - 1, p = log2[to - from + 1];
			c = max(stmax[from][p], stmax[to - (1 << p) + 1][p]);
		}
		return max(max(a, b), c);
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	while (cin >> n) {
		if (n == 0) {
			break;
		}
		int m;
		cin >> m;
		for (int i = 1; i <= n; i++) {
			cin >> Code04_FrequentValues2::arr[i];
		}
		Code04_FrequentValues2::build(n);
		for (int i = 1, l, r; i <= m; i++) {
			cin >> l >> r;
			cout << Code04_FrequentValues2::query(l, r) << '\n';
		}
	}
	return 0;
}
#endif