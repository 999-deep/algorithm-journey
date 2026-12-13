// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code04_LiteraryTree1
// 文艺平衡树，FHQ-Treap实现范围翻转，java版本（洛谷 P3391「文艺平衡树」）
// 长度为n的序列，下标从1开始，一开始序列为1, 2, ..., n
// 接下来会有k个操作，每个操作给定l，r，表示从l到r范围上的所有数字翻转
// 做完k次操作后，从左到右打印所有数字
// 1 <= n, k <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3391
// 原文件  ：src/class152/Code04_LiteraryTree1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LiteraryTree1.cpp -o c04a
// 输入    ：第一行 n k，之后 k 行 l r
// 说明    ：字段名 reverse 与 std::reverse 重名，但 reverse 是类作用域里的成员，
//           成员名优先、不会歧义，故按规范保留原名不改。
// ============================================================
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// 保留原 Java 类名，类写成 struct，字段全 public
struct Code04_LiteraryTree1 {

	static const int MAXN = 100001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static double priority[MAXN];

	inline static bool reverse[MAXN];

	inline static int ans[MAXN];

	inline static int ansi;

	// 静态数组统一在 init() 里清零，算法函数里不 memset
	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			priority[i] = 0.0;
			reverse[i] = false;
		}
		cnt = 0;
		head = 0;
		ansi = 0;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void down(int i) {
		if (reverse[i]) {
			int tmp = left[i];
			left[i] = right[i];
			right[i] = tmp;
			reverse[left[i]] = !reverse[left[i]];
			reverse[right[i]] = !reverse[right[i]];
			reverse[i] = false;
		}
	}

	static void split(int l, int r, int i, int rank) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			down(i);
			if (size[left[i]] + 1 <= rank) {
				right[l] = i;
				split(i, r, right[i], rank - size[left[i]] - 1);
			} else {
				left[r] = i;
				split(l, i, left[i], rank);
			}
			up(i);
		}
	}

	static int merge(int l, int r) {
		if (l == 0 || r == 0) {
			return l + r;
		}
		if (priority[l] >= priority[r]) {
			down(l);
			right[l] = merge(right[l], r);
			up(l);
			return l;
		} else {
			down(r);
			left[r] = merge(l, left[r]);
			up(r);
			return r;
		}
	}

	static void inorder(int i) {
		if (i != 0) {
			down(i);
			inorder(left[i]);
			ans[++ansi] = key[i];
			inorder(right[i]);
		}
	}

	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		srand((unsigned) time(nullptr));
		int n, k;
		cin >> n >> k;
		for (int i = 1; i <= n; i++) {
			key[++cnt] = i;
			size[cnt] = 1;
			priority[cnt] = (double) rand() / RAND_MAX;
			head = merge(head, cnt);
		}
		for (int i = 1, x, y, l, m, lm, r; i <= k; i++) {
			cin >> x >> y;
			split(0, 0, head, y);
			lm = right[0];
			r = left[0];
			split(0, 0, lm, x - 1);
			l = right[0];
			m = left[0];
			reverse[m] = !reverse[m];
			head = merge(merge(l, m), r);
		}
		ansi = 0;
		inorder(head);
		for (int i = 1; i <= ansi; i++) {
			cout << ans[i] << " ";
		}
		cout << "\n";
		cout.flush();
	}
};

#ifndef NO_MAIN
int main() {
	Code04_LiteraryTree1::init();
	Code04_LiteraryTree1::solve();
	return 0;
}
#endif