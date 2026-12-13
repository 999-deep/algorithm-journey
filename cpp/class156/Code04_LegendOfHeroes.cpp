// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code04_LegendOfHeroes
// 题目：银河英雄传说（洛谷 P1196）
//   30000 艘战舰，初始各自一队；M l r 把 l 所在队伍整列接到 r 所在队伍末尾；
//   C l r 若不同队打印 -1，否则打印两者中间隔着几艘战舰。1 <= t <= 5 * 10^5。
// 题目链接：https://www.luogu.com.cn/problem/P1196
// 原文件  ：src/class156/Code04_LegendOfHeroes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LegendOfHeroes.cpp -o Code04
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

// 银河英雄传说
// 一共有30000搜战舰，编号1~30000，一开始每艘战舰各自成一队
// 如果若干战舰变成一队，那么队伍里的所有战舰竖直地排成一列
// 实现如下两种操作，操作一共调用t次
// M l r : 合并l号战舰所在队伍和r号战舰所在队伍
//         l号战舰的队伍，整体移动到，r号战舰所在队伍的最末尾战舰的后面
//         如果l号战舰和r号战舰已经是一队，不进行任何操作
// C l r : 如果l号战舰和r号战舰不在一个队伍，打印-1
//         如果l号战舰和r号战舰在一个队伍，打印它俩中间隔着几艘战舰
// 1 <= t <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P1196
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 是 C++ 关键字，原方法 union(l, r) 改名 unite(l, r)；
// 3) 原 Kattio 读写工具类是 Java 的 IO 封装，C++ 里用 cin >> string / int 直接替代
//    （关掉同步后同样快，语义一致：next() 读到空白为止）；
// 4) 原注释里的「递归会爆栈，所以用迭代来找代表节点」正是本文件的关键，find 保持迭代写法。
struct Code04_LegendOfHeroes {

	// 战舰编号 1 ~ 30000
	static const int MAXN = 30001;

	int n;
	std::vector<int> father;
	std::vector<int> dist;
	std::vector<int> size;

	// 递归会爆栈，所以用迭代来寻找并查集代表节点
	// （C++ 里这个数组叫 stack，与 std::stack 不冲突：成员名在 struct 作用域内，且本文件不用 using namespace std）
	std::vector<int> stack;

	// 原 prepare()：1 ~ n 各自一队。n 默认 30000（题目固定规模）
	void prepare() {
		for (int i = 1; i <= n; i++) {
			father[i] = i;
			dist[i] = 0;
			size[i] = 1;
		}
	}

	// 统一入口：n 固定 30000，测试里可以传更小的规模
	void init(int n_ = 30000) {
		n = n_;
		father.assign(n + 1, 0);
		dist.assign(n + 1, 0);
		size.assign(n + 1, 0);
		stack.assign(n + 1, 0);
		prepare();
	}

	// 迭代的方式实现find，递归方式实现会爆栈
	int find(int i) {
		int si = 0;
		while (i != father[i]) {
			stack[++si] = i;
			i = father[i];
		}
		stack[si + 1] = i;
		for (int j = si; j >= 1; j--) {
			father[stack[j]] = i;
			dist[stack[j]] += dist[stack[j + 1]];
		}
		return i;
	}

	// 原方法名 union 与 C++ 关键字冲突，改名 unite
	void unite(int l, int r) {
		int lf = find(l), rf = find(r);
		if (lf != rf) {
			father[lf] = rf;
			dist[lf] += size[rf];
			size[rf] += size[lf];
		}
	}

	int query(int l, int r) {
		if (find(l) != find(r)) {
			return -1;
		}
		return std::abs(dist[l] - dist[r]) - 1;
	}

	// 对应原 Java 的 main：t 行操作，M/C 加两个编号
	void solve() {
		init();
		int t;
		if (!(std::cin >> t)) return;
		std::string op;
		for (int i = 1, l, r; i <= t; i++) {
			std::cin >> op >> l >> r;
			if (op == "M") {
				unite(l, r);
			} else {
				std::cout << query(l, r) << '\n';
			}
		}
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code04_LegendOfHeroes o;
	o.solve();
	return 0;
}
#endif