// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code04_LiteraryTree2
// 文艺平衡树，FHQ-Treap实现范围翻转，C++版本（洛谷 P3391「文艺平衡树」）
// 长度为n的序列，下标从1开始，一开始序列为1, 2, ..., n
// 接下来会有k个操作，每个操作给定l，r，表示从l到r范围上的所有数字翻转
// 做完k次操作后，从左到右打印所有数字
// 1 <= n, k <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3391
// 原文件  ：src/class152/Code04_LiteraryTree2.java
//           —— 这个 java 文件里没有任何 java 代码，整段就是被 // 注释掉的
//              C++ 参考实现。
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LiteraryTree2.cpp -o c04b
// 输入    ：第一行 n k，之后 k 行 l r
// 说明    ：下面先把原文原样保留在注释里，再给出同逻辑的 struct 版本；
//           数组名统一成 java 版的 key/left/right/size，反向标记 laz 数组沿用
//           原文命名（原文叫 rev，java 版叫 reverse——reverse 与 std::reverse
//           重名，作类成员不冲突，保留）。
// ============================================================

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 文艺平衡树，FHQ-Treap实现范围翻转，C++版本
// 长度为n的序列，下标从1开始，一开始序列为1, 2, ..., n
// 接下来会有k个操作，每个操作给定l，r，表示从l到r范围上的所有数字翻转
// 做完k次操作后，从左到右打印所有数字
// 1 <= n, k <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3391
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <cstdio>
//#include <cstdlib>
//#include <cmath>
//#include <ctime>
//#include <cstring>
//#include <algorithm>
//using namespace std;
//
//const int MAXN = 100001;
//
//int head = 0;
//int cnt = 0;
//int key[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//double priority[MAXN];
//bool rev[MAXN];
//int ans[MAXN];
//int ansi;
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
//}
//
//void down(int i) {
//    if (rev[i]) {
//        swap(ls[i], rs[i]);
//        rev[ls[i]] ^= 1;
//        rev[rs[i]] ^= 1;
//        rev[i] = false;
//    }
//}
//
//void split(int l, int r, int i, int rank) {
//    if (i == 0) {
//        rs[l] = ls[r] = 0;
//    } else {
//        down(i);
//        if (siz[ls[i]] + 1 <= rank) {
//            rs[l] = i;
//            split(i, r, rs[i], rank - siz[ls[i]] - 1);
//        } else {
//            ls[r] = i;
//            split(l, i, ls[i], rank);
//        }
//        up(i);
//    }
//}
//
//int merge(int l, int r) {
//    if (l == 0 || r == 0) {
//        return l + r;
//    }
//    if (priority[l] >= priority[r]) {
//        down(l);
//        rs[l] = merge(rs[l], r);
//        up(l);
//        return l;
//    } else {
//        down(r);
//        ls[r] = merge(l, ls[r]);
//        up(r);
//        return r;
//    }
//}
//
//void inorder(int i) {
//    if (i != 0) {
//        down(i);
//        inorder(ls[i]);
//        ans[++ansi] = key[i];
//        inorder(rs[i]);
//    }
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    srand(time(0));
//    int n, k;
//    cin >> n >> k;
//    for (int i = 1; i <= n; i++) {
//        key[++cnt] = i;
//        siz[cnt] = 1;
//        priority[cnt] = (double)rand() / RAND_MAX;
//        head = merge(head, cnt);
//    }
//    for (int i = 1, x, y, l, m, lm, r; i <= k; i++) {
//        cin >> x >> y;
//        split(0, 0, head, y);
//        lm = rs[0];
//        r = ls[0];
//        split(0, 0, lm, x - 1);
//        l = rs[0];
//        m = ls[0];
//        rev[m] ^= 1;
//        head = merge(merge(l, m), r);
//    }
//    ansi = 0;
//    inorder(head);
//    for (int i = 1; i <= ansi; i++) {
//        cout << ans[i] << " ";
//    }
//    cout << endl;
//    return 0;
//}

// ------------------------------------------------------------
// 上面这段就是原文件内容，下面按同一逻辑写成课程用的 struct 形式。
// 反向标记数组沿用原文的 rev 命名（java 版叫 reverse，避开了 std::reverse 之外
// 没有别的含义；rev 更贴近原作者 C++ 的写法）。
// ------------------------------------------------------------
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// 保留原 Java 类名
struct Code04_LiteraryTree2 {

	static const int MAXN = 100001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static double priority[MAXN];

	inline static bool rev[MAXN];

	inline static int ans[MAXN];

	inline static int ansi;

	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			priority[i] = 0.0;
			rev[i] = false;
		}
		cnt = 0;
		head = 0;
		ansi = 0;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void down(int i) {
		if (rev[i]) {
			int tmp = left[i];
			left[i] = right[i];
			right[i] = tmp;
			rev[left[i]] = !rev[left[i]];
			rev[right[i]] = !rev[right[i]];
			rev[i] = false;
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
			rev[m] = !rev[m];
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
	Code04_LiteraryTree2::init();
	Code04_LiteraryTree2::solve();
	return 0;
}
#endif