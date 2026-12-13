// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code01_DerivePartialSums
// 题目：推导部分和（洛谷 P8779，带权并查集模版题1）
//   有 n 个数字（下标 1~n）但不知道具体值，先给 m 个「l~r 累加和 = v」，再回答 q 个查询；
//   推不出来打印 "UNKNOWN"。1 <= n,m,q <= 10^5，累加和不超过 long 范围。
// 题目链接：https://www.luogu.com.cn/problem/P8779
// 原文件  ：src/class156/Code01_DerivePartialSums.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DerivePartialSums.cpp -o Code01
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>
#include <climits>

// 推导部分和，带权并查集模版题1
// 有n个数字，下标1 ~ n，但是并不知道每个数字是多少
// 先给出m个数字段的累加和，再查询q个数字段的累加和
// 给出数字段累加和的操作 l r v，代表l~r范围上的数字，累加和为v
// 查询数字段累加和的操作 l r，代表查询l~r范围上的数字累加和
// 请根据m个给定，完成q个查询，如果某个查询无法给出答案，打印"UNKNOWN"
// 1 <= n, m, q <= 10^5
// 累加和不会超过long类型范围
// 测试链接 : https://www.luogu.com.cn/problem/P8779
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 Java 的类改成 struct，类名、方法名、变量名、中文注释全部保留；
// 2) C++ 里 union 是关键字，不能当函数名，原方法 union(l, r, v) 改名为 unite(l, r, v)（见下方注释）；
// 3) 原 prepare() 保留原名，只负责按规模清零；init(n) 是本移植版的统一初始化入口
//    （先把 vector 定好规模，再调 prepare()），算法函数里不做 memset。
struct Code01_DerivePartialSums {

	// 原 MAXN = 100002，n 最大 10^5，前缀和下标要开到 10^5 + 1
	static const int MAXN = 100002;

	// 原 Long.MAX_VALUE，C++ 用 LLONG_MAX
	static constexpr long long INF = LLONG_MAX;

	int n, m, q;

	// father[i] 的语义不变，dist[i] 是 i 到代表节点的权值
	// （本题 dist 实际是「负的前缀和」，所以 dist[l] - dist[r] 才是 l~r 的累加和）
	std::vector<int> father;
	std::vector<long long> dist;

	// 原 prepare()：按 n 初始化并查集。这里的 n 已经是「原题 n + 1」，下标记为 1 ~ n
	void prepare() {
		for (int i = 0; i <= n; i++) {
			father[i] = i;
			dist[i] = 0;
		}
	}

	// 统一初始化入口：定规模 + 调 prepare()（tests / solve 里显式调用）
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

	// 原方法名 union，C++ 里 union 是关键字，故改名 unite（逻辑一模一样）
	void unite(int l, int r, long long v) {
		int lf = find(l), rf = find(r);
		if (lf != rf) {
			father[lf] = rf;
			dist[lf] = v + dist[r] - dist[l];
		}
	}

	long long query(int l, int r) {
		if (find(l) != find(r)) {
			return INF;
		}
		return dist[l] - dist[r];
	}

	// 对应原 Java 的 main：单组数据，n m q，然后 m 条 l r v，再 q 条 l r
	void solve() {
		int n0;
		if (!(std::cin >> n0)) return;
		std::cin >> m >> q;
		init(n0 + 1);
		int l, r;
		long long v;
		for (int i = 1; i <= m; i++) {
			std::cin >> l >> r >> v;
			r = r + 1;
			unite(l, r, v);
		}
		for (int i = 1; i <= q; i++) {
			std::cin >> l >> r;
			r = r + 1;
			v = query(l, r);
			if (v == INF) {
				std::cout << "UNKNOWN" << '\n';
			} else {
				std::cout << v << '\n';
			}
		}
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code01_DerivePartialSums o;
	o.solve();
	return 0;
}
#endif