// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code01_Splay2
// 题目：Splay 树的实现，不用词频压缩（洛谷 P3369，C++ 提出版）
//   六种操作同 Code01_Splay1；操作次数 <= 10^5，-10^7 <= x <= +10^7
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class153/Code01_Splay2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Splay2.cpp -o Code01b
// 说明    ：原 java 文件里其实是一段被整体注释掉的 C++ 参考实现。
//           按惯例把原文原样保留在注释里（见下），再把同一套逻辑写成
//           可编译的 struct 版本——这个文件就是「C++ 版」本身，
//           所以变量名沿用参考版：fa / ls / rs / siz，排名方法叫 getRank。
// ============================================================
#include <iostream>
#include <algorithm>
#include <climits>

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// Splay树的实现，不用词频压缩，C++版
// 实现一种结构，支持如下操作，要求单次调用的时间复杂度O(log n)
// 1，增加x，重复加入算多个词频
// 2，删除x，如果有多个，只删掉一个
// 3，查询x的排名，x的排名为，比x小的数的个数+1
// 4，查询数据中排名为x的数
// 5，查询x的前驱，x的前驱为，小于x的数中最大的数，不存在返回整数最小值
// 6，查询x的后继，x的后继为，大于x的数中最小的数，不存在返回整数最大值
// 所有操作的次数 <= 10^5
// -10^7 <= x <= +10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3369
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
//const int MAXN = 100001;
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
//    int n;
//    cin >> n;
//    for (int i = 0, op, x; i < n; i++) {
//        cin >> op >> x;
//        if (op == 1) {
//            add(x);
//        } else if (op == 2) {
//            remove(x);
//        } else if (op == 3) {
//            cout << getRank(x) << endl;
//        } else if (op == 4) {
//            cout << index(x) << endl;
//        } else if (op == 5) {
//            cout << pre(x) << endl;
//        } else {
//            cout << post(x) << endl;
//        }
//    }
//    return 0;
//}

// ------------------------------------------------------------
// 可编译版本：把上面的参考实现套进 struct（逻辑逐行一致）
// ------------------------------------------------------------
struct Code01_Splay2 {

	static const int MAXN = 100001;

	// 整棵树的头节点编号
	inline static int head = 0;

	// 分配了多少节点编号
	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int fa[MAXN];

	inline static int ls[MAXN];

	inline static int rs[MAXN];

	inline static int siz[MAXN];

	// 节点编号 -> 信息是 O(1) 随机访问，数组只能留全局；
	// 重跑前统一在 init() 里清，不在算法函数里 memset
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
	using T = Code01_Splay2;
	T::init();
	int n;
	std::cin >> n;
	for (int i = 0; i < n; i++) {
		int op, x;
		std::cin >> op >> x;
		if (op == 1) {
			T::add(x);
		} else if (op == 2) {
			T::remove(x);
		} else if (op == 3) {
			std::cout << T::getRank(x) << "\n";
		} else if (op == 4) {
			std::cout << T::index(x) << "\n";
		} else if (op == 5) {
			std::cout << T::pre(x) << "\n";
		} else {
			std::cout << T::post(x) << "\n";
		}
	}
	return 0;
}
#endif