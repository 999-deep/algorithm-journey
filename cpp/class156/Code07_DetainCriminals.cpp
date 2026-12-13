// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code07_DetainCriminals
// 题目：关押罪犯（洛谷 P1525 / NOIP2010 提高组）
//   n 个犯人分进两座监狱，m 条仇恨记录 l r v。每座监狱的暴力值 = 内部最大仇恨，
//   冲突值 = 两座监狱暴力值的较大者，求冲突值的最小可能值。
//   1 <= n <= 20000，1 <= m <= 100000，1 <= v <= 10^9。
// 题目链接：https://www.luogu.com.cn/problem/P1525
// 原文件  ：src/class156/Code07_DetainCriminals.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_DetainCriminals.cpp -o Code07
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>
#include <array>
#include <algorithm>

// 关押罪犯
// 一共有n个犯人，编号1 ~ n，一共有两个监狱，你可以决定每个犯人去哪个监狱
// 给定m条记录，每条记录 l r v，表示l号犯人和r号犯人的仇恨值
// 每个监狱的暴力值 = 该监狱中仇恨最深的犯人之间的仇恨值
// 冲突值 = max(第一座监狱的暴力值，第二座监狱的暴力值)
// 犯人的分配方案需要让这个冲突值最小，返回最小能是多少
// 1 <= n <= 20000    1 <= m <= 100000    1 <= 仇恨值 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P1525
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 是 C++ 关键字，原方法 union(l, r) 改名 unite(l, r)；
// 3) 原 int[][] arr 换成 std::vector<std::array<int, 3>>，下标 1~m 使用（0 号位不用），
//    排序用 std::sort(arr.begin() + 1, arr.begin() + m + 1, cmp) 对应
//    java 的 Arrays.sort(arr, 1, m + 1, (a, b) -> b[2] - a[2])；
// 4) 原 prepare() 保留，init(n) 是统一入口。
struct Code07_DetainCriminals {

	static const int MAXN = 20002;
	static const int MAXM = 100001;

	int n, m;

	std::vector<int> father;

	// enemy[i] 记录 i 的一个敌人（同一个人的敌人互为朋友，所以只记一个代表即可）
	std::vector<int> enemy;

	// arr[i] = {l, r, v}，i 从 1 开始
	std::vector<std::array<int, 3>> arr;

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

	bool same(int l, int r) {
		return find(l) == find(r);
	}

	int compute() {
		std::sort(arr.begin() + 1, arr.begin() + m + 1,
				[](const std::array<int, 3>& a, const std::array<int, 3>& b) {
					return a[2] > b[2];
				});
		int ans = 0;
		for (int i = 1, l, r, v; i <= m; i++) {
			l = arr[i][0];
			r = arr[i][1];
			v = arr[i][2];
			if (same(l, r)) {
				ans = v;
				break;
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
		return ans;
	}

	// 对应原 Java 的 main：n m，然后 m 行 l r v，输出最小冲突值
	void solve() {
		if (!(std::cin >> n >> m)) return;
		init(n);
		arr.assign(m + 1, std::array<int, 3>{0, 0, 0});
		for (int i = 1; i <= m; i++) {
			std::cin >> arr[i][0] >> arr[i][1] >> arr[i][2];
		}
		std::cout << compute() << '\n';
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code07_DetainCriminals o;
	o.solve();
	return 0;
}
#endif