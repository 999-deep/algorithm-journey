// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code06_PersistentLiteraryTree2
// 可持久化文艺平衡树，FHQ-Treap实现，C++版（洛谷 P5055）
// 一开始序列为空，实现如下操作，操作一共发生n次
// v 1 x y : 基于v版本的序列，在第x个数后插入y，生成新版本的序列
// v 2 x   : 基于v版本的序列，删除第x个数，生成新版本的序列
// v 3 x y : 基于v版本的序列，范围[x,y]所有数字翻转，生成新版本的序列
// v 4 x y : 基于v版本的序列，查询范围[x,y]所有数字的和，生成新版本的序列状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的序列，但v版本不会变化
// 每种操作给定的参数都是有效的，插入数字的范围[-10^6, +10^6]
// 1 <= n <= 2 * 10^5
// 本题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P5055
// 原文件  ：src/class152/Code06_PersistentLiteraryTree2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_PersistentLiteraryTree2.cpp -o c06b
// 说明    ：原 C++ 参考版用末尾的 `x ^= lastAns` 完成强制在线解码，
//           注意这样的 x 是 long long，递归切分时按 long long 参与比较；
//           struct 版保持同一写法。反向标记沿用原文命名 rev
//           （java 版里叫 reverse，与 std::reverse 重名，这里按 C++ 版命名）。
// ============================================================

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// 可持久化文艺平衡树，FHQ-Treap实现，C++版
// 一开始序列为空，实现如下操作，操作一共发生n次
// v 1 x y : 基于v版本的序列，在第x个数后插入y，生成新版本的序列
// v 2 x   : 基于v版本的序列，删除第x个数，生成新版本的序列
// v 3 x y : 基于v版本的序列，范围[x,y]所有数字翻转，生成新版本的序列
// v 4 x y : 基于v版本的序列，查询范围[x,y]所有数字的和，生成新版本的序列状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的序列，但v版本不会变化
// 每种操作给定的参数都是有效的，插入数字的范围[-10^6, +10^6]
// 1 <= n <= 2 * 10^5
// 本题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P5055
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <iostream>
//#include <vector>
//#include <cstdlib>
//#include <ctime>
//using namespace std;
//
//const int MAXN = 200001;
//const int MAXM = MAXN * 100;
//
//int cnt = 0;
//int head[MAXN];
//int key[MAXM];
//int ls[MAXM];
//int rs[MAXM];
//int siz[MAXM];
//bool rev[MAXM];
//long long sum[MAXM];
//double priority[MAXM];
//
//int copy(int i) {
//    key[++cnt] = key[i];
//    ls[cnt] = ls[i];
//    rs[cnt] = rs[i];
//    siz[cnt] = siz[i];
//    rev[cnt] = rev[i];
//    sum[cnt] = sum[i];
//    priority[cnt] = priority[i];
//    return cnt;
//}
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
//    sum[i] = sum[ls[i]] + sum[rs[i]] + key[i];
//}
//
//void down(int i) {
//    if (rev[i]) {
//        if (ls[i] != 0) {
//            ls[i] = copy(ls[i]);
//            rev[ls[i]] ^= 1;
//        }
//        if (rs[i] != 0) {
//            rs[i] = copy(rs[i]);
//            rev[rs[i]] ^= 1;
//        }
//        swap(ls[i], rs[i]);
//        rev[i] = false;
//    }
//}
//
//void split(int l, int r, int i, int rank) {
//    if (i == 0) {
//        rs[l] = ls[r] = 0;
//    } else {
//        i = copy(i);
//        down(i);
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
//        l = copy(l);
//        down(l);
//        rs[l] = merge(rs[l], r);
//        up(l);
//        return l;
//    } else {
//        r = copy(r);
//        down(r);
//        ls[r] = merge(l, ls[r]);
//        up(r);
//        return r;
//    }
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    srand(time(0));
//    int n;
//    cin >> n;
//    long long lastAns = 0;
//    for (int i = 1; i <= n; i++) {
//        int version, op;
//        long long x, y = 0;
//        cin >> version >> op >> x;
//        x ^= lastAns;
//        if (op != 2) {
//            cin >> y;
//            y ^= lastAns;
//        }
//        int l, m, lm, r;
//        if (op == 1) {
//            split(0, 0, head[version], x);
//            l = rs[0];
//            r = ls[0];
//            ls[0] = rs[0] = 0;
//            key[++cnt] = y;
//            siz[cnt] = 1;
//            sum[cnt] = y;
//            priority[cnt] = (double)rand() / RAND_MAX;
//            head[i] = merge(merge(l, cnt), r);
//        } else if (op == 2) {
//            split(0, 0, head[version], x);
//            lm = rs[0];
//            r = ls[0];
//            split(0, 0, lm, x - 1);
//            l = rs[0];
//            m = ls[0];
//            ls[0] = rs[0] = 0;
//            head[i] = merge(l, r);
//        } else if (op == 3) {
//            split(0, 0, head[version], y);
//            lm = rs[0];
//            r = ls[0];
//            split(0, 0, lm, x - 1);
//            l = rs[0];
//            m = ls[0];
//            ls[0] = rs[0] = 0;
//            rev[m] ^= 1;
//            head[i] = merge(merge(l, m), r);
//        } else {
//            split(0, 0, head[version], y);
//            lm = rs[0];
//            r = ls[0];
//            split(0, 0, lm, x - 1);
//            l = rs[0];
//            m = ls[0];
//            ls[0] = rs[0] = 0;
//            lastAns = sum[m];
//            cout << lastAns << endl;
//            head[i] = merge(merge(l, m), r);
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
#include <algorithm>

using namespace std;

// 保留原 Java 类名
//
// 数组上限沿用原版；对拍时可用 CLASS152_MAXN / CLASS152_MAXM 在 include 之前
// 覆盖，避免四个可持久化版本的大静态数组超过 PE 的 2GB 静态段重定位上限。
#ifndef CLASS152_MAXN
#define CLASS152_MAXN 200001
#endif
#ifndef CLASS152_MAXM
#define CLASS152_MAXM (CLASS152_MAXN * 100)
#endif

struct Code06_PersistentLiteraryTree2 {

	static const int MAXN = CLASS152_MAXN;

	static const int MAXM = CLASS152_MAXM;

	inline static int cnt = 0;

	inline static int head[MAXN];

	inline static int key[MAXM];

	inline static int left[MAXM];

	inline static int right[MAXM];

	inline static int size[MAXM];

	inline static bool rev[MAXM];

	inline static long long sum[MAXM];

	inline static double priority[MAXM];

	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			rev[i] = false;
			sum[i] = 0;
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
		rev[cnt] = rev[i];
		sum[cnt] = sum[i];
		priority[cnt] = priority[i];
		return cnt;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
		sum[i] = sum[left[i]] + sum[right[i]] + key[i];
	}

	static void down(int i) {
		if (rev[i]) {
			if (left[i] != 0) {
				left[i] = copy(left[i]);
				rev[left[i]] ^= 1;
			}
			if (right[i] != 0) {
				right[i] = copy(right[i]);
				rev[right[i]] ^= 1;
			}
			swap(left[i], right[i]);
			rev[i] = false;
		}
	}

	static void split(int l, int r, int i, int rank) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			i = copy(i);
			down(i);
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
			l = copy(l);
			down(l);
			right[l] = merge(right[l], r);
			up(l);
			return l;
		} else {
			r = copy(r);
			down(r);
			left[r] = merge(l, left[r]);
			up(r);
			return r;
		}
	}

	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		srand((unsigned) time(nullptr));
		int n;
		cin >> n;
		long long lastAns = 0;
		for (int i = 1; i <= n; i++) {
			int version, op;
			long long x, y = 0;
			cin >> version >> op >> x;
			x ^= lastAns;
			if (op != 2) {
				cin >> y;
				y ^= lastAns;
			}
			int l, m, lm, r;
			if (op == 1) {
				split(0, 0, head[version], (int) x);
				l = right[0];
				r = left[0];
				left[0] = right[0] = 0;
				key[++cnt] = (int) y;
				size[cnt] = 1;
				sum[cnt] = y;
				priority[cnt] = (double) rand() / RAND_MAX;
				head[i] = merge(merge(l, cnt), r);
			} else if (op == 2) {
				split(0, 0, head[version], (int) x);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, (int) (x - 1));
				l = right[0];
				m = left[0];
				left[0] = right[0] = 0;
				head[i] = merge(l, r);
			} else if (op == 3) {
				split(0, 0, head[version], (int) y);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, (int) (x - 1));
				l = right[0];
				m = left[0];
				left[0] = right[0] = 0;
				rev[m] ^= 1;
				head[i] = merge(merge(l, m), r);
			} else {
				split(0, 0, head[version], (int) y);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, (int) (x - 1));
				l = right[0];
				m = left[0];
				left[0] = right[0] = 0;
				lastAns = sum[m];
				cout << lastAns << endl;
				head[i] = merge(merge(l, m), r);
			}
		}
		cout.flush();
	}
};

#ifndef NO_MAIN
int main() {
	Code06_PersistentLiteraryTree2::init();
	Code06_PersistentLiteraryTree2::solve();
	return 0;
}
#endif