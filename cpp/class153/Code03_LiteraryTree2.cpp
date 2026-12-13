// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code03_LiteraryTree2
// 题目：文艺平衡树（洛谷 P3391，C++ 提出版）
//   长度为 n 的序列 1..n，k 次区间翻转，最后输出整个序列
// 题目链接：https://www.luogu.com.cn/problem/P3391
// 原文件  ：src/class153/Code03_LiteraryTree2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LiteraryTree2.cpp -o Code03b
// 说明    ：原 java 文件里是一段被整体注释掉的 C++ 参考实现。原文原样
//           保留在注释里（见下），再写成可编译的 struct 版本；变量名沿用
//           参考版：fa / ls / rs / siz / rev / sta。
// ============================================================
#include <iostream>
#include <algorithm>

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 文艺平衡树，Splay实现范围翻转，C++版本
// 长度为n的序列，下标从1开始，一开始序列为1, 2, ..., n
// 接下来会有k个操作，每个操作给定l，r，表示从l到r范围上的所有数字翻转
// 做完k次操作后，从左到右打印所有数字
// 1 <= n, k <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3391
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//
//using namespace std;
//
//const int MAXN = 100005;
//
//int head = 0;
//int cnt = 0;
//int num[MAXN];
//int fa[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//bool rev[MAXN];
//int sta[MAXN];
//int si;
//int ans[MAXN];
//int ai;
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
//}
//
//int lr(int i) {
//    return rs[fa[i]] == i ? 1 : 0;
//}
//
//void rotate(int i) {
//    int f = fa[i], g = fa[f], soni = lr(i), sonf = lr(f);
//    if (soni == 1) {
//        rs[f] = ls[i];
//        if (rs[f] != 0) {
//            fa[rs[f]] = f;
//        }
//        ls[i] = f;
//    } else {
//        ls[f] = rs[i];
//        if (ls[f] != 0) {
//            fa[ls[f]] = f;
//        }
//        rs[i] = f;
//    }
//    if (g != 0) {
//        if (sonf == 1) {
//            rs[g] = i;
//        } else {
//            ls[g] = i;
//        }
//    }
//    fa[f] = i;
//    fa[i] = g;
//    up(f);
//    up(i);
//}
//
//void splay(int i, int goal) {
//    int f = fa[i], g = fa[f];
//    while (f != goal) {
//        if (g != goal) {
//            if (lr(i) == lr(f)) {
//                rotate(f);
//            } else {
//                rotate(i);
//            }
//        }
//        rotate(i);
//        f = fa[i];
//        g = fa[f];
//    }
//    if (goal == 0) {
//        head = i;
//    }
//}
//
//void down(int i) {
//    if (rev[i]) {
//        rev[ls[i]] = !rev[ls[i]];
//        rev[rs[i]] = !rev[rs[i]];
//        int tmp = ls[i];
//        ls[i] = rs[i];
//        rs[i] = tmp;
//        rev[i] = false;
//    }
//}
//
//int find(int rank) {
//    int i = head;
//    while (i != 0) {
//        down(i);
//        if (siz[ls[i]] + 1 == rank) {
//            return i;
//        } else if (siz[ls[i]] >= rank) {
//            i = ls[i];
//        } else {
//            rank -= siz[ls[i]] + 1;
//            i = rs[i];
//        }
//    }
//    return 0;
//}
//
//void add(int x) {
//    num[++cnt] = x;
//    siz[cnt] = 1;
//    fa[cnt] = head;
//    rs[head] = cnt;
//    splay(cnt, 0);
//}
//
//void reverse(int l, int r) {
//    int i = find(l - 1);
//    int j = find(r + 1);
//    splay(i, 0);
//    splay(j, i);
//    rev[ls[rs[head]]] = !rev[ls[rs[head]]];
//}
//
//void inorder(int i) {
//    if (i != 0) {
//        down(i);
//        inorder(ls[i]);
//        ans[++ai] = num[i];
//        inorder(rs[i]);
//    }
//}
//
//void inorder() {
//    si = 0;
//    int i = head;
//    while (si != 0 || i != 0) {
//        if (i != 0) {
//            down(i);
//            sta[++si] = i;
//            i = ls[i];
//        } else {
//            i = sta[si--];
//            ans[++ai] = num[i];
//            i = rs[i];
//        }
//    }
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    int n, m;
//    cin >> n >> m;
//    add(0);
//    for (int i = 1; i <= n; i++) {
//        add(i);
//    }
//    add(0);
//    for (int i = 1, x, y; i <= m; i++) {
//        cin >> x >> y;
//        reverse(x + 1, y + 1);
//    }
//    ai = 0;
//    // inorder(head);
//    inorder();
//    for (int i = 2; i < ai; i++) {
//        cout << ans[i] << " ";
//    }
//    cout << endl;
//    return 0;
//}

// ------------------------------------------------------------
// 可编译版本：把上面的参考实现套进 struct（逻辑逐行一致）
// ------------------------------------------------------------
struct Code03_LiteraryTree2 {

	static const int MAXN = 100005;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int num[MAXN];

	inline static int fa[MAXN];

	inline static int ls[MAXN];

	inline static int rs[MAXN];

	inline static int siz[MAXN];

	inline static bool rev[MAXN];

	inline static int sta[MAXN];

	inline static int si;

	inline static int ans[MAXN];

	inline static int ai;

	// 重跑前统一清空（节点编号是 O(1) 随机访问，数组只能留全局）
	static void init() {
		head = 0;
		cnt = 0;
		si = 0;
		ai = 0;
		std::fill(num, num + MAXN, 0);
		std::fill(fa, fa + MAXN, 0);
		std::fill(ls, ls + MAXN, 0);
		std::fill(rs, rs + MAXN, 0);
		std::fill(siz, siz + MAXN, 0);
		std::fill(rev, rev + MAXN, false);
		std::fill(ans, ans + MAXN, 0);
	}

	static void up(int i) {
		siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
	}

	static int lr(int i) {
		return rs[fa[i]] == i ? 1 : 0;
	}

	static void rotate(int i) {
		int f = fa[i], g = fa[f], soni = lr(i), sonf = lr(f);
		if (soni == 1) {
			rs[f] = ls[i];
			if (rs[f] != 0) {
				fa[rs[f]] = f;
			}
			ls[i] = f;
		} else {
			ls[f] = rs[i];
			if (ls[f] != 0) {
				fa[ls[f]] = f;
			}
			rs[i] = f;
		}
		if (g != 0) {
			if (sonf == 1) {
				rs[g] = i;
			} else {
				ls[g] = i;
			}
		}
		fa[f] = i;
		fa[i] = g;
		up(f);
		up(i);
	}

	static void splay(int i, int goal) {
		int f = fa[i], g = fa[f];
		while (f != goal) {
			if (g != goal) {
				if (lr(i) == lr(f)) {
					rotate(f);
				} else {
					rotate(i);
				}
			}
			rotate(i);
			f = fa[i];
			g = fa[f];
		}
		if (goal == 0) {
			head = i;
		}
	}

	static void down(int i) {
		if (rev[i]) {
			rev[ls[i]] = !rev[ls[i]];
			rev[rs[i]] = !rev[rs[i]];
			int tmp = ls[i];
			ls[i] = rs[i];
			rs[i] = tmp;
			rev[i] = false;
		}
	}

	static int find(int rank) {
		int i = head;
		while (i != 0) {
			down(i);
			if (siz[ls[i]] + 1 == rank) {
				return i;
			} else if (siz[ls[i]] >= rank) {
				i = ls[i];
			} else {
				rank -= siz[ls[i]] + 1;
				i = rs[i];
			}
		}
		return 0;
	}

	static void add(int x) {
		num[++cnt] = x;
		siz[cnt] = 1;
		fa[cnt] = head;
		rs[head] = cnt;
		splay(cnt, 0);
	}

	// 注意l永远不会是最左位置，r永远不会是最右位置
	// 因为最左和最右位置提前加入了预备值，永远不会修改
	static void reverse(int l, int r) {
		int i = find(l - 1);
		int j = find(r + 1);
		splay(i, 0);
		splay(j, i);
		rev[ls[rs[head]]] = !rev[ls[rs[head]]];
	}

	// 递归方式实现二叉树中序遍历
	// 对本题来说，递归不会爆栈，但其实是有风险的
	static void inorder(int i) {
		if (i != 0) {
			down(i);
			inorder(ls[i]);
			ans[++ai] = num[i];
			inorder(rs[i]);
		}
	}

	// 迭代方式实现二叉树中序遍历，防止递归爆栈
	// 不懂的话，看讲解018，迭代方式实现二叉树中序遍历
	// 遍历时候懒更新任务也要下发
	static void inorder() {
		si = 0;
		int i = head;
		while (si != 0 || i != 0) {
			if (i != 0) {
				down(i);
				sta[++si] = i;
				i = ls[i];
			} else {
				i = sta[si--];
				ans[++ai] = num[i];
				i = rs[i];
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code03_LiteraryTree2;
	T::init();
	int n, m;
	std::cin >> n >> m;
	T::add(0);
	for (int i = 1; i <= n; i++) {
		T::add(i);
	}
	T::add(0);
	for (int i = 1, x, y; i <= m; i++) {
		std::cin >> x >> y;
		T::reverse(x + 1, y + 1);
	}
	T::ai = 0;
	// T::inorder(T::head);   // 递归版，本题不用
	T::inorder();
	for (int i = 2; i < T::ai; i++) {
		std::cout << T::ans[i] << " ";
	}
	std::cout << "\n";
	return 0;
}
#endif