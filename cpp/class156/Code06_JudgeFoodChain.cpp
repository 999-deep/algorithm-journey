// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code06_JudgeFoodChain
// 题目：甄别食物链（洛谷 P2024 / NOI2001 食物链）
//   n 只动物（1~n），每只是 A/B/C 之一，A吃B、B吃C、C吃A。k 句话，两类：
//   1 X Y（同类）、2 X Y（X 吃 Y）。与前面真话冲突、编号 > n、或「吃自己」都算假话，
//   返回假话数量。1 <= n <= 5*10^4，1 <= k <= 10^5。
// 题目链接：https://www.luogu.com.cn/problem/P2024
// 原文件  ：src/class156/Code06_JudgeFoodChain.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_JudgeFoodChain.cpp -o Code06
// （find 是递归的，最坏链长 5*10^4，本地跑大测试用 "-Wl,--stack,268435456"）
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>

// 甄别食物链
// 一共有n只动物，编号1 ~ n，每只动物都是A、B、C中的一种，A吃B、B吃C、C吃A
// 一共有k句话，希望你判断哪些话是假话，每句话是如下两类句子中的一类
// 1 X Y : 第X只动物和第Y只动物是同类
// 2 X Y : 第X只动物吃第Y只动物
// 当前的话与前面的某些真话冲突，视为假话
// 当前的话提到的X和Y，有任何一个大于n，视为假话
// 当前的话如果关于吃，又有X==Y，视为假话
// 返回k句话中，假话的数量
// 1 <= n <= 5 * 10^4    1 <= k <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P2024
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 是 C++ 关键字，原方法 union(op, l, r) 改名 unite(op, l, r)；
// 3) 原 prepare() 保留（ans = 0 + 1~n 清零），init(n) 是统一入口；
// 4) 原 main 用 StreamTokenizer 读整数，这里 cin >> 等价（全是整数，没有字符）。
struct Code06_JudgeFoodChain {

	static const int MAXN = 50001;

	int n, k, ans;

	std::vector<int> father;

	// dist[i] = 0，代表i和头是同类
	// dist[i] = 1，代表i吃头
	// dist[i] = 2，代表i被头吃
	std::vector<int> dist;

	// 原 prepare()
	void prepare() {
		ans = 0;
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
			dist[i] = (dist[i] + dist[tmp]) % 3;
		}
		return father[i];
	}

	// op == 1, 1 l r，l和r是同类
	// op == 2, 2 l r，l吃r
	// 原方法名 union 与 C++ 关键字冲突，改名 unite
	void unite(int op, int l, int r) {
		int lf = find(l), rf = find(r), v = op == 1 ? 0 : 1;
		if (lf != rf) {
			father[lf] = rf;
			dist[lf] = (dist[r] - dist[l] + v + 3) % 3;
		}
	}

	bool check(int op, int l, int r) {
		if (l > n || r > n || (op == 2 && l == r)) {
			return false;
		}
		if (find(l) == find(r)) {
			if (op == 1) {
				if (dist[l] != dist[r]) {
					return false;
				}
			} else {
				if ((dist[l] - dist[r] + 3) % 3 != 1) {
					return false;
				}
			}
		}
		return true;
	}

	// 对应原 Java 的 main：n k，然后 k 行 op l r，输出一行假话数量
	void solve() {
		if (!(std::cin >> n >> k)) return;
		init(n);
		for (int i = 1, op, l, r; i <= k; i++) {
			std::cin >> op >> l >> r;
			if (!check(op, l, r)) {
				ans++;
			} else {
				unite(op, l, r);
			}
		}
		std::cout << ans << '\n';
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code06_JudgeFoodChain o;
	o.solve();
	return 0;
}
#endif