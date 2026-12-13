// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  Code01_Splay1
// 题目：Splay 树的实现，不用词频压缩（洛谷 P3369 普通平衡树）
//   1，增加 x，重复加入算多个词频
//   2，删除 x，如果有多个，只删掉一个
//   3，查询 x 的排名，x 的排名为，比 x 小的数的个数 + 1
//   4，查询数据中排名为 x 的数
//   5，查询 x 的前驱，不存在返回整数最小值
//   6，查询 x 的后继，不存在返回整数最大值
//   所有操作的次数 <= 10^5，-10^7 <= x <= +10^7
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class153/Code01_Splay1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Splay1.cpp -o Code01
// 说明    ：C++ 直接提交，不需要像 Java 那样把类名改成 Main。
//           原 Java 的 left / right / size / key 与 std 里的名字撞车，
//           所以本文件不写 using namespace std;，一律显式 std::，
//           数组名与方法名保持原样。
// ============================================================
#include <iostream>
#include <algorithm>
#include <climits>

// Splay树的实现，不用词频压缩，java版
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
struct Code01_Splay1 {

	static const int MAXN = 100001;

	// 整棵树的头节点编号
	inline static int head = 0;

	// 分配了多少节点编号
	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int father[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	// 静态大数组按节点编号随机访问，必须 O(1)，所以留在全局；
	// 每次重跑（main 或 tests）前由 init() 统一清空，不在算法函数里 memset。
	static void init() {
		head = 0;
		cnt = 0;
		std::fill(key, key + MAXN, 0);
		std::fill(father, father + MAXN, 0);
		std::fill(left, left + MAXN, 0);
		std::fill(right, right + MAXN, 0);
		std::fill(size, size + MAXN, 0);
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static int lr(int i) {
		return right[father[i]] == i ? 1 : 0;
	}

	static void rotate(int i) {
		int f = father[i], g = father[f], soni = lr(i), sonf = lr(f);
		if (soni == 1) {
			right[f] = left[i];
			if (right[f] != 0) {
				father[right[f]] = f;
			}
			left[i] = f;
		} else {
			left[f] = right[i];
			if (left[f] != 0) {
				father[left[f]] = f;
			}
			right[i] = f;
		}
		if (g != 0) {
			if (sonf == 1) {
				right[g] = i;
			} else {
				left[g] = i;
			}
		}
		father[f] = i;
		father[i] = g;
		up(f);
		up(i);
	}

	static void splay(int i, int goal) {
		int f = father[i], g = father[f];
		while (f != goal) {
			if (g != goal) {
				if (lr(i) == lr(f)) {
					rotate(f);
				} else {
					rotate(i);
				}
			}
			rotate(i);
			f = father[i];
			g = father[f];
		}
		if (goal == 0) {
			head = i;
		}
	}

	// 整棵树上找到中序排名为rank的节点，返回节点编号
	// 这个方法不是题目要求的查询操作，作为内部方法使用
	// 为什么该方法不进行提根操作？
	// 因为remove方法使用该方法时，要求find不能提根！
	static int find(int rank) {
		int i = head;
		while (i != 0) {
			if (size[left[i]] + 1 == rank) {
				return i;
			} else if (size[left[i]] >= rank) {
				i = left[i];
			} else {
				rank -= size[left[i]] + 1;
				i = right[i];
			}
		}
		return 0;
	}

	static void add(int num) {
		key[++cnt] = num;
		size[cnt] = 1;
		if (head == 0) {
			head = cnt;
		} else {
			int f = 0, i = head, son = 0;
			while (i != 0) {
				f = i;
				if (key[i] <= num) {
					son = 1;
					i = right[i];
				} else {
					son = 0;
					i = left[i];
				}
			}
			if (son == 1) {
				right[f] = cnt;
			} else {
				left[f] = cnt;
			}
			father[cnt] = f;
			splay(cnt, 0);
		}
	}

	static int rank(int num) {
		int i = head, last = head;
		int ans = 0;
		while (i != 0) {
			last = i;
			if (key[i] >= num) {
				i = left[i];
			} else {
				ans += size[left[i]] + 1;
				i = right[i];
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
				i = left[i];
			} else {
				ans = std::max(ans, key[i]);
				i = right[i];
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
				i = right[i];
			} else {
				ans = std::min(ans, key[i]);
				i = left[i];
			}
		}
		splay(last, 0);
		return ans;
	}

	static void remove(int num) {
		// 题目保证 |x| <= 10^7，所以 num + 1 不会溢出 int
		int kth = rank(num);
		if (kth != rank(num + 1)) {
			int i = find(kth);
			splay(i, 0);
			if (left[i] == 0) {
				head = right[i];
			} else if (right[i] == 0) {
				head = left[i];
			} else {
				int j = find(kth + 1);
				splay(j, i);
				left[j] = left[i];
				father[left[j]] = j;
				up(j);
				head = j;
			}
			// （修正原版 bug：删除后树可能为空，head 变成 0，
			//   原 Java 无条件执行 father[head] = 0，等于写脏哨兵节点 0；
			//   C++ 参考版已加判空，这里同样判空）
			if (head != 0) {
				father[head] = 0;
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	using T = Code01_Splay1;
	T::init();
	int n;
	std::cin >> n;
	for (int i = 1, op, x; i <= n; i++) {
		std::cin >> op >> x;
		if (op == 1) {
			T::add(x);
		} else if (op == 2) {
			T::remove(x);
		} else if (op == 3) {
			std::cout << T::rank(x) << "\n";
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