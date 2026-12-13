// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code03_WrongAnswers
// 题目：错误答案数量（HDU 3038，带权并查集模版题3）
//   n 个数字（下标 1~n），操作 l r v 表示 l~r 的累加和为 v；若某条操作与之前的信息
//   矛盾，就认为这条操作是错的、不执行；最后打印错误操作的数量。
//   1 <= n <= 200000，1 <= m <= 40000，多组数据读到 EOF。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=3038
//          https://vjudge.net/problem/HDU-3038
// 原文件  ：src/class156/Code03_WrongAnswers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_WrongAnswers.cpp -o Code03
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>

// 错误答案数量，带权并查集模版题3
// 有n个数字，下标1 ~ n，但是并不知道每个数字是多少
// 操作 l r v，代表l~r范围上累加和为v
// 一共m个操作，如果某个操作和之前的操作信息自相矛盾，认为当前操作是错误的，不进行这个操作
// 最后打印错误操作的数量
// 1 <= n <= 200000    1 <= m <= 40000
// 累加和不会超过int类型范围
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=3038
// 测试链接 : https://vjudge.net/problem/HDU-3038
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 是 C++ 关键字，原方法 union(l, r, v) 改名 unite(l, r, v)；
// 3) 原 main 用 while (in.nextToken() != TT_EOF) 吃多组数据，这里用 while (cin >> n >> m) 等价；
// 4) 原 prepare() 负责 ans = 0 与 0~n 清零，保留；init(n) 是统一入口。
struct Code03_WrongAnswers {

	// 原 MAXN = 200002：n 最大 200000，内部下标到 n + 1
	static const int MAXN = 200002;

	int n, m, ans;

	std::vector<int> father;
	std::vector<int> dist;

	// 原 prepare()
	void prepare() {
		ans = 0;
		for (int i = 0; i <= n; i++) {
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

	// 对应原 Java 的 main：多组数据（读到 EOF），每组 n m + m 条操作，输出一行错误数
	void solve() {
		int n0, m0;
		while (std::cin >> n0 >> m0) {
			m = m0;
			init(n0 + 1);
			for (int i = 1, l, r, v; i <= m; i++) {
				std::cin >> l >> r >> v;
				r = r + 1;
				if (!check(l, r, v)) {
					ans++;
				} else {
					unite(l, r, v);
				}
			}
			std::cout << ans << '\n';
		}
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code03_WrongAnswers o;
	o.solve();
	return 0;
}
#endif