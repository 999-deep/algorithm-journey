// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code02_TrickyOperation2
// 题目：棘手的操作（洛谷 P3273）—— 与 Code02_TrickyOperation1 同一算法的第二个版本
// 原文件：src/class155/Code02_TrickyOperation2.java（该 java 文件里原本只是一段注释掉的 C++）
// 编译：g++ -std=c++17 -O2 -Wall Code02_TrickyOperation2.cpp -o Code02
// 提交时把结构体名改成 Main
// 与版本1的差别只在写法：fa / siz / sta / ls / rs 沿用原稿命名，heads 用 multiset。
// ============================================================
#include <iostream>
#include <string>
#include <set>

using namespace std;

// 棘手的操作，C++版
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
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

struct Code02_TrickyOperation2 {

	static const int MAXN = 300001;

	static inline int n = 0, m = 0;

	static inline int num[MAXN];

	static inline int up[MAXN];

	static inline int ls[MAXN];

	static inline int rs[MAXN];

	static inline int dist[MAXN];

	static inline int fa[MAXN];

	static inline int siz[MAXN];

	static inline int add[MAXN];

	// 原字段名 stack 与 std::stack 同名，改成 sta
	static inline int sta[MAXN];

	// 原 java 用 TreeMap<Integer,Integer> 记重数，这里用 multiset
	static inline multiset<int> heads;

	static inline int addAll = 0;

	static void minusHead(int h) {
		if (h != 0) {
			multiset<int>::iterator it = heads.find(num[h] + add[h]);
			if (it != heads.end()) {
				heads.erase(it);
			}
		}
	}

	static void addHead(int h) {
		if (h != 0) {
			heads.insert(num[h] + add[h]);
		}
	}

	static void prepare() {
		dist[0] = -1;
		heads.clear();
		for (int i = 1; i <= n; i++) {
			up[i] = ls[i] = rs[i] = dist[i] = 0;
			fa[i] = i;
			siz[i] = 1;
			add[i] = 0;
			addHead(i);
		}
		addAll = 0;
	}

	// 初始化入口：先把 num[1..n] 填好再调它
	static void init() {
		prepare();
	}

	static int find(int i) {
		fa[i] = fa[i] == i ? i : find(fa[i]);
		return fa[i];
	}

	static int merge(int i, int j) {
		if (i == 0 || j == 0) {
			return i + j;
		}
		if (num[i] < num[j]) {
			swap(i, j);
		}
		rs[i] = merge(rs[i], j);
		up[rs[i]] = i;
		if (dist[ls[i]] < dist[rs[i]]) {
			swap(ls[i], rs[i]);
		}
		dist[i] = dist[rs[i]] + 1;
		fa[ls[i]] = i;
		fa[rs[i]] = i;
		return i;
	}

	static int remove(int i) {
		int h = find(i);
		fa[ls[i]] = ls[i];
		fa[rs[i]] = rs[i];
		int s = merge(ls[i], rs[i]);
		int f = up[i];
		fa[i] = s;
		up[s] = f;
		if (h != i) {
			fa[s] = h;
			if (ls[f] == i) {
				ls[f] = s;
			} else {
				rs[f] = s;
			}
			for (int d = dist[s]; dist[f] > d + 1; f = up[f], d++) {
				dist[f] = d + 1;
				if (dist[ls[f]] < dist[rs[f]]) {
					swap(ls[f], rs[f]);
				}
			}
		}
		up[i] = ls[i] = rs[i] = dist[i] = 0;
		return fa[s];
	}

	static void down(int i, int v) {
		if (i != 0) {
			add[i] = 0;
			int size = 0;
			sta[++size] = i;
			while (size > 0) {
				i = sta[size--];
				num[i] += v;
				if (rs[i] != 0) {
					sta[++size] = rs[i];
				}
				if (ls[i] != 0) {
					sta[++size] = ls[i];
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
		int lsize = siz[l];
		minusHead(l);
		int rsize = siz[r];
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
		siz[h] = lsize + rsize;
		add[h] = addTag;
		addHead(h);
	}

	static void a1(int i, int v) {
		int h = find(i);
		minusHead(h);
		int l = remove(i);
		if (l != 0) {
			siz[l] = siz[h] - 1;
			add[l] = add[h];
			addHead(l);
		}
		num[i] = num[i] + add[h] + v;
		fa[i] = i;
		siz[i] = 1;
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
	using T = Code02_TrickyOperation2;
	cin >> T::n;
	for (int i = 1; i <= T::n; i++) {
		cin >> T::num[i];
	}
	T::init();
	cin >> T::m;
	for (int i = 1; i <= T::m; i++) {
		string op;
		cin >> op;
		if (op == "F3") {
			cout << T::f3() << "\n";
		} else {
			int x;
			cin >> x;
			if (op == "U") {
				int y;
				cin >> y;
				T::u(x, y);
			} else if (op == "A1") {
				int y;
				cin >> y;
				T::a1(x, y);
			} else if (op == "A2") {
				int y;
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