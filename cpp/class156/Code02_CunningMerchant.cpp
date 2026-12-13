// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code02_CunningMerchant
// 题目：狡猾的商人（洛谷 P2294，带权并查集模版题2）
//   有 n 个月的收入（下标 1~n）但不知道每个月是多少；操作 l r v 表示「第 l 到第 r 个月
//   总收入为 v」。给 m 个操作，判断数据自洽（true）还是矛盾（false）。
//   1 <= n <= 100，1 <= m <= 1000，总收入不超过 int。
// 题目链接：https://www.luogu.com.cn/problem/P2294
// 原文件  ：src/class156/Code02_CunningMerchant.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CunningMerchant.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>

// 狡猾的商人，带权并查集模版题2
// 有n个月的收入，下标1 ~ n，但是并不知道每个月收入是多少
// 操作 l r v，代表从第l个月到第r个月，总收入为v
// 一共给你m个操作，请判断给定的数据是自洽还是自相矛盾
// 自洽打印true，自相矛盾打印false
// 1 <= n <= 100    1 <= m <= 1000
// 总收入不会超过int类型范围
// 测试链接 : https://www.luogu.com.cn/problem/P2294
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 是 C++ 关键字，原方法 union(l, r, v) 改名 unite(l, r, v)；
// 3) 原 prepare() 保留，负责置 ans 与清零；init(n) 是统一入口；
// 4) Java 的 println(boolean) 输出 "true"/"false"，这里手写同名文本，不能用 0/1。
struct Code02_CunningMerchant {

	// 原 MAXN = 102：n 最大 100，内部用 n + 1 作为前缀和下标
	static const int MAXN = 102;

	int t, n, m;

	bool ans;

	std::vector<int> father;
	std::vector<int> dist;

	// 原 prepare()
	void prepare() {
		ans = true;
		for (int i = 1; i <= n; i++) {
			father[i] = i;
			dist[i] = 0;
		}
	}

	void init(int n_) {
		n = n_;
		father.assign(n + 1, 0);
		dist.assign(n + 1, 0);
		prepare();
	}

	int find(int i) {
		if (i != father[i]) {
			int tmp = father[i];
			father[i] = find(tmp);
			dist[i] += dist[tmp];
		}
		return father[i];
	}

	// 原方法名 union 与 C++ 关键字冲突，改名 unite
	void unite(int l, int r, int v) {
		int lf = find(l), rf = find(r);
		if (lf != rf) {
			father[lf] = rf;
			dist[lf] = v + dist[r] - dist[l];
		}
	}

	bool check(int l, int r, int v) {
		if (find(l) == find(r)) {
			if ((dist[l] - dist[r]) != v) {
				return false;
			}
		}
		return true;
	}

	// 对应原 Java 的 main：第一行 t，每组是 n m 加 m 条 l r v，输出 true / false
	void solve() {
		if (!(std::cin >> t)) return;
		for (int c = 1; c <= t; c++) {
			int n0, m0;
			std::cin >> n0 >> m0;
			m = m0;
			init(n0 + 1);
			for (int i = 1, l, r, v; i <= m; i++) {
				std::cin >> l >> r >> v;
				r = r + 1;
				if (!check(l, r, v)) {
					ans = false;
				} else {
					unite(l, r, v);
				}
			}
			std::cout << (ans ? "true" : "false") << '\n';
		}
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code02_CunningMerchant o;
	o.solve();
	return 0;
}
#endif