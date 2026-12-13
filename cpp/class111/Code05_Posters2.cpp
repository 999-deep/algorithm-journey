// ============================================================
// 第 111 集【扩展】线段树专题2-线段树的离散化、二分搜索、特别修改  ·  Code05_Posters2
// 题目：贴海报（数据加强版，POJ 2528 Mayor's posters）
//   墙无限宽，依次贴 n 张等高的海报，第 i 张从 xi 到 yi；后来的覆盖前面的
//   返回还能看到的海报数量（露出一丁点也算）
// 题目链接：http://poj.org/problem?id=2528
// 原文件  ：src/class111/Code05_Posters2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Posters2.cpp -o Code05_2
// 说明    ：ACM 模式，多组数据；提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Posters2 {

	// 注意：Java 原版这里就是 10001，对应 n <= 10^4 的数据规模（题面写 1e5，数组按 1e4 开的）
	static const int MAXN = 10001;

	inline static int pl[MAXN];

	inline static int pr[MAXN];

	// 离散化坐标
	inline static int num[MAXN << 2];

	// 线段树的某个范围上是否被设置成了统一的海报
	// 如果poster[i] != 0，poster[i]表示统一海报的编号
	// 如果poster[i] == 0，表示该范围上没有海报或者海报编号没统一
	inline static int poster[MAXN << 4];

	// 某种海报编号是否已经被统计过了
	// 只在最后一次查询，最后统计海报数量的阶段时候使用
	inline static bool visited[MAXN];

	static int collect(int m) {
		sort(num + 1, num + m + 1);
		int size = 1;
		for (int i = 2; i <= m; i++) {
			if (num[size] != num[i]) {
				num[++size] = num[i];
			}
		}
		int cnt = size;
		for (int i = 2; i <= size; i++) {
			if (num[i - 1] + 1 < num[i]) {
				num[++cnt] = num[i - 1] + 1;
			}
		}
		sort(num + 1, num + cnt + 1);
		return cnt;
	}

	static int rank(int l, int r, int v) {
		int m;
		int ans = 0;
		while (l <= r) {
			m = (l + r) >> 1;
			if (num[m] >= v) {
				ans = m;
				r = m - 1;
			} else {
				l = m + 1;
			}
		}
		return ans;
	}

	static void down(int i) {
		if (poster[i] != 0) {
			poster[i << 1] = poster[i];
			poster[i << 1 | 1] = poster[i];
			poster[i] = 0;
		}
	}

	static void build(int l, int r, int i) {
		if (l < r) {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
		}
		poster[i] = 0;
	}

	static void update(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			poster[i] = jobv;
		} else {
			down(i);
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				update(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
		}
	}

	static int query(int jobl, int jobr, int l, int r, int i) {
		if (l == r) {
			if (poster[i] != 0 && !visited[poster[i]]) {
				visited[poster[i]] = true;
				return 1;
			} else {
				return 0;
			}
		} else {
			down(i);
			int mid = (l + r) >> 1;
			int ans = 0;
			if (jobl <= mid) {
				ans += query(jobl, jobr, l, mid, i << 1);
			}
			if (jobr > mid) {
				ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
			}
			return ans;
		}
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int cases;
	if (!(cin >> cases)) return 0;
	for (int t = 1; t <= cases; t++) {
		int n;
		cin >> n;
		int m = 0;
		for (int i = 1; i <= n; i++) {
			cin >> Code05_Posters2::pl[i] >> Code05_Posters2::pr[i];
			Code05_Posters2::num[++m] = Code05_Posters2::pl[i];
			Code05_Posters2::num[++m] = Code05_Posters2::pr[i];
		}
		m = Code05_Posters2::collect(m);
		Code05_Posters2::build(1, m, 1);
		for (int i = 1, jobl, jobr; i <= n; i++) {
			jobl = Code05_Posters2::rank(1, m, Code05_Posters2::pl[i]);
			jobr = Code05_Posters2::rank(1, m, Code05_Posters2::pr[i]);
			Code05_Posters2::update(jobl, jobr, i, 1, m, 1);
		}
		cout << Code05_Posters2::query(1, m, 1, m, 1) << '\n';
		fill(Code05_Posters2::visited + 1, Code05_Posters2::visited + n + 1, false);
	}
	cout.flush();
	return 0;
}
#endif