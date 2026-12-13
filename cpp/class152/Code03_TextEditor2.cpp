// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code03_TextEditor2
// 文本编辑器，FHQ-Treap实现区间移动，C++版本（洛谷 P4008「文本编辑器」）
// 一开始文本为空，光标在文本开头，也就是1位置，请实现如下6种操作
// Move k     : 将光标移动到第k个字符之后，操作保证光标不会到非法位置
// Insert n s : 在光标处插入长度为n的字符串s，光标位置不变
// Delete n   : 删除光标后的n个字符，光标位置不变，操作保证有足够字符
// Get n      : 输出光标后的n个字符，光标位置不变，操作保证有足够字符
// Prev       : 光标前移一个字符，操作保证光标不会到非法位置
// Next       : 光标后移一个字符，操作保证光标不会到非法位置
// Insert操作时，字符串s中ASCII码在[32,126]范围上的字符一定有n个，其他字符请过滤掉
// 测试链接 : https://www.luogu.com.cn/problem/P4008
// 原文件  ：src/class152/Code03_TextEditor2.java
//           —— 这个 java 文件里没有任何 java 代码，整段就是被 // 注释掉的
//              C++ 参考实现（能在洛谷 AC 的提交版）。
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TextEditor2.cpp -o c03b
//           （2e6 个节点递归较深，建议加 -Wl,--stack,268435456）
// 说明    ：下面先把原文原样保留在注释里，再给出可编译的同逻辑 struct 版本；
//           struct 版数组名统一成 java 版的 key/left/right/size（原文是 ls/rs/siz）。
// ============================================================

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 文本编辑器，FHQ-Treap实现区间移动，C++版本
// 一开始文本为空，光标在文本开头，也就是1位置，请实现如下6种操作
// Move k     : 将光标移动到第k个字符之后，操作保证光标不会到非法位置
// Insert n s : 在光标处插入长度为n的字符串s，光标位置不变
// Delete n   : 删除光标后的n个字符，光标位置不变，操作保证有足够字符
// Get n      : 输出光标后的n个字符，光标位置不变，操作保证有足够字符
// Prev       : 光标前移一个字符，操作保证光标不会到非法位置
// Next       : 光标后移一个字符，操作保证光标不会到非法位置
// Insert操作时，字符串s中ASCII码在[32,126]范围上的字符一定有n个，其他字符请过滤掉
// 测试链接 : https://www.luogu.com.cn/problem/P4008
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <vector>
//#include <cstdlib>
//#include <cstring>
//#include <algorithm>
//using namespace std;
//
//const int MAXN = 2000001;
//
//int head = 0;
//int cnt = 0;
//char key[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//double priority[MAXN];
//char ans[MAXN];
//int ansi;
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
//}
//
//void split(int l, int r, int i, int rank) {
//    if (i == 0) {
//        rs[l] = ls[r] = 0;
//    } else {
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
//        rs[l] = merge(rs[l], r);
//        up(l);
//        return l;
//    } else {
//        ls[r] = merge(l, ls[r]);
//        up(r);
//        return r;
//    }
//}
//
//void inorder(int i) {
//    if (i != 0) {
//        inorder(ls[i]);
//        ans[++ansi] = key[i];
//        inorder(rs[i]);
//    }
//}
//
//int main() {
//    srand(time(0));
//    int pos = 0, len, l, m, lm, r;
//    int n;
//    cin >> n;
//    for (int i = 1; i <= n; i++) {
//        char op[10];
//        cin >> op;
//        if (op[0] == 'P') {
//            pos--;
//        } else if (op[0] == 'N') {
//            pos++;
//        } else if (op[0] == 'M') {
//            cin >> pos;
//        } else if (op[0] == 'I') {
//            cin >> len;
//            split(0, 0, head, pos);
//            l = rs[0];
//            r = ls[0];
//            for (int j = 1; j <= len; j++) {
//                char ch = getchar();
//                while (ch < 32 || ch > 126) {
//                    ch = getchar();
//                }
//                key[++cnt] = ch;
//                siz[cnt] = 1;
//                priority[cnt] = (double)rand() / RAND_MAX;
//                l = merge(l, cnt);
//            }
//            head = merge(l, r);
//        } else if (op[0] == 'D') {
//            cin >> len;
//            split(0, 0, head, pos + len);
//            lm = rs[0];
//            r = ls[0];
//            split(0, 0, lm, pos);
//            l = rs[0];
//            head = merge(l, r);
//        } else {
//            cin >> len;
//            split(0, 0, head, pos + len);
//            lm = rs[0];
//            r = ls[0];
//            split(0, 0, lm, pos);
//            l = rs[0];
//            m = ls[0];
//            ansi = 0;
//            inorder(m);
//            head = merge(merge(l, m), r);
//            for (int j = 1; j <= ansi; j++) {
//                cout << ans[j];
//            }
//            cout << '\n';
//        }
//    }
//    return 0;
//}

// ------------------------------------------------------------
// 上面这段就是原文件内容，下面按同一逻辑写成课程用的 struct 形式。
// 注意：这里刻意不开 ios::sync_with_stdio(false)，让 cin 和 getchar 走同一套
// stdio 缓冲，混用才安全（原 C++ 版同样没有关同步）。
// ------------------------------------------------------------
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

// 保留原 Java 类名
struct Code03_TextEditor2 {

	static const int MAXN = 2000001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static char key[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static double priority[MAXN];

	inline static char ans[MAXN];

	inline static int ansi;

	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			priority[i] = 0.0;
		}
		cnt = 0;
		head = 0;
		ansi = 0;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void split(int l, int r, int i, int rank) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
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
			right[l] = merge(right[l], r);
			up(l);
			return l;
		} else {
			left[r] = merge(l, left[r]);
			up(r);
			return r;
		}
	}

	static void inorder(int i) {
		if (i != 0) {
			inorder(left[i]);
			ans[++ansi] = key[i];
			inorder(right[i]);
		}
	}

	static void solve() {
		srand((unsigned) time(nullptr));
		int pos = 0, len, l, m, lm, r;
		int n;
		cin >> n;
		for (int i = 1; i <= n; i++) {
			char op[10];
			cin >> op;
			if (op[0] == 'P') {
				pos--;
			} else if (op[0] == 'N') {
				pos++;
			} else if (op[0] == 'M') {
				cin >> pos;
			} else if (op[0] == 'I') {
				cin >> len;
				split(0, 0, head, pos);
				l = right[0];
				r = left[0];
				for (int j = 1; j <= len; j++) {
					char ch = (char) getchar();
					while (ch < 32 || ch > 126) {
						ch = (char) getchar();
					}
					key[++cnt] = ch;
					size[cnt] = 1;
					priority[cnt] = (double) rand() / RAND_MAX;
					l = merge(l, cnt);
				}
				head = merge(l, r);
			} else if (op[0] == 'D') {
				cin >> len;
				split(0, 0, head, pos + len);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, pos);
				l = right[0];
				head = merge(l, r);
			} else {
				cin >> len;
				split(0, 0, head, pos + len);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, pos);
				l = right[0];
				m = left[0];
				ansi = 0;
				inorder(m);
				head = merge(merge(l, m), r);
				for (int j = 1; j <= ansi; j++) {
					cout << ans[j];
				}
				cout << '\n';
			}
		}
		cout.flush();
	}
};

#ifndef NO_MAIN
int main() {
	Code03_TextEditor2::init();
	Code03_TextEditor2::solve();
	return 0;
}
#endif