// ============================================================
// 第 150 集【扩展】有序表专题3-替罪羊树  ·  Code02_ScapeGoat2
// 题目：普通平衡树（洛谷 P3369）—— 同一份算法的 C++ 版写法
//   六个操作（插入 / 删除一个 / 排名 / 第 k 小 / 前驱 / 后继）单次 O(log n)，
//   操作次数 <= 10^5，-10^7 <= x <= +10^7。
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class150/Code02_ScapeGoat2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ScapeGoat2.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ------------------------------------------------------------
// 说明：原 java 文件里这份 C++ 代码是「整体被 // 注释掉」的状态（课上发的
// 就是一份注释稿）。这里把它还原成可编译的结构体成员：变量名 key_count /
// ls / rs / siz / diff、方法名 init / up / inorder / build / rebuild /
// balance / add / small / getRank / index / pre / post / remove / clear
// 一律照原样保留，注释也照原样保留。逻辑与 Code02_ScapeGoat1 完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 替罪羊树的实现(C++版)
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

// 保留原 Java 类名
struct Code02_ScapeGoat2 {

	static const int MAXN = 100001;

	inline static const double ALPHA = 0.7;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int key_count[MAXN];

	inline static int ls[MAXN];

	inline static int rs[MAXN];

	inline static int siz[MAXN];

	inline static int diff[MAXN];

	inline static int collect[MAXN];

	inline static int ci;

	inline static int top;

	inline static int father;

	inline static int side;

	static int init(int num) {
		key[++cnt] = num;
		ls[cnt] = rs[cnt] = 0;
		key_count[cnt] = siz[cnt] = diff[cnt] = 1;
		return cnt;
	}

	static void up(int i) {
		siz[i] = siz[ls[i]] + siz[rs[i]] + key_count[i];
		diff[i] = diff[ls[i]] + diff[rs[i]] + (key_count[i] > 0 ? 1 : 0);
	}

	static void inorder(int i) {
		if (i != 0) {
			inorder(ls[i]);
			if (key_count[i] > 0) {
				collect[++ci] = i;
			}
			inorder(rs[i]);
		}
	}

	static int build(int l, int r) {
		if (l > r) {
			return 0;
		}
		int m = (l + r) / 2;
		int h = collect[m];
		ls[h] = build(l, m - 1);
		rs[h] = build(m + 1, r);
		up(h);
		return h;
	}

	static void rebuild() {
		if (top != 0) {
			ci = 0;
			inorder(top);
			if (ci > 0) {
				if (father == 0) {
					head = build(1, ci);
				} else if (side == 1) {
					ls[father] = build(1, ci);
				} else {
					rs[father] = build(1, ci);
				}
			}
		}
	}

	static bool balance(int i) {
		return ALPHA * diff[i] >= max(diff[ls[i]], diff[rs[i]]);
	}

	static void add(int i, int f, int s, int num) {
		if (i == 0) {
			if (f == 0) {
				head = init(num);
			} else if (s == 1) {
				ls[f] = init(num);
			} else {
				rs[f] = init(num);
			}
		} else {
			if (key[i] == num) {
				key_count[i]++;
			} else if (key[i] > num) {
				add(ls[i], i, 1, num);
			} else {
				add(rs[i], i, 2, num);
			}
			up(i);
			if (!balance(i)) {
				top = i;
				father = f;
				side = s;
			}
		}
	}

	static void add(int num) {
		top = father = side = 0;
		add(head, 0, 0, num);
		rebuild();
	}

	static int small(int i, int num) {
		if (i == 0) {
			return 0;
		}
		if (key[i] >= num) {
			return small(ls[i], num);
		} else {
			return siz[ls[i]] + key_count[i] + small(rs[i], num);
		}
	}

	static int getRank(int num) {
		return small(head, num) + 1;
	}

	static int index(int i, int x) {
		if (siz[ls[i]] >= x) {
			return index(ls[i], x);
		} else if (siz[ls[i]] + key_count[i] < x) {
			return index(rs[i], x - siz[ls[i]] - key_count[i]);
		}
		return key[i];
	}

	static int index(int x) {
		return index(head, x);
	}

	static int pre(int num) {
		int kth = getRank(num);
		if (kth == 1) {
			return INT_MIN;
		} else {
			return index(kth - 1);
		}
	}

	static int post(int num) {
		int kth = getRank(num + 1);
		if (kth == siz[head] + 1) {
			return INT_MAX;
		} else {
			return index(kth);
		}
	}

	static void remove(int i, int f, int s, int num) {
		if (key[i] == num) {
			key_count[i]--;
		} else if (key[i] > num) {
			remove(ls[i], i, 1, num);
		} else {
			remove(rs[i], i, 2, num);
		}
		up(i);
		if (!balance(i)) {
			top = i;
			father = f;
			side = s;
		}
	}

	static void remove(int num) {
		if (getRank(num) != getRank(num + 1)) {
			top = father = side = 0;
			remove(head, 0, 0, num);
			rebuild();
		}
	}

	static void clear() {
		memset(key, 0, sizeof(key));
		memset(key_count, 0, sizeof(key_count));
		memset(ls, 0, sizeof(ls));
		memset(rs, 0, sizeof(rs));
		memset(siz, 0, sizeof(siz));
		memset(diff, 0, sizeof(diff));
		cnt = 0;
		head = 0;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int op, x;
		cin >> op >> x;
		if (op == 1) {
			Code02_ScapeGoat2::add(x);
		} else if (op == 2) {
			Code02_ScapeGoat2::remove(x);
		} else if (op == 3) {
			cout << Code02_ScapeGoat2::getRank(x) << "\n";
		} else if (op == 4) {
			cout << Code02_ScapeGoat2::index(x) << "\n";
		} else if (op == 5) {
			cout << Code02_ScapeGoat2::pre(x) << "\n";
		} else {
			cout << Code02_ScapeGoat2::post(x) << "\n";
		}
	}
	Code02_ScapeGoat2::clear();
	return 0;
}
#endif