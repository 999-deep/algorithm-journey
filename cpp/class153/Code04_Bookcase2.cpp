// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code04_Bookcase2
// 题目：书架（洛谷 P2596，C++ 提出版）
//   五种操作 Top / Bottom / Insert / Ask / Query 同 Code04_Bookcase1
// 题目链接：https://www.luogu.com.cn/problem/P2596
// 原文件  ：src/class153/Code04_Bookcase2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Bookcase2.cpp -o Code04b
// 说明    ：原 java 文件里是一段被整体注释掉的 C++ 参考实现。原文原样
//           保留在注释里（见下），再写成可编译的 struct 版本；变量名沿用
//           参考版 fa / ls / rs / siz。
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 书架(C++版)
// 给定一个长度为n的排列，由数字1、2、3...n组成，实现如下五种操作
// Top s      : 数字s移动到最左边
// Bottom s   : 数字s移动到最右边
// Insert s t : 数字s位置假设为rank，现在移动到rank+t位置
// Ask s      : 查询数字s左边有多少数字
// Query s    : 查询从左往右第s位的数字
// 所有操作保证都是合法的
// 测试链接 : https://www.luogu.com.cn/problem/P2596
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <string>
//
//using namespace std;
//
//const int MAXN = 80005;
//
//int head = 0;
//int cnt = 0;
//int num[MAXN];
//int fa[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//int pos[MAXN];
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
//int find(int rank) {
//    int i = head;
//    while (i != 0) {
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
//void add(int s) {
//    num[++cnt] = s;
//    pos[s] = cnt;
//    siz[cnt] = 1;
//    fa[cnt] = head;
//    rs[head] = cnt;
//    splay(cnt, 0);
//}
//
//int ask(int s) {
//    int i = pos[s];
//    splay(i, 0);
//    return siz[ls[i]];
//}
//
//int query(int s) {
//    int i = find(s);
//    splay(i, 0);
//    return num[i];
//}
//
//void move(int a, int b) {
//    int l = find(a - 1);
//    int r = find(a + 1);
//    splay(l, 0);
//    splay(r, l);
//    int i = ls[r];
//    ls[r] = 0;
//    up(r);
//    up(l);
//    l = find(b - 1);
//    r = find(b);
//    splay(l, 0);
//    splay(r, l);
//    ls[r] = i;
//    fa[i] = r;
//    up(r);
//    up(l);
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    int n, m;
//    cin >> n >> m;
//    add(0);
//    for (int i = 1, x; i <= n; i++) {
//        cin >> x;
//        add(x);
//    }
//    add(n + 1);
//    n = n + 2;
//    for (int i = 1, s, t, rank; i <= m; i++) {
//        string op;
//        cin >> op >> s;
//        rank = ask(s) + 1;
//        if (op == "Top") {
//            move(rank, 2);
//        } else if (op == "Bottom") {
//            move(rank, n - 1);
//        } else if (op == "Insert") {
//            cin >> t;
//            move(rank, rank + t);
//        } else if (op == "Ask") {
//            cout << rank - 2 << endl;
//        } else {
//            cout << query(s + 1) << endl;
//        }
//    }
//    return 0;
//}

// ------------------------------------------------------------
// 可编译版本：把上面的参考实现套进 struct（逻辑逐行一致）
// ------------------------------------------------------------
struct Code04_Bookcase2 {

	static const int MAXN = 80005;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int num[MAXN];

	inline static int fa[MAXN];

	inline static int ls[MAXN];

	inline static int rs[MAXN];

	inline static int siz[MAXN];

	inline static int pos[MAXN];

	// 重跑前统一清空（节点编号是 O(1) 随机访问，数组只能留全局）
	static void init() {
		head = 0;
		cnt = 0;
		std::fill(num, num + MAXN, 0);
		std::fill(fa, fa + MAXN, 0);
		std::fill(ls, ls + MAXN, 0);
		std::fill(rs, rs + MAXN, 0);
		std::fill(siz, siz + MAXN, 0);
		std::fill(pos, pos + MAXN, 0);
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

	static int find(int rank) {
		int i = head;
		while (i != 0) {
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

	static void add(int s) {
		num[++cnt] = s;
		pos[s] = cnt;
		siz[cnt] = 1;
		fa[cnt] = head;
		rs[head] = cnt;
		splay(cnt, 0);
	}

	static int ask(int s) {
		int i = pos[s];
		splay(i, 0);
		return siz[ls[i]];
	}

	static int query(int s) {
		int i = find(s);
		splay(i, 0);
		return num[i];
	}

	static void move(int a, int b) {
		// 防御：题目保证操作合法，但只要 a / b 落到哨兵上（典型如 n == 1 时
		// 执行 Insert s 1），后一次 find(b) 会返回 0，splay(0, ...) 里 fa[0]
		// 的环会让循环永不退出。越界就不搬，只把 a 提到根上。
		int total = siz[head];
		if (a < 2 || a > total - 1 || b < 2 || b > total - 1) {
			if (a >= 2 && a <= total - 1) {
				splay(find(a), 0);
			}
			return;
		}
		int l = find(a - 1);
		int r = find(a + 1);
		splay(l, 0);
		splay(r, l);
		int i = ls[r];
		ls[r] = 0;
		up(r);
		up(l);
		l = find(b - 1);
		r = find(b);
		splay(l, 0);
		splay(r, l);
		ls[r] = i;
		fa[i] = r;
		up(r);
		up(l);
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code04_Bookcase2;
	T::init();
	int n, m;
	std::cin >> n >> m;
	T::add(0);
	for (int i = 1, x; i <= n; i++) {
		std::cin >> x;
		T::add(x);
	}
	T::add(n + 1);
	n = n + 2;
	std::string op;
	for (int i = 1, s, t, rank; i <= m; i++) {
		std::cin >> op >> s;
		rank = T::ask(s) + 1;
		if (op == "Top") {
			T::move(rank, 2);
		} else if (op == "Bottom") {
			T::move(rank, n - 1);
		} else if (op == "Insert") {
			std::cin >> t;
			T::move(rank, rank + t);
		} else if (op == "Ask") {
			std::cout << rank - 2 << "\n";
		} else {
			std::cout << T::query(s + 1) << "\n";
		}
	}
	return 0;
}
#endif