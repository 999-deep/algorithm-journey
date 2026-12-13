// ============================================================
// 第 150 集【扩展】有序表专题3-替罪羊树  ·  Code02_ScapeGoat1
// 题目：普通平衡树（洛谷 P3369）
//   维护一个可重集，支持：插入 x、删除一个 x、查 x 的排名（小于 x 的个数 +1）、
//   查排名为 x 的数、查 x 的前驱（小于 x 的最大数，不存在返回 INT_MIN）、
//   查 x 的后继（大于 x 的最小数，不存在返回 INT_MAX）。单次 O(log n)。
//   操作次数 <= 10^5，-10^7 <= x <= +10^7。
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class150/Code02_ScapeGoat1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ScapeGoat1.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 替罪羊树的实现(java版)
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
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code02_ScapeGoat1 {

	// 平衡因子
	inline static double ALPHA = 0.7;

	// 空间的最大使用量
	static const int MAXN = 100001;

	// 整棵树的头节点编号
	inline static int head = 0;

	// 空间使用计数
	inline static int cnt = 0;

	// 节点的key值
	inline static int key[MAXN];

	// 节点key的计数
	inline static int count[MAXN];

	// 左孩子
	inline static int left[MAXN];

	// 右孩子
	inline static int right[MAXN];

	// 数字总数
	inline static int size[MAXN];

	// 节点总数
	inline static int diff[MAXN];

	// 中序收集节点的数组
	inline static int collect[MAXN];

	// 中序收集节点的计数
	inline static int ci;

	// 最上方的不平衡节点
	inline static int top;

	// top的父节点
	inline static int father;

	// top是父节点的什么孩子，1代表左孩子，2代表右孩子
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
		return ALPHA * diff[i] >= std::max(diff[left[i]], diff[right[i]]);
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
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin >> n;
	for (int i = 1, op, x; i <= n; i++) {
		cin >> op >> x;
		if (op == 1) {
			Code02_ScapeGoat1::add(x);
		} else if (op == 2) {
			Code02_ScapeGoat1::remove(x);
		} else if (op == 3) {
			cout << Code02_ScapeGoat1::rank(x) << "\n";
		} else if (op == 4) {
			cout << Code02_ScapeGoat1::index(x) << "\n";
		} else if (op == 5) {
			cout << Code02_ScapeGoat1::pre(x) << "\n";
		} else {
			cout << Code02_ScapeGoat1::post(x) << "\n";
		}
	}
	Code02_ScapeGoat1::clear();
	return 0;
}
#endif