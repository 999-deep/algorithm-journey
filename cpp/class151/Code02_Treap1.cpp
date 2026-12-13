// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code02_Treap1
// 题目：Treap 树实现普通有序表（洛谷 P3369 普通平衡树）
//   支持：1 增加 x（重复算词频）；2 删除一个 x；3 查询 x 的排名；
//         4 查询排名为 x 的数；5 查询 x 的前驱；6 查询 x 的后继。
//   单次调用 O(log n)，操作次数 <= 10^5，-10^7 <= x <= +10^7
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class151/Code02_Treap1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Treap1.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// 说明    ：原 java 用 Math.random() 当优先级，C++ 用 rand()/RAND_MAX，
//           分布一样；两版逻辑完全一致（C++ 版见 Code02_Treap2）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Treap树的实现(java版)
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

// 保留原 Java 类名
struct Code02_Treap1 {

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

	// 节点优先级
	inline static double priority[MAXN];

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + count[i];
	}

	static int leftRotate(int i) {
		int r = right[i];
		right[i] = left[r];
		left[r] = i;
		up(i);
		up(r);
		return r;
	}

	static int rightRotate(int i) {
		int l = left[i];
		left[i] = right[l];
		right[l] = i;
		up(i);
		up(l);
		return l;
	}

	// 插入 + 沿路旋转维护堆序（优先级大的在上）
	static int add(int i, int num) {
		if (i == 0) {
			key[++cnt] = num;
			count[cnt] = size[cnt] = 1;
			priority[cnt] = (double) rand() / RAND_MAX;
			return cnt;
		}
		if (key[i] == num) {
			count[i]++;
		} else if (key[i] > num) {
			left[i] = add(left[i], num);
		} else {
			right[i] = add(right[i], num);
		}
		up(i);
		if (left[i] != 0 && priority[left[i]] > priority[i]) {
			return rightRotate(i);
		}
		if (right[i] != 0 && priority[right[i]] > priority[i]) {
			return leftRotate(i);
		}
		return i;
	}

	static void add(int num) {
		head = add(head, num);
	}

	// 比 num 严格小的数字个数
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

	static int remove(int i, int num) {
		if (key[i] < num) {
			right[i] = remove(right[i], num);
		} else if (key[i] > num) {
			left[i] = remove(left[i], num);
		} else {
			if (count[i] > 1) {
				count[i]--;
			} else {
				if (left[i] == 0 && right[i] == 0) {
					return 0;
				} else if (left[i] != 0 && right[i] == 0) {
					i = left[i];
				} else if (left[i] == 0 && right[i] != 0) {
					i = right[i];
				} else {
					// 两个孩子在：把优先级大的孩子转上来，再去对应子树里删
					if (priority[left[i]] >= priority[right[i]]) {
						i = rightRotate(i);
						right[i] = remove(right[i], num);
					} else {
						i = leftRotate(i);
						left[i] = remove(left[i], num);
					}
				}
			}
		}
		up(i);
		return i;
	}

	// 用排名的变化判断 num 是否存在，不存在就别往下删（否则会踩到空节点）
	static void remove(int num) {
		if (rank(num) != rank(num + 1)) {
			head = remove(head, num);
		}
	}

	static void clear() {
		fill(key + 1, key + cnt + 1, 0);
		fill(count + 1, count + cnt + 1, 0);
		fill(left + 1, left + cnt + 1, 0);
		fill(right + 1, right + cnt + 1, 0);
		fill(size + 1, size + cnt + 1, 0);
		fill(priority + 1, priority + cnt + 1, 0.0);
		cnt = 0;
		head = 0;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	srand((unsigned) time(0));
	using T = Code02_Treap1;
	int n;
	cin >> n;
	for (int i = 1, op, x; i <= n; i++) {
		cin >> op >> x;
		if (op == 1) {
			T::add(x);
		} else if (op == 2) {
			T::remove(x);
		} else if (op == 3) {
			cout << T::rank(x) << "\n";
		} else if (op == 4) {
			cout << T::index(x) << "\n";
		} else if (op == 5) {
			cout << T::pre(x) << "\n";
		} else {
			cout << T::post(x) << "\n";
		}
	}
	T::clear();
	return 0;
}
#endif