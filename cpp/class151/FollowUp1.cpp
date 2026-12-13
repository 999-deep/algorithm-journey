// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  FollowUp1
// 题目：Treap 树实现普通有序表（数据加强版，强制在线）  洛谷 P6136
//   课上没讲，数据加强且有强制在线：每次操作的 x 要异或上一次询问的答案。
//   六种操作与 Code02 相同；查询类操作把答案异或累计，最后输出那个异或和。
//   1 <= n, m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class151/FollowUp1.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp1.cpp -o FollowUp1
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Treap树实现普通有序表，数据加强的测试，java版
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

	inline static int count[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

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
	using T = FollowUp1;
	int n, m;
	cin >> n >> m;
	for (int i = 1, num; i <= n; i++) {
		cin >> num;
		T::add(num);
	}
	int lastAns = 0;
	int ans = 0;
	for (int i = 1, op, x; i <= m; i++) {
		cin >> op >> x;
		x ^= lastAns;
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
	cout << ans << "\n";
	T::clear();
	return 0;
}
#endif