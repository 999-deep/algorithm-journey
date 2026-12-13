// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code02_FHQTreapWithoutCount2
// 题目：FHQ-Treap，不用词频压缩，FHQ-Treap最常规的实现（洛谷 P3369「普通平衡树」）
// 原文件  ：src/class152/Code02_FHQTreapWithoutCount2.java
//           —— 这个 java 文件里没有任何 java 代码，整段就是被 // 注释掉的
//              C++ 参考实现（课上直接发的 C++ 提交版）。
// 测试链接 : https://www.luogu.com.cn/problem/P3369
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FHQTreapWithoutCount2.cpp -o c02b
// 说明    ：下面先把原文原样保留在注释里，再给出可编译的同逻辑 struct 版本。
// ============================================================

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// FHQ-Treap，不用词频压缩，FHQ-Treap最常规的实现，C++版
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
//#include <cstdio>
//#include <cstdlib>
//#include <cstring>
//#include <algorithm>
//#include <climits>
//using namespace std;
//
//const int MAXN = 100001;
//int head = 0;
//int cnt = 0;
//int key[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//double priority[MAXN];
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
//}
//
//void split(int l, int r, int i, int num) {
//    if (i == 0) {
//        rs[l] = ls[r] = 0;
//    } else {
//        if (key[i] <= num) {
//            rs[l] = i;
//            split(i, r, rs[i], num);
//        } else {
//            ls[r] = i;
//            split(l, i, ls[i], num);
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
//void add(int num) {
//    split(0, 0, head, num);
//    key[++cnt] = num;
//    siz[cnt] = 1;
//    priority[cnt] = (double)rand() / RAND_MAX;
//    head = merge(merge(rs[0], cnt), ls[0]);
//}
//
//void remove(int num) {
//    split(0, 0, head, num);
//    int lm = rs[0];
//    int r = ls[0];
//    split(0, 0, lm, num - 1);
//    int l = rs[0];
//    int m = ls[0];
//    head = merge(merge(l, merge(ls[m], rs[m])), r);
//}
//
//int getRank(int num) {
//    split(0, 0, head, num - 1);
//    int ans = siz[rs[0]] + 1;
//    head = merge(rs[0], ls[0]);
//    return ans;
//}
//
//int index(int i, int x) {
//    if (siz[ls[i]] >= x) {
//        return index(ls[i], x);
//    } else if (siz[ls[i]] + 1 < x) {
//        return index(rs[i], x - siz[ls[i]] - 1);
//    } else {
//        return key[i];
//    }
//}
//
//int index(int x) {
//    return index(head, x);
//}
//
//int pre(int i, int num) {
//    if (i == 0) {
//        return INT_MIN;
//    }
//    if (key[i] >= num) {
//        return pre(ls[i], num);
//    } else {
//        return max(key[i], pre(rs[i], num));
//    }
//}
//
//int pre(int num) {
//    return pre(head, num);
//}
//
//int post(int i, int num) {
//    if (i == 0) {
//        return INT_MAX;
//    }
//    if (key[i] <= num) {
//        return post(rs[i], num);
//    } else {
//        return min(key[i], post(ls[i], num));
//    }
//}
//
//int post(int num) {
//    return post(head, num);
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    srand(time(0));
//    int n;
//    cin >> n;
//    for (int i = 1, op, x; i <= n; i++) {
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
// 上面这段就是原文件内容，下面按同一逻辑写成课程用的 struct 形式。
// 函数名保留原 C++ 版的 getRank（C++ 里 rank 作成员函数其实不冲突，
// 但原作者用的是 getRank，这里原样保留）。
// ------------------------------------------------------------
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>

using namespace std;

// 保留原 Java 类名
struct Code02_FHQTreapWithoutCount2 {

	static const int MAXN = 100001;

	// 整棵树的头节点编号
	inline static int head = 0;

	// 空间使用计数
	inline static int cnt = 0;

	// 节点的key值
	inline static int key[MAXN];

	// 左孩子
	inline static int left[MAXN];

	// 右孩子
	inline static int right[MAXN];

	// 节点总数
	inline static int size[MAXN];

	// 节点优先级
	inline static double priority[MAXN];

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
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void split(int l, int r, int i, int num) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			if (key[i] <= num) {
				right[l] = i;
				split(i, r, right[i], num);
			} else {
				left[r] = i;
				split(l, i, left[i], num);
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

	static void add(int num) {
		split(0, 0, head, num);
		key[++cnt] = num;
		size[cnt] = 1;
		priority[cnt] = (double) rand() / RAND_MAX;
		head = merge(merge(right[0], cnt), left[0]);
	}

	static void remove(int num) {
		split(0, 0, head, num);
		int lm = right[0];
		int r = left[0];
		split(0, 0, lm, num - 1);
		int l = right[0];
		int m = left[0];
		head = merge(merge(l, merge(left[m], right[m])), r);
	}

	static int getRank(int num) {
		split(0, 0, head, num - 1);
		int ans = size[right[0]] + 1;
		head = merge(right[0], left[0]);
		return ans;
	}

	static int index(int i, int x) {
		if (size[left[i]] >= x) {
			return index(left[i], x);
		} else if (size[left[i]] + 1 < x) {
			return index(right[i], x - size[left[i]] - 1);
		} else {
			return key[i];
		}
	}

	static int index(int x) {
		return index(head, x);
	}

	static int pre(int i, int num) {
		if (i == 0) {
			return INT_MIN;
		}
		if (key[i] >= num) {
			return pre(left[i], num);
		} else {
			return max(key[i], pre(right[i], num));
		}
	}

	static int pre(int num) {
		return pre(head, num);
	}

	static int post(int i, int num) {
		if (i == 0) {
			return INT_MAX;
		}
		if (key[i] <= num) {
			return post(right[i], num);
		} else {
			return min(key[i], post(left[i], num));
		}
	}

	static int post(int num) {
		return post(head, num);
	}

	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		srand((unsigned) time(nullptr));
		int n;
		cin >> n;
		for (int i = 1, op, x; i <= n; i++) {
			cin >> op >> x;
			if (op == 1) {
				add(x);
			} else if (op == 2) {
				remove(x);
			} else if (op == 3) {
				cout << getRank(x) << "\n";
			} else if (op == 4) {
				cout << index(x) << "\n";
			} else if (op == 5) {
				cout << pre(x) << "\n";
			} else {
				cout << post(x) << "\n";
			}
		}
		cout.flush();
	}
};

#ifndef NO_MAIN
int main() {
	Code02_FHQTreapWithoutCount2::init();
	Code02_FHQTreapWithoutCount2::solve();
	return 0;
}
#endif