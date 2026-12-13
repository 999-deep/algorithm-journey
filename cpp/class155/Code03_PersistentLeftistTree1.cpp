// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code03_PersistentLeftistTree1
// 内容：可持久化左偏树，用对数器（优先队列暴力）验证正确性
//   版本 0 是空堆；三个操作：
//     treeAdd(x, y, i)   : x 版本加入数字 y，生成 i 版本
//     treeMerge(x, y, i) : x、y 两个版本合并，生成 i 版本
//     treePop(x, i)      : x 版本弹出堆顶，生成 i 版本
//   随机做 MAXN 个版本，每一步都和 vector<priority_queue> 暴力对拍。
// 原文件：src/class155/Code03_PersistentLeftistTree1.java
// 编译：g++ -std=c++17 -O2 -Wall Code03_PersistentLeftistTree1.cpp -o Code03
// 说明：可持久化 = 每次 merge / pop 都 clone 出新节点，旧版本的堆完全不动。
//       提交到题目时把结构体名改成 Main（本题是自测程序，一般不用改）。
// ============================================================
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

// 可持久化左偏树的实现，利用对数器验证正确性，java版

struct Code03_PersistentLeftistTree1 {

	static const int MAXN = 10000;
	static const int MAXV = 100000;
	static const int MAXT = 2000001;

	static inline int rt[MAXN];
	static inline int num[MAXT];
	static inline int left[MAXT];
	static inline int right[MAXT];
	static inline int dist[MAXT];
	static inline int size[MAXT];
	static inline int cnt = 0;

	static int init(int v) {
		num[++cnt] = v;
		left[cnt] = right[cnt] = dist[cnt] = 0;
		// 原版靠数组全新保证 size[cnt] == 0，这里显式置 0，同进程反复跑也不会串
		size[cnt] = 0;
		return cnt;
	}

	static int clone(int i) {
		num[++cnt] = num[i];
		left[cnt] = left[i];
		right[cnt] = right[i];
		dist[cnt] = dist[i];
		size[cnt] = 0;
		return cnt;
	}

	static int merge(int i, int j) {
		if (i == 0 || j == 0) {
			return i + j;
		}
		int tmp;
		if (num[i] > num[j]) {
			tmp = i;
			i = j;
			j = tmp;
		}
		int h = clone(i);
		right[h] = merge(right[h], j);
		if (dist[left[h]] < dist[right[h]]) {
			tmp = left[h];
			left[h] = right[h];
			right[h] = tmp;
		}
		dist[h] = dist[right[h]] + 1;
		return h;
	}

	static int pop(int i) {
		if (left[i] == 0 && right[i] == 0) {
			return 0;
		}
		if (left[i] == 0 || right[i] == 0) {
			return clone(left[i] + right[i]);
		}
		return merge(left[i], right[i]);
	}

	// 可持久化左偏树，x版本加入数字y，生成最新的i版本
	static void treeAdd(int x, int y, int i) {
		rt[i] = merge(rt[x], init(y));
		size[rt[i]] = size[rt[x]] + 1;
	}

	// 可持久化左偏树，x版本与y版本合并，生成最新的i版本
	static void treeMerge(int x, int y, int i) {
		if (rt[x] == 0 && rt[y] == 0) {
			rt[i] = 0;
		} else if (rt[x] == 0 || rt[y] == 0) {
			rt[i] = clone(rt[x] + rt[y]);
		} else {
			rt[i] = merge(rt[x], rt[y]);
		}
		size[rt[i]] = size[rt[x]] + size[rt[y]];
	}

	// 可持久化左偏树，x版本弹出顶部，生成最新的i版本
	static void treePop(int x, int i) {
		if (size[rt[x]] == 0) {
			rt[i] = 0;
		} else {
			rt[i] = pop(rt[x]);
			size[rt[i]] = size[rt[x]] - 1;
		}
	}

	// 验证结构
	static inline vector<priority_queue<int, vector<int>, greater<int>>> verify;

	// 验证结构，x版本加入数字y，生成最新版本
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

	// 验证结构，x版本与y版本合并，生成最新版本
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

	// 验证结构，x版本弹出顶部，生成最新版本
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

	// 可持久化左偏树i版本的堆
	// 是否等于
	// 验证结构i版本的堆
	static bool check(int i) {
		int h1 = rt[i];
		priority_queue<int, vector<int>, greater<int>> h2 = verify[i];
		if (size[h1] != (int) h2.size()) {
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
		rt[0] = size[0] = 0;
		verify.clear();
		verify.emplace_back();
	}

	// 对数器主流程：返回 true 表示全部通过
	static bool run(unsigned seed) {
		srand(seed);
		reset();
		bool ok = true;
		for (int i = 1, op, x, y; i < MAXN; i++) {
			// op == 1，x版本的堆里加入数字y，形成i号版本的堆
			// op == 2，x版本的堆和y版本的堆合并，形成i号版本的堆
			// op == 3，x版本的堆弹出堆顶，形成i号版本的堆
			op = i == 1 ? 1 : (rand() % 3 + 1);
			x = rand() % i;
			if (op == 1) {
				y = rand() % MAXV;
				treeAdd(x, y, i);
				verifyAdd(x, y);
			} else if (op == 2) {
				y = x;
				do {
					y = rand() % i;
				} while (y == x);
				// 保证x != y
				treeMerge(x, y, i);
				verifyMerge(x, y);
			} else {
				treePop(x, i);
				verifyPop(x);
			}
			// 检查最新版本的堆是否一样
			if (!check(i)) {
				cout << "出错了！版本号 " << i << "\n";
				ok = false;
			}
			if (cnt > MAXT - 100000) {
				cout << "节点池快用完了，第 " << i << " 步 cnt = " << cnt << "\n";
				return false;
			}
		}
		// 最后验证是否所有版本的堆都一样
		for (int i = 1; i < MAXN; i++) {
			if (!check(i)) {
				cout << "出错了！版本号 " << i << "\n";
				ok = false;
			}
		}
		return ok;
	}
};

#ifndef NO_MAIN
int main() {
	cout << "测试开始\n";
	bool ok = Code03_PersistentLeftistTree1::run((unsigned) time(nullptr));
	cout << "测试结束\n";
	return ok ? 0 : 1;
}
#endif