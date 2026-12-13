// ============================================================
// 第 153 集【扩展】有序表专题6-Splay树  ·  FollowUp1
// 题目：Splay 树实现普通有序表（洛谷 P6136，强制在线，java 版转写）
//   六种操作同 Code01_Splay1，但输入被异或加密：真实参数 x = 读入值 ^ lastAns
//   最后输出所有「查询类操作答案」的异或和
// 题目链接：https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class153/FollowUp1.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp1.cpp -o FollowUp1
// 说明    ：原注释说「这个文件课上没有讲，测试数据加强了，而且有强制在线的
//           要求」。C++ 里直接 cin 读入即可，不需要 StreamTokenizer。
// ============================================================
#include <iostream>
#include <algorithm>
#include <climits>

// Splay树实现普通有序表，不用词频压缩，数据加强的测试，java版
// 这个文件课上没有讲，测试数据加强了，而且有强制在线的要求
// 基本功能要求都是不变的，可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P6136
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct FollowUp1 {

	static const int MAXN = 2000001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int father[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	// 节点编号 -> 信息是 O(1) 随机访问，数组留全局，重跑前统一清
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

	// 注意：本方法名保持原样 rank；它和 std::rank 不同名空间，不冲突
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
		// 题目保证 |x| <= 10^7，num + 1 不会溢出 int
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
			// （修正原版 bug：删空时 head 为 0，原 Java 会写脏 father[0]；
			//   C++ 参考版已判空，这里同样判空）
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
	using T = FollowUp1;
	T::init();
	int n, m;
	std::cin >> n >> m;
	for (int i = 1, num; i <= n; i++) {
		std::cin >> num;
		T::add(num);
	}
	// 强制在线：真正参数 = 读入值 ^ 上一次查询答案
	int lastAns = 0;
	int ans = 0;
	for (int i = 1, op, x; i <= m; i++) {
		std::cin >> op >> x;
		x = x ^ lastAns;
		if (op == 1) {
			T::add(x);
		} else if (op == 2) {
			T::remove(x);
		} else if (op == 3) {
			lastAns = T::rank(x);
			ans ^= lastAns;
		} else if (op == 4) {
			lastAns = T::index(x);
			ans ^= lastAns;
		} else if (op == 5) {
			lastAns = T::pre(x);
			ans ^= lastAns;
		} else {
			lastAns = T::post(x);
			ans ^= lastAns;
		}
	}
	std::cout << ans << "\n";
	return 0;
}
#endif