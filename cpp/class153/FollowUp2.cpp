// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  FollowUp2
// 题目：Splay 树实现普通有序表（洛谷 P6136，强制在线，C++ 提出版）
//   六种操作同 Code01_Splay1，真实参数 x = 读入值 ^ lastAns，输出答案异或和
// 题目链接：https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class153/FollowUp2.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp2.cpp -o FollowUp2b
// 说明    ：原 java 文件里是一段被整体注释掉的 C++ 参考实现。原文原样
//           保留在注释里（见下），再写成可编译的 struct 版本；变量名沿用
//           参考版 key / fa / ls / rs / siz，排名方法叫 getRank。
// ============================================================
#include <iostream>
#include <algorithm>
#include <climits>

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// Splay树实现普通有序表，不用词频压缩，数据加强的测试，C++版
// 这个文件课上没有讲，测试数据加强了，而且有强制在线的要求
// 基本功能要求都是不变的，可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P6136
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <vector>
//#include <algorithm>
//#include <climits>
//
//using namespace std;
//
//const int MAXN = 2000001;
//
//int head = 0;
//int cnt = 0;
//int key[MAXN];
//int fa[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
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
//int getRank(int num) {
//    int i = head, last = head;
//    int ans = 0;
//    while (i != 0) {
//        last = i;
//        if (key[i] >= num) {
//            i = ls[i];
//        } else {
//            ans += siz[ls[i]] + 1;
//            i = rs[i];
//        }
//    }
//    splay(last, 0);
//    return ans + 1;
//}
//
//int index(int x) {
//    int i = find(x);
//    splay(i, 0);
//    return key[i];
//}
//
//int pre(int num) {
//    int i = head, last = head;
//    int ans = INT_MIN;
//    while (i != 0) {
//        last = i;
//        if (key[i] >= num) {
//            i = ls[i];
//        } else {
//            ans = max(ans, key[i]);
//            i = rs[i];
//        }
//    }
//    splay(last, 0);
//    return ans;
//}
//
//int post(int num) {
//    int i = head, last = head;
//    int ans = INT_MAX;
//    while (i != 0) {
//        last = i;
//        if (key[i] <= num) {
//            i = rs[i];
//        } else {
//            ans = min(ans, key[i]);
//            i = ls[i];
//        }
//    }
//    splay(last, 0);
//    return ans;
//}
//
//void remove(int num) {
//    int kth = getRank(num);
//    if (kth != getRank(num + 1)) {
//        int i = find(kth);
//        splay(i, 0);
//        if (ls[i] == 0) {
//            head = rs[i];
//        } else if (rs[i] == 0) {
//            head = ls[i];
//        } else {
//            int j = find(kth + 1);
//            splay(j, i);
//            ls[j] = ls[i];
//            fa[ls[j]] = j;
//            up(j);
//            head = j;
//        }
//        if (head != 0) {
//            fa[head] = 0;
//        }
//    }
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    int n, m, lastAns = 0, ans = 0;
//    cin >> n;
//    cin >> m;
//    for (int i = 1, num; i <= n; i++) {
//        cin >> num;
//        add(num);
//    }
//    for (int i = 1, op, x; i <= m; i++) {
//        cin >> op >> x;
//        x ^= lastAns;
//        if (op == 1) {
//            add(x);
//        } else if (op == 2) {
//            remove(x);
//        } else if (op == 3) {
//            lastAns = getRank(x);
//            ans ^= lastAns;
//        } else if (op == 4) {
//            lastAns = index(x);
//            ans ^= lastAns;
//        } else if (op == 5) {
//            lastAns = pre(x);
//            ans ^= lastAns;
//        } else {
//            lastAns = post(x);
//            ans ^= lastAns;
//        }
//    }
//    cout << ans << endl;
//    return 0;
//}

// ------------------------------------------------------------
// 可编译版本：把上面的参考实现套进 struct（逻辑逐行一致）
// ------------------------------------------------------------
struct FollowUp2 {

	static const int MAXN = 2000001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int fa[MAXN];

	inline static int ls[MAXN];

	inline static int rs[MAXN];

	inline static int siz[MAXN];

	// 重跑前统一清空（节点编号是 O(1) 随机访问，数组只能留全局）
	static void init() {
		head = 0;
		cnt = 0;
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

	static int getRank(int num) {
		int i = head, last = head;
		int ans = 0;
		while (i != 0) {
			last = i;
			if (key[i] >= num) {
				i = ls[i];
			} else {
				ans += siz[ls[i]] + 1;
				i = rs[i];
			}
		}
		splay(last, 0);
		return ans + 1;
	}

	static int index(int x) {
		int i = find(x);
		splay(i, 0);
		return key[i];
	}

	static int pre(int num) {
		int i = head, last = head;
		int ans = INT_MIN;
		while (i != 0) {
			last = i;
			if (key[i] >= num) {
				i = ls[i];
			} else {
				ans = std::max(ans, key[i]);
				i = rs[i];
			}
		}
		splay(last, 0);
		return ans;
	}

	static int post(int num) {
		int i = head, last = head;
		int ans = INT_MAX;
		while (i != 0) {
			last = i;
			if (key[i] <= num) {
				i = rs[i];
			} else {
				ans = std::min(ans, key[i]);
				i = ls[i];
			}
		}
		splay(last, 0);
		return ans;
	}

	static void remove(int num) {
		int kth = getRank(num);
		if (kth != getRank(num + 1)) {
			int i = find(kth);
			splay(i, 0);
			if (ls[i] == 0) {
				head = rs[i];
			} else if (rs[i] == 0) {
				head = ls[i];
			} else {
				int j = find(kth + 1);
				splay(j, i);
				ls[j] = ls[i];
				fa[ls[j]] = j;
				up(j);
				head = j;
			}
			if (head != 0) {
				fa[head] = 0;
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = FollowUp2;
	T::init();
	int n, m, lastAns = 0, ans = 0;
	std::cin >> n;
	std::cin >> m;
	for (int i = 1, num; i <= n; i++) {
		std::cin >> num;
		T::add(num);
	}
	for (int i = 1, op, x; i <= m; i++) {
		std::cin >> op >> x;
		x ^= lastAns;
		if (op == 1) {
			T::add(x);
		} else if (op == 2) {
			T::remove(x);
		} else if (op == 3) {
			lastAns = T::getRank(x);
			ans ^= lastAns;
		} else if (op == 4) {
			lastAns = T::index(x);
			ans ^= lastAns;
		} else if (op == 5) {
			lastAns = T::pre(x);
			ans ^= lastAns;
		} else {
			lastAns = T::post(x);
			ans ^= lastAns;
		}
	}
	std::cout << ans << "\n";
	return 0;
}
#endif