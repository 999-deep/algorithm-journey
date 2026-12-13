// ============================================================
// 第 150 集【扩展】有序表专题3-替罪羊树  ·  Code01_ShowDetails
// 题目：平衡因子影响替罪羊树的实验（无输入，打印树高与重构节点数）
//   依次插入 1~10000，用 ALPHA=0.7 的替罪羊树统计树高、重构节点总数。
// 题目链接：无（课上实验代码，配合 150 集 PPT 讲平衡因子的作用）
// 原文件  ：src/class150/Code01_ShowDetails.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ShowDetails.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 平衡因子影响替罪羊树的实验
// 一旦，max(左树节点数，右树节点数) > 平衡因子 * 整树节点数，就会发生重构
// 平衡因子范围是(0.5, 1.0)，否则无意义
// 平衡因子等于0.5时，树高很小，查询效率高，但是重构发生很频繁
// 平衡因子等于1.0时，重构完全不发生，但是树高很大，查询效率低
// 保证查询效率、同时保证重构的节点总数不多，0.7为最常用的平衡因子
// 这保证了查询效率，因为树高几乎是O(log n)
// 同时重构触发的时机合适，单次调整的均摊代价为O(log n)

// 保留原 Java 类名
struct Code01_ShowDetails {

	inline static int max;

	inline static int cost;

	inline static double ALPHA = 0.7;

	static const int MAXN = 100001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int count[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static int diff[MAXN];

	inline static int collect[MAXN];

	inline static int ci;

	inline static int top;

	inline static int father;

	inline static int side;

	static int init(int num) {
		key[++cnt] = num;
		left[cnt] = right[cnt] = 0;
		count[cnt] = size[cnt] = diff[cnt] = 1;
		return cnt;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + count[i];
		diff[i] = diff[left[i]] + diff[right[i]] + (count[i] > 0 ? 1 : 0);
	}

	static void inorder(int i) {
		if (i != 0) {
			inorder(left[i]);
			if (count[i] > 0) {
				collect[++ci] = i;
			}
			inorder(right[i]);
		}
	}

	static int build(int l, int r) {
		if (l > r) {
			return 0;
		}
		int m = (l + r) / 2;
		int h = collect[m];
		left[h] = build(l, m - 1);
		right[h] = build(m + 1, r);
		up(h);
		return h;
	}

	static void rebuild() {
		if (top != 0) {
			ci = 0;
			inorder(top);
			if (ci > 0) {
				cost += ci; // 统计重构节点数
				if (father == 0) {
					head = build(1, ci);
				} else if (side == 1) {
					left[father] = build(1, ci);
				} else {
					right[father] = build(1, ci);
				}
			}
		}
	}

	static bool balance(int i) {
		return ALPHA * diff[i] >= max_(diff[left[i]], diff[right[i]]);
	}

	// 原 Java 直接调用 Math.max；C++ 里 max 也是本结构体的成员名，
	// 被成员遮蔽后会解析到 static 成员 max，所以这里单独包一层
	static int max_(int a, int b) {
		return a > b ? a : b;
	}

	static void add(int i, int f, int s, int num) {
		if (i == 0) {
			if (f == 0) {
				head = init(num);
			} else if (s == 1) {
				left[f] = init(num);
			} else {
				right[f] = init(num);
			}
		} else {
			if (key[i] == num) {
				count[i]++;
			} else if (key[i] > num) {
				add(left[i], i, 1, num);
			} else {
				add(right[i], i, 2, num);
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
			return small(left[i], num);
		} else {
			return size[left[i]] + count[i] + small(right[i], num);
		}
	}

	static int rank(int num) {
		return small(head, num) + 1;
	}

	static int index(int i, int x) {
		if (size[left[i]] >= x) {
			return index(left[i], x);
		} else if (size[left[i]] + count[i] < x) {
			return index(right[i], x - size[left[i]] - count[i]);
		}
		return key[i];
	}

	static int index(int x) {
		return index(head, x);
	}

	static int pre(int num) {
		int kth = rank(num);
		if (kth == 1) {
			return INT_MIN;
		} else {
			return index(kth - 1);
		}
	}

	static int post(int num) {
		int kth = rank(num + 1);
		if (kth == size[head] + 1) {
			return INT_MAX;
		} else {
			return index(kth);
		}
	}

	static void remove(int i, int f, int s, int num) {
		if (key[i] == num) {
			count[i]--;
		} else if (key[i] > num) {
			remove(left[i], i, 1, num);
		} else {
			remove(right[i], i, 2, num);
		}
		up(i);
		if (!balance(i)) {
			top = i;
			father = f;
			side = s;
		}
	}

	static void remove(int num) {
		if (rank(num) != rank(num + 1)) {
			top = father = side = 0;
			remove(head, 0, 0, num);
			rebuild();
		}
	}

	static void clear() {
		fill(key + 1, key + cnt + 1, 0);
		fill(count + 1, count + cnt + 1, 0);
		fill(left + 1, left + cnt + 1, 0);
		fill(right + 1, right + cnt + 1, 0);
		fill(size + 1, size + cnt + 1, 0);
		fill(diff + 1, diff + cnt + 1, 0);
		cnt = 0;
		head = 0;
	}

	// 统计树高
	static int deep(int i) {
		if (i == 0) {
			return 0;
		}
		return max_(deep(left[i]), deep(right[i])) + 1;
	}
};

#ifndef NO_MAIN
int main() {
	using T = Code01_ShowDetails;
	T::ALPHA = 0.7; // 设置平衡因子
	T::max = 10000; // 设置插入范围
	cout << "测试开始" << "\n";
	T::cost = 0; // 清空重构节点计数
	for (int num = 1; num <= T::max; num++) {
		T::add(num);
	}
	cout << "插入数字 : " << "1~" << T::max << "\n";
	cout << "平衡因子 : " << T::ALPHA << "\n";
	cout << "树的高度 : " << T::deep(T::head) << "\n";
	cout << "重构节点 : " << T::cost << "\n";
	cout << "测试结束" << "\n";
	T::clear();
	return 0;
}
#endif