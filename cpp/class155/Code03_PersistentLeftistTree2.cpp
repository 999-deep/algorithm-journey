// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code03_PersistentLeftistTree2
// 内容：可持久化左偏树 + 对数器，与 Code03_PersistentLeftistTree1 同一算法的第二个版本
// 原文件：src/class155/Code03_PersistentLeftistTree2.java（该 java 文件里原本只是一段注释掉的 C++）
// 编译：g++ -std=c++17 -O2 -Wall Code03_PersistentLeftistTree2.cpp -o Code03
// 与版本1的差别只在写法：ls / rs / siz 沿用原稿命名，rand() 当随机源。
// ============================================================
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

// 可持久化左偏树的实现，利用对数器验证正确性，C++版

struct Code03_PersistentLeftistTree2 {

	static const int MAXN = 10000;
	static const int MAXV = 100000;
	static const int MAXT = 2000001;

	static inline int rt[MAXN];
	static inline int num[MAXT];
	static inline int ls[MAXT];
	static inline int rs[MAXT];
	static inline int dist[MAXT];
	static inline int siz[MAXT];
	static inline int cnt = 0;

	static int init(int v) {
		num[++cnt] = v;
		ls[cnt] = rs[cnt] = dist[cnt] = 0;
		// 原版依赖数组全新，这里显式清，重复跑不串
		siz[cnt] = 0;
		return cnt;
	}

	static int clone(int i) {
		num[++cnt] = num[i];
		ls[cnt] = ls[i];
		rs[cnt] = rs[i];
		dist[cnt] = dist[i];
		siz[cnt] = 0;
		return cnt;
	}

	static int merge(int i, int j) {
		if (i == 0 || j == 0) {
			return i + j;
		}
		if (num[i] > num[j]) {
			swap(i, j);
		}
		int h = clone(i);
		rs[h] = merge(rs[h], j);
		if (dist[ls[h]] < dist[rs[h]]) {
			swap(ls[h], rs[h]);
		}
		dist[h] = dist[rs[h]] + 1;
		return h;
	}

	static int pop(int i) {
		if (ls[i] == 0 && rs[i] == 0) {
			return 0;
		}
		if (ls[i] == 0 || rs[i] == 0) {
			return clone(ls[i] + rs[i]);
		}
		return merge(ls[i], rs[i]);
	}

	static void treeAdd(int x, int y, int i) {
		rt[i] = merge(rt[x], init(y));
		siz[rt[i]] = siz[rt[x]] + 1;
	}

	static void treeMerge(int x, int y, int i) {
		if (rt[x] == 0 && rt[y] == 0) {
			rt[i] = 0;
		} else if (rt[x] == 0 || rt[y] == 0) {
			rt[i] = clone(rt[x] + rt[y]);
		} else {
			rt[i] = merge(rt[x], rt[y]);
		}
		siz[rt[i]] = siz[rt[x]] + siz[rt[y]];
	}

	static void treePop(int x, int i) {
		if (siz[rt[x]] == 0) {
			rt[i] = 0;
		} else {
			rt[i] = pop(rt[x]);
			siz[rt[i]] = siz[rt[x]] - 1;
		}
	}

	static inline vector<priority_queue<int, vector<int>, greater<int>>> verify;

	static void verifyAdd(int x, int y) {
		priority_queue<int, vector<int>, greater<int>> pre = verify[x];
		vector<int> tmp;
		while (!pre.empty()) {
			tmp.push_back(pre.top());
			pre.pop();
		}
		priority_queue<int, vector<int>, greater<int>> cur;
		for (int number : tmp) {
			pre.push(number);
			cur.push(number);
		}
		cur.push(y);
		verify.push_back(cur);
	}

	static void verifyMerge(int x, int y) {
		priority_queue<int, vector<int>, greater<int>> h1 = verify[x];
		priority_queue<int, vector<int>, greater<int>> h2 = verify[y];
		vector<int> tmp;
		priority_queue<int, vector<int>, greater<int>> cur;
		while (!h1.empty()) {
			int number = h1.top();
			h1.pop();
			tmp.push_back(number);
			cur.push(number);
		}
		for (int number : tmp) {
			h1.push(number);
		}
		tmp.clear();
		while (!h2.empty()) {
			int number = h2.top();
			h2.pop();
			tmp.push_back(number);
			cur.push(number);
		}
		for (int number : tmp) {
			h2.push(number);
		}
		verify.push_back(cur);
	}

	static void verifyPop(int x) {
		priority_queue<int, vector<int>, greater<int>> pre = verify[x];
		priority_queue<int, vector<int>, greater<int>> cur;
		if (pre.empty()) {
			verify.push_back(cur);
		} else {
			int top = pre.top();
			pre.pop();
			vector<int> tmp;
			while (!pre.empty()) {
				tmp.push_back(pre.top());
				pre.pop();
			}
			for (int number : tmp) {
				pre.push(number);
				cur.push(number);
			}
			pre.push(top);
			verify.push_back(cur);
		}
	}

	static bool check(int i) {
		int h1 = rt[i];
		priority_queue<int, vector<int>, greater<int>> h2 = verify[i];
		if (siz[h1] != (int) h2.size()) {
			return false;
		}
		bool ans = true;
		vector<int> tmp;
		while (!h2.empty()) {
			int o1 = num[h1];
			h1 = pop(h1);
			int o2 = h2.top();
			h2.pop();
			tmp.push_back(o2);
			if (o1 != o2) {
				ans = false;
				break;
			}
		}
		for (int v : tmp) {
			h2.push(v);
		}
		return ans;
	}

	// 初始化入口：版本 0 是空堆，验证结构也建空堆
	static void reset() {
		cnt = 0;
		dist[0] = -1;
		rt[0] = siz[0] = 0;
		verify.clear();
		verify.emplace_back();
	}

	static bool run(unsigned seed) {
		srand(seed);
		reset();
		bool ok = true;
		for (int i = 1, op, x, y; i < MAXN; i++) {
			op = i == 1 ? 1 : (rand() % 3 + 1);
			x = rand() % i;
			if (op == 1) {
				y = rand() % MAXV;
				treeAdd(x, y, i);
				verifyAdd(x, y);
			} else if (op == 2) {
				do {
					y = rand() % i;
				} while (y == x);
				treeMerge(x, y, i);
				verifyMerge(x, y);
			} else {
				treePop(x, i);
				verifyPop(x);
			}
			if (!check(i)) {
				cout << "err! version " << i << "\n";
				ok = false;
			}
			if (cnt > MAXT - 100000) {
				cout << "node pool nearly full at step " << i << ", cnt = " << cnt << "\n";
				return false;
			}
		}
		for (int i = 1; i < MAXN; i++) {
			if (!check(i)) {
				cout << "err! version " << i << "\n";
				ok = false;
			}
		}
		return ok;
	}
};

#ifndef NO_MAIN
int main() {
	cout << "test begin\n";
	bool ok = Code03_PersistentLeftistTree2::run((unsigned) time(nullptr));
	cout << "test finish\n";
	return ok ? 0 : 1;
}
#endif