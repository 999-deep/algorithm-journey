// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code02_TrickyOperation1
// 题目：棘手的操作（洛谷 P3273）
//   1~n 号节点各自有权值，支持 7 种操作：
//   U x y 合并两个集合；A1 x v 单点加；A2 x v 集合整体加；A3 v 全局加；
//   F1 x 查单点；F2 x 查集合最大值；F3 查全局最大值。
//   1 <= n、m <= 3 * 10^5，权值在 int 范围内。
// 题目链接：https://www.luogu.com.cn/problem/P3273
// 原文件  ：src/class155/Code02_TrickyOperation1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TrickyOperation1.cpp -o Code02
// 提交时把结构体名改成 Main
// 思路    ：大根左偏树 + 并查集（father 指向左偏树头）+ 每个集合一个 add 懒标记
//           + 全局 addAll；heads 有序表存"所有左偏树头节点的当前值"，
//           F3 直接取最大值。合并时把小的集合整体 down 到大的集合的标记上。
// ============================================================
#include <iostream>
#include <string>
#include <set>

using namespace std;

// 棘手的操作，java版
// 编号1~n个节点，每个节点独立且有自己的权值，实现如下7种操作，操作一共调用m次
// U x y  : x所在的集合和y所在的集合合并
// A1 x v : x节点的权值增加v
// A2 x v : x所在的集合所有节点的权值增加v
// A3 v   : 所有节点的权值增加v
// F1 x   : 打印x节点的权值
// F2 x   : 打印x所在的集合中，权值最大的节点的权值
// F3     : 打印所有节点中，权值最大的节点的权值
// 1 <= n、m <= 3 * 10^5，权值不会超过int类型的范围
// 测试链接 : https://www.luogu.com.cn/problem/P3273
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

struct Code02_TrickyOperation1 {

	static const int MAXN = 300001;

	static inline int n = 0, m = 0;

	// 左偏树需要
	static inline int num[MAXN];

	static inline int up[MAXN];

	static inline int left[MAXN];

	static inline int right[MAXN];

	static inline int dist[MAXN];

	// 并查集的路径信息
	static inline int father[MAXN];

	// 集合的大小信息
	static inline int size[MAXN];

	// 集合内所有数字应该加多少值
	static inline int add[MAXN];

	// 所有集合头节点的值，进入这个有序表，头节点有序表
	// 原 java 用 TreeMap<Integer,Integer> 记重数，这里用 multiset，重复值天然共存
	static inline multiset<int> heads;

	// 所有数字应该加多少
	static inline int addAll = 0;

	// 准备好一个栈，用迭代方式实现先序遍历，不用递归方式
	// 原字段名 stack 与 std::stack 同名，这里改名 sta（逻辑不变）
	static inline int sta[MAXN];

	// 编号为h的节点不再是左偏树的头，在头节点有序表里删掉一份h节点的值
	static void minusHead(int h) {
		if (h != 0) {
			int hnum = num[h] + add[h];
			multiset<int>::iterator it = heads.find(hnum);
			if (it != heads.end()) {
				heads.erase(it);
			}
		}
	}

	// 编号为h的节点当前是左偏树的头，在头节点有序表里增加一份h节点的值
	static void addHead(int h) {
		if (h != 0) {
			int hnum = num[h] + add[h];
			heads.insert(hnum);
		}
	}

	static void prepare() {
		dist[0] = -1;
		heads.clear();
		for (int i = 1; i <= n; i++) {
			up[i] = left[i] = right[i] = dist[i] = 0;
			father[i] = i;
			size[i] = 1;
			add[i] = 0;
			addHead(i);
		}
		addAll = 0;
	}

	// 初始化入口：先把 num[1..n] 填好再调它（prepare 里 addHead 要用 num）
	static void init() {
		prepare();
	}

	// 返回i节点所在左偏树的树头
	static int find(int i) {
		father[i] = father[i] == i ? i : find(father[i]);
		return father[i];
	}

	// 合并两棵左偏树
	static int merge(int i, int j) {
		if (i == 0 || j == 0) {
			return i + j;
		}
		int tmp;
		if (num[i] < num[j]) {
			tmp = i;
			i = j;
			j = tmp;
		}
		right[i] = merge(right[i], j);
		up[right[i]] = i;
		if (dist[left[i]] < dist[right[i]]) {
			tmp = left[i];
			left[i] = right[i];
			right[i] = tmp;
		}
		dist[i] = dist[right[i]] + 1;
		father[left[i]] = father[right[i]] = i;
		return i;
	}

	// 节点i是所在左偏树的任意节点，删除节点i，返回整棵树的头节点编号
	static int remove(int i) {
		int h = find(i);
		father[left[i]] = left[i];
		father[right[i]] = right[i];
		int s = merge(left[i], right[i]);
		int f = up[i];
		father[i] = s;
		up[s] = f;
		if (h != i) {
			father[s] = h;
			if (left[f] == i) {
				left[f] = s;
			} else {
				right[f] = s;
			}
			for (int d = dist[s], tmp; dist[f] > d + 1; f = up[f], d++) {
				dist[f] = d + 1;
				if (dist[left[f]] < dist[right[f]]) {
					tmp = left[f];
					left[f] = right[f];
					right[f] = tmp;
				}
			}
		}
		up[i] = left[i] = right[i] = dist[i] = 0;
		return father[s];
	}

	// 以i为头的左偏树，遭遇了更大的左偏树
	// i的标签信息取消，以i为头的整棵树所有节点的值增加v
	// 不用递归实现先序遍历，容易爆栈，所以用迭代实现先序遍历
	static void down(int i, int v) {
		if (i != 0) {
			add[i] = 0;
			int size = 0;
			sta[++size] = i;
			while (size > 0) {
				i = sta[size--];
				num[i] += v;
				if (right[i] != 0) {
					sta[++size] = right[i];
				}
				if (left[i] != 0) {
					sta[++size] = left[i];
				}
			}
		}
	}

	static void u(int i, int j) {
		int l = find(i);
		int r = find(j);
		if (l == r) {
			return;
		}
		int lsize = size[l];
		minusHead(l);
		int rsize = size[r];
		minusHead(r);
		int addTag;
		if (lsize <= rsize) {
			down(l, add[l] - add[r]);
			addTag = add[r];
		} else {
			down(r, add[r] - add[l]);
			addTag = add[l];
		}
		int h = merge(l, r);
		size[h] = lsize + rsize;
		add[h] = addTag;
		addHead(h);
	}

	static void a1(int i, int v) {
		int h = find(i);
		minusHead(h);
		int l = remove(i);
		if (l != 0) {
			size[l] = size[h] - 1;
			add[l] = add[h];
			addHead(l);
		}
		num[i] = num[i] + add[h] + v;
		father[i] = i;
		size[i] = 1;
		add[i] = 0;
		addHead(i);
		u(l, i);
	}

	static void a2(int i, int v) {
		int h = find(i);
		minusHead(h);
		add[h] += v;
		addHead(h);
	}

	static void a3(int v) {
		addAll += v;
	}

	static int f1(int i) {
		return num[i] + add[find(i)] + addAll;
	}

	static int f2(int i) {
		int h = find(i);
		return num[h] + add[h] + addAll;
	}

	static int f3() {
		return *heads.rbegin() + addAll;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code02_TrickyOperation1;
	cin >> T::n;
	for (int i = 1; i <= T::n; i++) {
		cin >> T::num[i];
	}
	T::init();
	cin >> T::m;
	string op;
	for (int i = 1, x, y; i <= T::m; i++) {
		cin >> op;
		if (op == "F3") {
			cout << T::f3() << "\n";
		} else {
			cin >> x;
			if (op == "U") {
				cin >> y;
				T::u(x, y);
			} else if (op == "A1") {
				cin >> y;
				T::a1(x, y);
			} else if (op == "A2") {
				cin >> y;
				T::a2(x, y);
			} else if (op == "A3") {
				T::a3(x);
			} else if (op == "F1") {
				cout << T::f1(x) << "\n";
			} else {
				cout << T::f2(x) << "\n";
			}
		}
	}
	return 0;
}
#endif