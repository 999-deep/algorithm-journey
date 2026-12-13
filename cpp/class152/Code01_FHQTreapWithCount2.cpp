// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code01_FHQTreapWithCount2
// 题目：FHQ-Treap，使用词频压缩（洛谷 P3369「普通平衡树」）
// 原文件  ：src/class152/Code01_FHQTreapWithCount2.java
//           —— 这个 java 文件里没有任何 java 代码，整段就是被 // 注释掉的
//              C++ 参考实现（作者课上直接发的 C++ 提交版）。
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_FHQTreapWithCount2.cpp -o c01b
// 说明    ：下面先把原文原样保留在注释里，再给出可编译的同逻辑 struct 版本
//           （数组名按 java 版统一成 key/count/left/right/size，函数名 rank 在
//             C++ 里作为成员函数不与 std::rank 冲突，故不改名）。
// ============================================================

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// FHQ-Treap，使用词频压缩，C++版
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
//int key_count[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//double priority[MAXN];
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + key_count[i];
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
//int find(int i, int num) {
//    if (i == 0) {
//        return 0;
//    }
//    if (key[i] == num) {
//        return i;
//    } else if (key[i] > num) {
//        return find(ls[i], num);
//    } else {
//        return find(rs[i], num);
//    }
//}
//
//void changeCount(int i, int num, int change) {
//    if (key[i] == num) {
//        key_count[i] += change;
//    } else if (key[i] > num) {
//        changeCount(ls[i], num, change);
//    } else {
//        changeCount(rs[i], num, change);
//    }
//    up(i);
//}
//
//void add(int num) {
//    if (find(head, num) != 0) {
//        changeCount(head, num, 1);
//    } else {
//        split(0, 0, head, num);
//        key[++cnt] = num;
//        key_count[cnt] = siz[cnt] = 1;
//        priority[cnt] = (double)rand() / RAND_MAX;
//        head = merge(merge(rs[0], cnt), ls[0]);
//    }
//}
//
//void remove(int num) {
//    int i = find(head, num);
//    if (i != 0) {
//        if (key_count[i] > 1) {
//            changeCount(head, num, -1);
//        } else {
//            split(0, 0, head, num);
//            int lm = rs[0];
//            int r = ls[0];
//            split(0, 0, lm, num - 1);
//            int l = rs[0];
//            head = merge(l, r);
//        }
//    }
//}
//
//int small(int i, int num) {
//    if (i == 0) {
//        return 0;
//    }
//    if (key[i] >= num) {
//        return small(ls[i], num);
//    } else {
//        return siz[ls[i]] + key_count[i] + small(rs[i], num);
//    }
//}
//
//int getRank(int num) {
//    return small(head, num) + 1;
//}
//
//int index(int i, int x) {
//    if (siz[ls[i]] >= x) {
//        return index(ls[i], x);
//    } else if (siz[ls[i]] + key_count[i] < x) {
//        return index(rs[i], x - siz[ls[i]] - key_count[i]);
//    }
//    return key[i];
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
// 保留原 C++ 版的函数名 getRank（C++ 里 rank 作为成员函数其实不冲突，
// 但原作者用的是 getRank，这里原样保留）。
// ------------------------------------------------------------
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>

using namespace std;

// 保留原 Java 类名
struct Code01_FHQTreapWithCount2 {

	static const int MAXN = 100001;

	// 整棵树的头节点编号
	inline static int head = 0;

	// 空间使用计数
	inline static int cnt = 0;

	// 节点的key值
	inline static int key[MAXN];

	// 节点key的计数
	inline static int key_count[MAXN];

	// 左孩子
	inline static int left[MAXN];

	// 右孩子
	inline static int right[MAXN];

	// 数字总数
	inline static int size[MAXN];

	// 节点优先级
	inline static double priority[MAXN];

	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			key_count[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			priority[i] = 0.0;
		}
		cnt = 0;
		head = 0;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + key_count[i];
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

	static int find(int i, int num) {
		if (i == 0) {
			return 0;
		}
		if (key[i] == num) {
			return i;
		} else if (key[i] > num) {
			return find(left[i], num);
		} else {
			return find(right[i], num);
		}
	}

	static void changeCount(int i, int num, int change) {
		if (key[i] == num) {
			key_count[i] += change;
		} else if (key[i] > num) {
			changeCount(left[i], num, change);
		} else {
			changeCount(right[i], num, change);
		}
		up(i);
	}

	static void add(int num) {
		if (find(head, num) != 0) {
			changeCount(head, num, 1);
		} else {
			split(0, 0, head, num);
			key[++cnt] = num;
			key_count[cnt] = size[cnt] = 1;
			priority[cnt] = (double) rand() / RAND_MAX;
			head = merge(merge(right[0], cnt), left[0]);
		}
	}

	static void remove(int num) {
		int i = find(head, num);
		if (i != 0) {
			if (key_count[i] > 1) {
				changeCount(head, num, -1);
			} else {
				split(0, 0, head, num);
				int lm = right[0];
				int r = left[0];
				split(0, 0, lm, num - 1);
				int l = right[0];
				head = merge(l, r);
			}
		}
	}

	static int small(int i, int num) {
		if (i == 0) {
			return 0;
		}
		if (key[i] >= num) {
			return small(left[i], num);
		} else {
			return size[left[i]] + key_count[i] + small(right[i], num);
		}
	}

	static int getRank(int num) {
		return small(head, num) + 1;
	}

	static int index(int i, int x) {
		if (size[left[i]] >= x) {
			return index(left[i], x);
		} else if (size[left[i]] + key_count[i] < x) {
			return index(right[i], x - size[left[i]] - key_count[i]);
		}
		return key[i];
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
	Code01_FHQTreapWithCount2::init();
	Code01_FHQTreapWithCount2::solve();
	return 0;
}
#endif