// ============================================================
// 第 111 集【扩展】线段树专题2-线段树的离散化、二分搜索、特别修改  ·  Code05_Posters1
// 题目：贴海报（洛谷 P3740 [HAOI2014] 贴海报）
//   墙高固定、长度 n，m 张海报高度都等于墙高；第 i 张从 x = xi 贴到 x = yi（依次贴，后来的覆盖前面的）
//   所有海报贴完，返回还能看到的海报数量（露出一丁点也算）
// 题目链接：https://www.luogu.com.cn/problem/P3740
// 原文件  ：src/class111/Code05_Posters1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Posters1.cpp -o Code05
// 说明    ：ACM 模式，提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Posters1 {

	static const int MAXM = 1001;

	inline static int pl[MAXM];

	inline static int pr[MAXM];

	// 离散化坐标
	inline static int num[MAXM << 2];

	// 线段树的某个范围上是否被设置成了统一的海报
	// 如果poster[i] != 0，poster[i]表示统一海报的编号
	// 如果poster[i] == 0，表示该范围上没有海报或者海报编号没统一
	inline static int poster[MAXM << 4];

	// 某种海报编号是否已经被统计过了
	// 只在最后一次查询，最后统计海报数量的阶段时候使用
	inline static bool visited[MAXM];

	static int collect(int m) {
		sort(num + 1, num + m + 1);
		int size = 1;
		for (int i = 2; i <= m; i++) {
			if (num[size] != num[i]) {
				num[++size] = num[i];
			}
		}
		int cnt = size;
		// 相邻两个坐标之间隔了不止一个点，就要补一个点进去
		// 否则「中间被隔开」的信息会丢，比如 1、5、6 三张海报的情况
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
	int n, m;
	if (!(cin >> n >> m)) return 0;
	int size = 0;
	Code05_Posters1::num[++size] = n;
	for (int i = 1; i <= m; i++) {
		cin >> Code05_Posters1::pl[i] >> Code05_Posters1::pr[i];
		Code05_Posters1::num[++size] = Code05_Posters1::pl[i];
		Code05_Posters1::num[++size] = Code05_Posters1::pr[i];
	}
	size = Code05_Posters1::collect(size);
	Code05_Posters1::build(1, size, 1);
	for (int i = 1, jobl, jobr; i <= m; i++) {
		jobl = Code05_Posters1::rank(1, size, Code05_Posters1::pl[i]);
		jobr = Code05_Posters1::rank(1, size, Code05_Posters1::pr[i]);
		Code05_Posters1::update(jobl, jobr, i, 1, size, 1);
	}
	cout << Code05_Posters1::query(1, Code05_Posters1::rank(1, size, n), 1, size, 1) << '\n';
	cout.flush();
	return 0;
}
#endif