// 团建，java版
// 一共有n个人，每个人给定组号，一共有m条边，代表两人之间有矛盾
// 一共有k个小组，可能有的组没人，但是组依然存在
// 假设组a和组b，两个组的人一起去团建，组a和组b的所有人，可以重新打乱
// 如果所有人最多分成两个集团，每人都要参加划分，并且每个集团的内部不存在矛盾
// 那么组a和组b就叫做一个"合法组对"，注意，组b和组a就不用重复计算了
// 一共有k个组，随意选两个组的情况很多，计算一共有多少个"合法组对"
// 1 <= n、m、k <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1444C
// 测试链接 : https://codeforces.com/problemset/problem/1444/C
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）union 是 C++ 关键字，Java 的方法 union(x, y) 改名 unite(x, y)
// 2）crossEdge 是 int[MAXN][4] 的二维数组 + Arrays.sort(比较器)；
//    std::sort 排不了数组类型，所以按值排序改用 std::qsort + 比较器（同 .1 的写法）
// 3）补一个 init()：把 cnt / opsize 清零、把 conflict[1..k] 清空，
//    否则反复调用时上一组数据的"组内冲突"会残留（单次运行无影响）
// 4）答案 must 用 long long：(long long)k * (k - 1) / 2，k 到 5e5 时约 1.25e11

#include <iostream>
#include <cstdlib>

const int MAXN = 500001;

int n, m, k;

// 每个节点的组号
int team[MAXN];
// 每条边有两个端点
int edge[MAXN][2];

// 两个端点为不同组的边，u、uteam、v、vteam
int crossEdge[MAXN][4];
// 两个端点为不同组的边的数量
int cnt = 0;

// conflict[i] = true，表示i号组自己去划分二分图，依然有冲突
// conflict[i] = false，表示i号组自己去划分二分图，没有冲突
bool conflict[MAXN];

// 可撤销并查集
int father[MAXN << 1];
int siz[MAXN << 1];
int rollback[MAXN << 1][2];
int opsize;

int cmpCrossEdge(const void* a, const void* b) {
	const int* x = (const int*) a;
	const int* y = (const int*) b;
	if (x[1] != y[1]) {
		return x[1] < y[1] ? -1 : 1;
	}
	if (x[3] != y[3]) {
		return x[3] < y[3] ? -1 : 1;
	}
	return 0;
}

void init() {
	cnt = 0;
	opsize = 0;
	for (int i = 1; i <= k; i++) {
		conflict[i] = false;
	}
}

int find(int i) {
	while (i != father[i]) {
		i = father[i];
	}
	return i;
}

void unite(int x, int y) {
	int fx = find(x);
	int fy = find(y);
	if (siz[fx] < siz[fy]) {
		int tmp = fx;
		fx = fy;
		fy = tmp;
	}
	father[fy] = fx;
	siz[fx] += siz[fy];
	rollback[++opsize][0] = fx;
	rollback[opsize][1] = fy;
}

void undo() {
	int fx = rollback[opsize][0];
	int fy = rollback[opsize--][1];
	father[fy] = fy;
	siz[fx] -= siz[fy];
}

void filter() {
	for (int i = 1; i <= 2 * n; i++) {
		father[i] = i;
		siz[i] = 1;
	}
	for (int i = 1, u, v; i <= m; i++) {
		u = edge[i][0];
		v = edge[i][1];
		if (team[u] < team[v]) {
			crossEdge[++cnt][0] = u;
			crossEdge[cnt][1] = team[u];
			crossEdge[cnt][2] = v;
			crossEdge[cnt][3] = team[v];
		} else if (team[u] > team[v]) {
			crossEdge[++cnt][0] = v;
			crossEdge[cnt][1] = team[v];
			crossEdge[cnt][2] = u;
			crossEdge[cnt][3] = team[u];
		} else {
			if (conflict[team[u]]) {
				continue;
			}
			if (find(u) == find(v)) {
				k--;
				conflict[team[u]] = true;
			} else {
				unite(u, v + n);
				unite(v, u + n);
			}
		}
	}
}

long long compute() {
	std::qsort(crossEdge + 1, cnt, sizeof(crossEdge[0]), cmpCrossEdge);
	long long ans = (long long) k * (k - 1) / 2;
	int u, uteam, v, vteam, unionCnt;
	for (int l = 1, r = 1; l <= cnt; l = ++r) {
		uteam = crossEdge[l][1];
		vteam = crossEdge[l][3];
		while (r + 1 <= cnt && crossEdge[r + 1][1] == uteam && crossEdge[r + 1][3] == vteam) {
			r++;
		}
		if (conflict[uteam] || conflict[vteam]) {
			continue;
		}
		unionCnt = 0;
		for (int i = l; i <= r; i++) {
			u = crossEdge[i][0];
			v = crossEdge[i][2];
			if (find(u) == find(v)) {
				ans--;
				break;
			} else {
				unite(u, v + n);
				unite(v, u + n);
				unionCnt += 2;
			}
		}
		for (int i = 1; i <= unionCnt; i++) {
			undo();
		}
	}
	return ans;
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m >> k;
	for (int i = 1; i <= n; i++) {
		std::cin >> team[i];
	}
	for (int i = 1; i <= m; i++) {
		std::cin >> edge[i][0] >> edge[i][1];
	}
	init();
	filter();
	std::cout << compute() << "\n";
	return 0;
}

#endif