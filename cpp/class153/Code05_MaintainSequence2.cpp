// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code05_MaintainSequence2
// 题目：维护数列（洛谷 P2042，C++ 提出版）
//   INSERT / DELETE / MAKE-SAME / REVERSE / GET-SUM / MAX-SUM 六种操作
//   同 Code05_MaintainSequence1；任何时刻数列中最多 5 * 10^5 个数
// 题目链接：https://www.luogu.com.cn/problem/P2042
// 原文件  ：src/class153/Code05_MaintainSequence2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaintainSequence2.cpp -o Code05b
// 说明    ：原 java 文件里是一段被整体注释掉的 C++ 参考实现。原文原样
//           保留在注释里（见下），再写成可编译的 struct 版本；变量名沿用
//           参考版 fa / ls / rs / siz / rev / space / si。
//           可编译版比注释里的原文多两件事（都与算法无关）：
//           1) 增加 initAll() 把 space / all[0] / head 复位，便于 tests 反复跑；
//           2) recycle 由递归改成显式栈迭代，防止删除长链时爆栈。
// ============================================================
#include <iostream>
#include <string>
#include <algorithm>

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 维护数列(C++版)
// 初始时给定一个数列，实现如下六种操作
// INSERT posi tot ...  : 在第posi个数字之后，插入长度为tot的数组，由...代表
// DELETE posi tot      : 从第posi个数字开始，删除长度为tot的部分
// MAKE-SAME posi tot c : 从第posi个数字开始，长度为tot的部分，值都设置成c
// REVERSE posi tot     : 从第posi个数字开始，翻转长度为tot的部分
// GET-SUM posi tot     : 从第posi个数字开始，查询长度为tot的部分的累加和
// MAX-SUM              : 查询整个数列中，非空子数组的最大累加和
// 任何时刻输入保证至少有一个数字在数列中，并且所有操作都合法
// 插入数字总数很多，但是任何时刻数列中最多有5 * 10^5个数，使用总空间要和该数量有关
// 测试链接 : https://www.luogu.com.cn/problem/P2042
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAXN = 500005;
//const int INF = 1000000001;
//
//int head = 0;
//int arr[MAXN];
//int num[MAXN];
//int fa[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//int space[MAXN], si;
//int sum[MAXN];
//int all[MAXN];
//int pre[MAXN];
//int suf[MAXN];
//bool update[MAXN];
//int change[MAXN];
//bool rev[MAXN];
//
//void up(int i) {
//    int l = ls[i], r = rs[i];
//    siz[i] = siz[l] + siz[r] + 1;
//    sum[i] = sum[l] + sum[r] + num[i];
//    all[i] = max(max(all[l], all[r]), suf[l] + num[i] + pre[r]);
//    pre[i] = max(pre[l], sum[l] + num[i] + pre[r]);
//    suf[i] = max(suf[r], suf[l] + num[i] + sum[r]);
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
//    while (fa[i] != goal) {
//        int f = fa[i], g = fa[f];
//        if (g != goal) {
//            if (lr(i) == lr(f)) {
//                rotate(f);
//            } else {
//                rotate(i);
//            }
//        }
//        rotate(i);
//    }
//    if (goal == 0) {
//        head = i;
//    }
//}
//
//void setValue(int i, int val) {
//    if (i != 0) {
//        update[i] = true;
//        change[i] = val;
//        num[i] = val;
//        sum[i] = siz[i] * val;
//        all[i] = max(sum[i], val);
//        pre[i] = max(sum[i], 0);
//        suf[i] = max(sum[i], 0);
//    }
//}
//
//void setReverse(int i) {
//    if (i != 0) {
//        swap(pre[i], suf[i]);
//        rev[i] ^= 1;
//    }
//}
//
//void down(int i) {
//    if (update[i]) {
//        setValue(ls[i], change[i]);
//        setValue(rs[i], change[i]);
//        update[i] = false;
//    }
//    if (rev[i]) {
//        swap(ls[i], rs[i]);
//        setReverse(ls[i]);
//        setReverse(rs[i]);
//        rev[i] = false;
//    }
//}
//
//int init(int val) {
//    int i = space[si--];
//    siz[i] = 1;
//    num[i] = sum[i] = all[i] = val;
//    pre[i] = suf[i] = max(val, 0);
//    fa[i] = ls[i] = rs[i] = 0;
//    update[i] = rev[i] = false;
//    return i;
//}
//
//int build(int l, int r) {
//    int mid = (l + r) / 2;
//    int root = init(arr[mid]);
//    if (l < mid) {
//        ls[root] = build(l, mid - 1);
//        fa[ls[root]] = root;
//    }
//    if (mid < r) {
//        rs[root] = build(mid + 1, r);
//        fa[rs[root]] = root;
//    }
//    up(root);
//    return root;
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
//void insert(int rank, int n) {
//    if (rank == 0) {
//        head = build(1, n);
//    } else {
//        int l = find(rank);
//        int r = find(rank + 1);
//        splay(l, 0);
//        splay(r, l);
//        ls[r] = build(1, n);
//        fa[ls[r]] = r;
//        up(r);
//        up(l);
//    }
//}
//
//void recycle(int i) {
//    if (i != 0) {
//        space[++si] = i;
//        recycle(ls[i]);
//        recycle(rs[i]);
//    }
//}
//
//void remove(int rank, int n) {
//    int l = find(rank - 1);
//    int r = find(rank + n);
//    splay(l, 0);
//    splay(r, l);
//    recycle(ls[r]);
//    ls[r] = 0;
//    up(r);
//    up(l);
//}
//
//void reset(int rank, int n, int val) {
//    int l = find(rank - 1);
//    int r = find(rank + n);
//    splay(l, 0);
//    splay(r, l);
//    setValue(ls[r], val);
//    up(r);
//    up(l);
//}
//
//void reverse(int rank, int n) {
//    int l = find(rank - 1);
//    int r = find(rank + n);
//    splay(l, 0);
//    splay(r, l);
//    setReverse(ls[r]);
//    up(r);
//    up(l);
//}
//
//int querySum(int rank, int n) {
//    int l = find(rank - 1);
//    int r = find(rank + n);
//    splay(l, 0);
//    splay(r, l);
//    return sum[ls[r]];
//}
//
//int queryMax() {
//    return all[head];
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    int n, m;
//    cin >> n >> m;
//    si = MAXN - 1;
//    for (int i = 1; i <= si; i++) {
//        space[i] = i;
//    }
//    arr[1] = arr[n + 2] = all[0] = -INF;
//    for (int i = 1, j = 2; i <= n; i++, j++) {
//        cin >> arr[j];
//    }
//    insert(0, n + 2);
//    string op;
//    for (int i = 0; i < m; i++) {
//        cin >> op;
//        if (op == "MAX-SUM") {
//            cout << queryMax() << endl;
//        } else {
//            int pos, len, c;
//            cin >> pos >> len;
//            pos++;
//            if (op == "INSERT") {
//                for (int j = 1; j <= len; j++) {
//                    cin >> arr[j];
//                }
//                insert(pos, len);
//            } else if (op == "DELETE") {
//                remove(pos, len);
//            } else if (op == "MAKE-SAME") {
//                cin >> c;
//                reset(pos, len, c);
//            } else if (op == "REVERSE") {
//                reverse(pos, len);
//            } else if (op == "GET-SUM") {
//                cout << querySum(pos, len) << endl;
//            }
//        }
//    }
//    return 0;
//}

// ------------------------------------------------------------
// 可编译版本：把上面的参考实现套进 struct（逻辑逐行一致）
// ------------------------------------------------------------
struct Code05_MaintainSequence2 {

	static const int MAXN = 500005;

	static const int INF = 1000000001;

	inline static int head = 0;

	inline static int arr[MAXN];

	inline static int num[MAXN];

	inline static int fa[MAXN];

	inline static int ls[MAXN];

	inline static int rs[MAXN];

	inline static int siz[MAXN];

	inline static int space[MAXN];

	inline static int si;

	inline static int sum[MAXN];

	inline static int all[MAXN];

	inline static int pre[MAXN];

	inline static int suf[MAXN];

	inline static bool update[MAXN];

	inline static int change[MAXN];

	inline static bool rev[MAXN];

	// recycle 的显式栈（代替原参考版的递归写法）
	inline static int stk[MAXN];

	// 整套结构的初始化；不叫 init 是因为节点分配方法已经叫 init(int val)
	static void initAll() {
		head = 0;
		si = MAXN - 1;
		for (int i = 1; i <= si; i++) {
			space[i] = i;
		}
		std::fill(arr, arr + MAXN, 0);
		std::fill(num, num + MAXN, 0);
		std::fill(fa, fa + MAXN, 0);
		std::fill(ls, ls + MAXN, 0);
		std::fill(rs, rs + MAXN, 0);
		std::fill(siz, siz + MAXN, 0);
		std::fill(sum, sum + MAXN, 0);
		std::fill(all, all + MAXN, 0);
		std::fill(pre, pre + MAXN, 0);
		std::fill(suf, suf + MAXN, 0);
		std::fill(update, update + MAXN, false);
		std::fill(change, change + MAXN, 0);
		std::fill(rev, rev + MAXN, false);
		all[0] = -INF;
	}

	static void up(int i) {
		int l = ls[i], r = rs[i];
		siz[i] = siz[l] + siz[r] + 1;
		sum[i] = sum[l] + sum[r] + num[i];
		all[i] = std::max(std::max(all[l], all[r]), suf[l] + num[i] + pre[r]);
		pre[i] = std::max(pre[l], sum[l] + num[i] + pre[r]);
		suf[i] = std::max(suf[r], suf[l] + num[i] + sum[r]);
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
		while (fa[i] != goal) {
			int f = fa[i], g = fa[f];
			if (g != goal) {
				if (lr(i) == lr(f)) {
					rotate(f);
				} else {
					rotate(i);
				}
			}
			rotate(i);
		}
		if (goal == 0) {
			head = i;
		}
	}

	static void setValue(int i, int val) {
		if (i != 0) {
			update[i] = true;
			change[i] = val;
			num[i] = val;
			sum[i] = siz[i] * val;
			all[i] = std::max(sum[i], val);
			pre[i] = std::max(sum[i], 0);
			suf[i] = std::max(sum[i], 0);
		}
	}

	static void setReverse(int i) {
		if (i != 0) {
			std::swap(pre[i], suf[i]);
			rev[i] = !rev[i];
		}
	}

	static void down(int i) {
		if (update[i]) {
			setValue(ls[i], change[i]);
			setValue(rs[i], change[i]);
			update[i] = false;
		}
		if (rev[i]) {
			std::swap(ls[i], rs[i]);
			setReverse(ls[i]);
			setReverse(rs[i]);
			rev[i] = false;
		}
	}

	static int init(int val) {
		int i = space[si--];
		siz[i] = 1;
		num[i] = sum[i] = all[i] = val;
		pre[i] = suf[i] = std::max(val, 0);
		fa[i] = ls[i] = rs[i] = 0;
		update[i] = rev[i] = false;
		return i;
	}

	static int build(int l, int r) {
		int mid = (l + r) / 2;
		int root = init(arr[mid]);
		if (l < mid) {
			ls[root] = build(l, mid - 1);
			fa[ls[root]] = root;
		}
		if (mid < r) {
			rs[root] = build(mid + 1, r);
			fa[rs[root]] = root;
		}
		up(root);
		return root;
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

	static void insert(int rank, int n) {
		if (rank == 0) {
			head = build(1, n);
		} else {
			int l = find(rank);
			int r = find(rank + 1);
			splay(l, 0);
			splay(r, l);
			ls[r] = build(1, n);
			fa[ls[r]] = r;
			up(r);
			up(l);
		}
	}

	// 显式栈迭代回收，避免删除长链时递归爆栈
	static void recycle(int i) {
		if (i != 0) {
			int top = 0;
			stk[top++] = i;
			while (top != 0) {
				int x = stk[--top];
				space[++si] = x;
				if (ls[x] != 0) {
					stk[top++] = ls[x];
				}
				if (rs[x] != 0) {
					stk[top++] = rs[x];
				}
			}
		}
	}

	static void remove(int rank, int n) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		recycle(ls[r]);
		ls[r] = 0;
		up(r);
		up(l);
	}

	static void reset(int rank, int n, int val) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		setValue(ls[r], val);
		up(r);
		up(l);
	}

	static void reverse(int rank, int n) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		setReverse(ls[r]);
		up(r);
		up(l);
	}

	static int querySum(int rank, int n) {
		int l = find(rank - 1);
		int r = find(rank + n);
		splay(l, 0);
		splay(r, l);
		return sum[ls[r]];
	}

	static int queryMax() {
		return all[head];
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code05_MaintainSequence2;
	T::initAll();
	int n, m;
	std::cin >> n >> m;
	T::arr[1] = T::arr[n + 2] = -T::INF;
	for (int i = 1, j = 2; i <= n; i++, j++) {
		std::cin >> T::arr[j];
	}
	T::insert(0, n + 2);
	std::string op;
	for (int i = 0; i < m; i++) {
		std::cin >> op;
		if (op == "MAX-SUM") {
			std::cout << T::queryMax() << "\n";
		} else {
			int pos, len, c;
			std::cin >> pos >> len;
			pos++;
			if (op == "INSERT") {
				for (int j = 1; j <= len; j++) {
					std::cin >> T::arr[j];
				}
				T::insert(pos, len);
			} else if (op == "DELETE") {
				T::remove(pos, len);
			} else if (op == "MAKE-SAME") {
				std::cin >> c;
				T::reset(pos, len, c);
			} else if (op == "REVERSE") {
				T::reverse(pos, len);
			} else if (op == "GET-SUM") {
				std::cout << T::querySum(pos, len) << "\n";
			}
		}
	}
	return 0;
}
#endif