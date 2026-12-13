// 可持久化并查集模版题，java版
// 数字从1到n，一开始每个数字所在的集合只有自己
// 实现如下三种操作，第i条操作发生后，所有数字的状况记为i版本，操作一共发生m次
// 操作 1 x y : 基于上个操作生成的版本，将x的集合与y的集合合并，生成当前的版本
// 操作 2 x   : 拷贝第x号版本的状况，生成当前的版本
// 操作 3 x y : 拷贝上个操作生成的版本，生成当前的版本，查询x和y是否属于一个集合
// 1 <= n <= 10^5
// 1 <= m <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3402
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）union 是 C++ 关键字，Java 里的方法 union(x, y, v) 改名 unite(x, y, v)，逻辑一字未改
// 2）find 保留原名：本文件不用 using namespace std，std::find 需要 3 个参数，不会被重载到
// 3）ls / rs / val 三个数组各 8000001 个 int（约 96 MB），放在静态区，零初始化
// 4）Java 的 static 变量在 C++ 里就是全局变量；cnt 的清零集中放进 init()，
//    main 里和测试程序里都显式调用，算法函数内部不做任何清零

#include <iostream>

const int MAXM = 200001;

const int MAXT = 8000001;

int n, m;

// rootfa[i] = j，表示father数组，i版本的头节点编号为j
int rootfa[MAXM];

// rootsiz[i] = j，表示siz数组，i版本的头节点编号为j
int rootsiz[MAXM];

// 可持久化father数组和可持久化siz数组，共用一个ls、rs、val
// 因为可持久化时，分配的节点编号不同，所以可以共用
int ls[MAXT];
int rs[MAXT];
int val[MAXT];
int cnt = 0;

void init() {
	cnt = 0;
}

// 建立可持久化的father数组
int buildfa(int l, int r) {
	int rt = ++cnt;
	if (l == r) {
		val[rt] = l;
	} else {
		int mid = (l + r) / 2;
		ls[rt] = buildfa(l, mid);
		rs[rt] = buildfa(mid + 1, r);
	}
	return rt;
}

// 建立可持久化的siz数组
int buildsiz(int l, int r) {
	int rt = ++cnt;
	if (l == r) {
		val[rt] = 1;
	} else {
		int mid = (l + r) / 2;
		ls[rt] = buildsiz(l, mid);
		rs[rt] = buildsiz(mid + 1, r);
	}
	return rt;
}

// 来自讲解157，题目1，修改数组中一个位置的值，生成新版本的数组
// 如果i属于可持久化father数组的节点，那么修改的就是father数组
// 如果i属于可持久化siz数组的节点，那么修改的就是siz数组
int update(int jobi, int jobv, int l, int r, int i) {
	int rt = ++cnt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	if (l == r) {
		val[rt] = jobv;
	} else {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
		} else {
			rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
		}
	}
	return rt;
}

// 来自讲解157，题目1，查询数组中一个位置的值
// 如果i属于可持久化father数组的节点，那么查询的就是father数组
// 如果i属于可持久化siz数组的节点，那么查询的就是siz数组
int query(int jobi, int l, int r, int i) {
	if (l == r) {
		return val[i];
	}
	int mid = (l + r) / 2;
	if (jobi <= mid) {
		return query(jobi, l, mid, ls[i]);
	} else {
		return query(jobi, mid + 1, r, rs[i]);
	}
}

// 基于v版本，查询x的集合头节点，不做扁平化
int find(int x, int v) {
	int fa = query(x, 1, n, rootfa[v]);
	while (x != fa) {
		x = fa;
		fa = query(x, 1, n, rootfa[v]);
	}
	return x;
}

// v版本已经拷贝了v-1版本，合并x所在的集合和y所在的集合，去更新v版本
void unite(int x, int y, int v) {
	int fx = find(x, v);
	int fy = find(y, v);
	if (fx != fy) {
		int xsiz = query(fx, 1, n, rootsiz[v]);
		int ysiz = query(fy, 1, n, rootsiz[v]);
		if (xsiz >= ysiz) {
			rootfa[v] = update(fy, fx, 1, n, rootfa[v]);
			rootsiz[v] = update(fx, xsiz + ysiz, 1, n, rootsiz[v]);
		} else {
			rootfa[v] = update(fx, fy, 1, n, rootfa[v]);
			rootsiz[v] = update(fy, xsiz + ysiz, 1, n, rootsiz[v]);
		}
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	init();
	rootfa[0] = buildfa(1, n);
	rootsiz[0] = buildsiz(1, n);
	for (int v = 1, op, x, y; v <= m; v++) {
		std::cin >> op;
		rootfa[v] = rootfa[v - 1];
		rootsiz[v] = rootsiz[v - 1];
		if (op == 1) {
			std::cin >> x >> y;
			unite(x, y, v);
		} else if (op == 2) {
			std::cin >> x;
			rootfa[v] = rootfa[x];
			rootsiz[v] = rootsiz[x];
		} else {
			std::cin >> x >> y;
			if (find(x, v) == find(y, v)) {
				std::cout << 1 << "\n";
			} else {
				std::cout << 0 << "\n";
			}
		}
	}
	return 0;
}

#endif