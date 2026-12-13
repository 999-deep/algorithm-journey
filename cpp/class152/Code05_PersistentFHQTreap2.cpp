// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code05_PersistentFHQTreap2
// 可持久化平衡树，FHQ-Treap实现，不用词频压缩，C++版（洛谷 P3835）
// 认为一开始是0版本的树，为空树，实现如下操作，操作一共发生n次
// v 1 x : 基于v版本的树，增加一个x，生成新版本的树
// v 2 x : 基于v版本的树，删除一个x，生成新版本的树
// v 3 x : 基于v版本的树，查询x的排名，生成新版本的树状况=v版本状况
// v 4 x : 基于v版本的树，查询数据中排名为x的数，生成新版本的树状况=v版本状况
// v 5 x : 基于v版本的树，查询x的前驱，生成新版本的树状况=v版本状况
// v 6 x : 基于v版本的树，查询x的后继，生成新版本的树状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的树，但v版本不会变化
// 如果x的前驱不存在，返回-2^31 + 1，如果x的后继不存在，返回+2^31 - 1
// 1 <= n <= 5 * 10^5
// -10^9 <= x <= +10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3835
// 原文件  ：src/class152/Code05_PersistentFHQTreap2.java
//           —— 这个 java 文件里没有任何 java 代码，整段就是被 // 注释掉的
//              C++ 参考实现。
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_PersistentFHQTreap2.cpp -o c05b
// 输入    ：第一行 n，之后 n 行 v op x（无强制在线，x 直接读）
// ============================================================

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 可持久化平衡树，FHQ-Treap实现，不用词频压缩，C++版
// 认为一开始是0版本的树，为空树，实现如下操作，操作一共发生n次
// v 1 x : 基于v版本的树，增加一个x，生成新版本的树
// v 2 x : 基于v版本的树，删除一个x，生成新版本的树
// v 3 x : 基于v版本的树，查询x的排名，生成新版本的树状况=v版本状况
// v 4 x : 基于v版本的树，查询数据中排名为x的数，生成新版本的树状况=v版本状况
// v 5 x : 基于v版本的树，查询x的前驱，生成新版本的树状况=v版本状况
// v 6 x : 基于v版本的树，查询x的后继，生成新版本的树状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的树，但v版本不会变化
// 如果x的前驱不存在，返回-2^31 + 1，如果x的后继不存在，返回+2^31 - 1
// 1 <= n <= 5 * 10^5
// -10^9 <= x <= +10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3835
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <cstdio>
//#include <cstdlib>
//#include <cstring>
//#include <algorithm>
//#include <climits>
//
//using namespace std;
//
//const int MAXN = 500001;
//const int MAXM = MAXN * 50;
//
//int cnt = 0;
//int head[MAXN];
//int key[MAXM];
//int ls[MAXM];
//int rs[MAXM];
//int siz[MAXM];
//double priority[MAXM];
//
//int copy(int i) {
//    ++cnt;
//    key[cnt] = key[i];
//    ls[cnt] = ls[i];
//    rs[cnt] = rs[i];
//    siz[cnt] = siz[i];
//    priority[cnt] = priority[i];
//    return cnt;
//}
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
//}
//
//void split(int l, int r, int i, int num) {
//    if (i == 0) {
//        rs[l] = ls[r] = 0;
//    } else {
//        i = copy(i);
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
//        l = copy(l);
//        rs[l] = merge(rs[l], r);
//        up(l);
//        return l;
//    } else {
//        r = copy(r);
//        ls[r] = merge(l, ls[r]);
//        up(r);
//        return r;
//    }
//}
//
//void add(int v, int i, int num) {
//    split(0, 0, i, num);
//    int l = rs[0];
//    int r = ls[0];
//    ls[0] = rs[0] = 0;
//    ++cnt;
//    key[cnt] = num;
//    siz[cnt] = 1;
//    priority[cnt] = (double)rand() / RAND_MAX;
//    head[v] = merge(merge(l, cnt), r);
//}
//
//void remove(int v, int i, int num) {
//    split(0, 0, i, num);
//    int lm = rs[0];
//    int r = ls[0];
//    split(0, 0, lm, num - 1);
//    int l = rs[0];
//    int m = ls[0];
//    ls[0] = rs[0] = 0;
//    head[v] = merge(merge(l, merge(ls[m], rs[m])), r);
//}
//
//int small(int i, int num) {
//    if (i == 0) {
//        return 0;
//    }
//    if (key[i] >= num) {
//        return small(ls[i], num);
//    } else {
//        return siz[ls[i]] + 1 + small(rs[i], num);
//    }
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
//int pre(int i, int num) {
//    if (i == 0) {
//        return INT_MIN + 1;
//    }
//    if (key[i] >= num) {
//        return pre(ls[i], num);
//    } else {
//        return max(key[i], pre(rs[i], num));
//    }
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
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    srand(time(0));
//    int n;
//    cin >> n;
//    for (int i = 1; i <= n; i++) {
//        int version, op, x;
//        cin >> version >> op >> x;
//        if (op == 1) {
//            add(i, head[version], x);
//        } else if (op == 2) {
//            remove(i, head[version], x);
//        } else {
//            head[i] = head[version];
//            if (op == 3) {
//                cout << small(head[i], x) + 1 << "\n";
//            } else if (op == 4) {
//                cout << index(head[i], x) << "\n";
//            } else if (op == 5) {
//                cout << pre(head[i], x) << "\n";
//            } else {
//                cout << post(head[i], x) << "\n";
//            }
//        }
//    }
//    return 0;
//}

// ------------------------------------------------------------
// 上面这段就是原文件内容，下面按同一逻辑写成课程用的 struct 形式。
// ------------------------------------------------------------
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>

using namespace std;

// 保留原 Java 类名
//
// 数组上限沿用原版；对拍时可用 CLASS152_MAXN / CLASS152_MAXM 在 include 之前
// 覆盖，避免四个可持久化版本的大静态数组超过 PE 的 2GB 静态段重定位上限。
#ifndef CLASS152_MAXN
#define CLASS152_MAXN 500001
#endif
#ifndef CLASS152_MAXM
#define CLASS152_MAXM (CLASS152_MAXN * 50)
#endif

struct Code05_PersistentFHQTreap2 {

	static const int MAXN = CLASS152_MAXN;

	static const int MAXM = CLASS152_MAXM;

	inline static int cnt = 0;

	inline static int head[MAXN];

	inline static int key[MAXM];

	inline static int left[MAXM];

	inline static int right[MAXM];

	inline static int size[MAXM];

	inline static double priority[MAXM];

	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			priority[i] = 0.0;
		}
		cnt = 0;
		head[0] = 0;
	}

	static int copy(int i) {
		key[++cnt] = key[i];
		left[cnt] = left[i];
		right[cnt] = right[i];
		size[cnt] = size[i];
		priority[cnt] = priority[i];
		return cnt;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void split(int l, int r, int i, int num) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			i = copy(i);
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
			l = copy(l);
			right[l] = merge(right[l], r);
			up(l);
			return l;
		} else {
			r = copy(r);
			left[r] = merge(l, left[r]);
			up(r);
			return r;
		}
	}

	static void add(int v, int i, int num) {
		split(0, 0, i, num);
		int l = right[0];
		int r = left[0];
		// 后续可能基于0版本，去生成新版本的树，所以一定要清空，保证0版本始终是空树
		left[0] = right[0] = 0;
		key[++cnt] = num;
		size[cnt] = 1;
		priority[cnt] = (double) rand() / RAND_MAX;
		head[v] = merge(merge(l, cnt), r);
	}

	static void remove(int v, int i, int num) {
		split(0, 0, i, num);
		int lm = right[0];
		int r = left[0];
		split(0, 0, lm, num - 1);
		int l = right[0];
		int m = left[0];
		// 后续可能基于0版本，去生成新版本的树，所以一定要清空，保证0版本始终是空树
		left[0] = right[0] = 0;
		head[v] = merge(merge(l, merge(left[m], right[m])), r);
	}

	static int small(int i, int num) {
		if (i == 0) {
			return 0;
		}
		if (key[i] >= num) {
			return small(left[i], num);
		} else {
			return size[left[i]] + 1 + small(right[i], num);
		}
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

	static int pre(int i, int num) {
		if (i == 0) {
			return INT_MIN + 1;
		}
		if (key[i] >= num) {
			return pre(left[i], num);
		} else {
			return max(key[i], pre(right[i], num));
		}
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

	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		srand((unsigned) time(nullptr));
		int n;
		cin >> n;
		for (int i = 1; i <= n; i++) {
			int version, op, x;
			cin >> version >> op >> x;
			if (op == 1) {
				add(i, head[version], x);
			} else if (op == 2) {
				remove(i, head[version], x);
			} else {
				head[i] = head[version];
				if (op == 3) {
					cout << small(head[i], x) + 1 << "\n";
				} else if (op == 4) {
					cout << index(head[i], x) << "\n";
				} else if (op == 5) {
					cout << pre(head[i], x) << "\n";
				} else {
					cout << post(head[i], x) << "\n";
				}
			}
		}
		cout.flush();
	}
};

#ifndef NO_MAIN
int main() {
	Code05_PersistentFHQTreap2::init();
	Code05_PersistentFHQTreap2::solve();
	return 0;
}
#endif