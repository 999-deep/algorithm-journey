// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code08_Gangster
// 题目：团伙（洛谷 P1892 / BOI2003）
//   n 个成员、m 条事实：F l r 是朋友、E l r 是敌人。朋友同帮、敌人不同帮、
//   敌人的敌人是朋友；数一共有多少个帮（推不出朋友关系的人自己算一个帮）。
//   1 <= n <= 1000，1 <= m <= 5000，输入保证无矛盾。
// 题目链接：https://www.luogu.com.cn/problem/P1892
// 原文件  ：src/class156/Code08_Gangster.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Gangster.cpp -o Code08
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>
#include <string>

// 团伙
// 注意洛谷关于本题的描述有问题，请按照如下的描述来理解题意
// 一共有n个黑帮成员，编号1 ~ n，发现了m条事实，每条事实一定属于如下两种类型中的一种
// F l r : l号成员和r号成员是朋友
// E l r : l号成员和r号成员是敌人
// 黑帮遵守如下的约定，敌人的敌人一定是朋友，朋友都来自同一个黑帮，敌人一定不是同一个黑帮
// 如果根据事实无法推断出一个成员有哪些朋友，那么该成员自己是一个黑帮
// 输入数据不存在矛盾，也就是任何两人不会推出既是朋友又是敌人的结论
// 遵守上面的约定，根据m条事实，计算黑帮有多少个
// 1 <= n <= 1000    1 <= m <= 5000
// 测试链接 : https://www.luogu.com.cn/problem/P1892
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 是 C++ 关键字，原方法 union(l, r) 改名 unite(l, r)；
// 3) 原 Kattio 读写工具类是 Java 的 IO 封装，C++ 用 cin >> op >> l >> r 替代（语义一致）；
// 4) 语义提醒（不是 bug，是模版本身的约定）：enemy[i] 只记「一个」敌人，处理的规则是
//    「同一个点 l 的敌人互为朋友」+「朋友同帮」，即 E-E 共享同一个中点才合并。
//    若把「不同帮的人一律当成敌人」再做一轮传递，答案会再变小，那不是本题判定的语义。
struct Code08_Gangster {

	static const int MAXN = 1001;

	int n, m;

	std::vector<int> father;

	// enemy[i] 记录 i 的一个敌人
	std::vector<int> enemy;

	// 原 prepare()
	void prepare() {
		for (int i = 1; i <= n; i++) {
			father[i] = i;
			enemy[i] = 0;
		}
	}

	void init(int n_) {
		n = n_;
		father.assign(n + 1, 0);
		enemy.assign(n + 1, 0);
		prepare();
	}

	int find(int i) {
		father[i] = father[i] == i ? i : find(father[i]);
		return father[i];
	}

	// 原方法名 union 与 C++ 关键字冲突，改名 unite
	void unite(int l, int r) {
		father[find(l)] = find(r);
	}

	// 对应原 Java 的 main：n m，然后 m 行 "F/E l r"，输出帮派数
	void solve() {
		if (!(std::cin >> n >> m)) return;
		init(n);
		std::string op;
		int l, r;
		for (int i = 1; i <= m; i++) {
			std::cin >> op >> l >> r;
			if (op == "F") {
				unite(l, r);
			} else {
				if (enemy[l] == 0) {
					enemy[l] = r;
				} else {
					unite(enemy[l], r);
				}
				if (enemy[r] == 0) {
					enemy[r] = l;
				} else {
					unite(l, enemy[r]);
				}
			}
		}
		int ans = 0;
		for (int i = 1; i <= n; i++) {
			if (i == father[i]) {
				ans++;
			}
		}
		std::cout << ans << '\n';
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code08_Gangster o;
	o.solve();
	return 0;
}
#endif