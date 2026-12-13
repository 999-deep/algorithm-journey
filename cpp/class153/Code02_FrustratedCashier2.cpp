// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code02_FrustratedCashier2
// 题目：郁闷的出纳员（洛谷 P1486，C++ 提出版）
//   四种操作 I / A / S / F 同 Code02_FrustratedCashier1
// 题目链接：https://www.luogu.com.cn/problem/P1486
// 原文件  ：src/class153/Code02_FrustratedCashier2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FrustratedCashier2.cpp -o Code02b
// 说明    ：原 java 文件里是一段被整体注释掉的 C++ 参考实现。原文原样
//           保留在注释里（见下），再写成可编译的 struct 版本；变量名沿用
//           参考版 fa / ls / rs / siz，避免和 std::left / std::right /
//           std::size 撞名。
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 郁闷的出纳员(C++版)
// 最低薪水为limit，一旦员工薪水低于limit，员工会离职，实现如下四种操作
// I x : 新来员工初始薪水是x，如果x低于limit，该员工不会入职当然也不算离职
// A x : 所有员工的薪水都加上x
// S x : 所有员工的薪水都减去x，一旦有员工低于limit那么就会离职
// F x : 查询第x多的工资，如果x大于当前员工数量，打印-1
// 所有操作完成后，打印有多少员工在操作期间离开了公司
// 测试链接 : https://www.luogu.com.cn/problem/P1486
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <cstring>
//#include <algorithm>
//using namespace std;
//
//const int MAXN = 300001;
//
//int head = 0;
//int cnt = 0;
//int key[MAXN];
//int fa[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//int limit;
//int change = 0;
//int enter = 0;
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
//void add(int num) {
//    key[++cnt] = num;
//    siz[cnt] = 1;
//    if (head == 0) {
//        head = cnt;
//    } else {
//        int f = 0, i = head, son = 0;
//        while (i != 0) {
//            f = i;
//            if (key[i] <= num) {
//                son = 1;
//                i = rs[i];
//            } else {
//                son = 0;
//                i = ls[i];
//            }
//        }
//        if (son == 1) {
//            rs[f] = cnt;
//        } else {
//            ls[f] = cnt;
//        }
//        fa[cnt] = f;
//        splay(cnt, 0);
//    }
//}
//
//int index(int x) {
//    int i = head, last = head;
//    while (i != 0) {
//        last = i;
//        if (siz[ls[i]] >= x) {
//            i = ls[i];
//        } else if (siz[ls[i]] + 1 < x) {
//            x -= siz[ls[i]] + 1;
//            i = rs[i];
//        } else {
//            i = 0;
//        }
//    }
//    splay(last, 0);
//    return key[last];
//}
//
//void departure() {
//    int num = limit - change - 1;
//    int i = head, ans = 0;
//    while (i != 0) {
//        if (key[i] > num) {
//            ans = i;
//            i = ls[i];
//        } else {
//            i = rs[i];
//        }
//    }
//    if (ans == 0) {
//        head = 0;
//    } else {
//        splay(ans, 0);
//        ls[head] = 0;
//        up(head);
//    }
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    int n, x;
//    char op;
//    cin >> n >> limit;
//    for (int i = 1; i <= n; i++) {
//        cin >> op >> x;
//        if (op == 'I') {
//            if (x >= limit) {
//                enter++;
//                add(x - change);
//            }
//        } else if (op == 'A') {
//            change += x;
//        } else if (op == 'S') {
//            change -= x;
//            departure();
//        } else if (op == 'F') {
//            if (x > siz[head]) {
//                cout << -1 << endl;
//            } else {
//                cout << index(siz[head] - x + 1) + change << endl;
//            }
//        }
//    }
//    cout << enter - siz[head] << endl;
//    return 0;
//}

// ------------------------------------------------------------
// 可编译版本：把上面的参考实现套进 struct（逻辑逐行一致）
// ------------------------------------------------------------
struct Code02_FrustratedCashier2 {

	static const int MAXN = 300001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int fa[MAXN];

	inline static int ls[MAXN];

	inline static int rs[MAXN];

	inline static int siz[MAXN];

	inline static int limit;

	inline static int change = 0;

	inline static int enter = 0;

	// 重跑前统一清空（节点编号是 O(1) 随机访问，数组只能留全局）
	static void init() {
		head = 0;
		cnt = 0;
		limit = 0;
		change = 0;
		enter = 0;
		std::fill(key, key + MAXN, 0);
		std::fill(fa, fa + MAXN, 0);
		std::fill(ls, ls + MAXN, 0);
		std::fill(rs, rs + MAXN, 0);
		std::fill(siz, siz + MAXN, 0);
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

	static void add(int num) {
		key[++cnt] = num;
		siz[cnt] = 1;
		if (head == 0) {
			head = cnt;
		} else {
			int f = 0, i = head, son = 0;
			while (i != 0) {
				f = i;
				if (key[i] <= num) {
					son = 1;
					i = rs[i];
				} else {
					son = 0;
					i = ls[i];
				}
			}
			if (son == 1) {
				rs[f] = cnt;
			} else {
				ls[f] = cnt;
			}
			fa[cnt] = f;
			splay(cnt, 0);
		}
	}

	static int index(int x) {
		int i = head, last = head;
		while (i != 0) {
			last = i;
			if (siz[ls[i]] >= x) {
				i = ls[i];
			} else if (siz[ls[i]] + 1 < x) {
				x -= siz[ls[i]] + 1;
				i = rs[i];
			} else {
				i = 0;
			}
		}
		splay(last, 0);
		return key[last];
	}

	static void departure() {
		int num = limit - change - 1;
		int i = head, ans = 0;
		while (i != 0) {
			if (key[i] > num) {
				ans = i;
				i = ls[i];
			} else {
				i = rs[i];
			}
		}
		if (ans == 0) {
			head = 0;
		} else {
			splay(ans, 0);
			ls[head] = 0;
			up(head);
		}
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code02_FrustratedCashier2;
	T::init();
	int n, x;
	std::cin >> n >> T::limit;
	std::string op;
	for (int i = 1; i <= n; i++) {
		std::cin >> op >> x;
		if (op == "I") {
			if (x >= T::limit) {
				T::enter++;
				T::add(x - T::change);
			}
		} else if (op == "A") {
			T::change += x;
		} else if (op == "S") {
			T::change -= x;
			T::departure();
		} else if (op == "F") {
			if (x > T::siz[T::head]) {
				std::cout << -1 << "\n";
			} else {
				std::cout << T::index(T::siz[T::head] - x + 1) + T::change << "\n";
			}
		}
	}
	std::cout << T::enter - T::siz[T::head] << "\n";
	return 0;
}
#endif