// 带修改的区间第k小，java版
// 给定一个长度为n的数组arr，接下来是m条操作，每种操作是如下两种类型的一种
// 操作 C x y   : 把x位置的值修改成y
// 操作 Q x y v : 查询arr[x..y]范围上第v小的值
// 1 <= n、m <= 10^5
// 1 <= 数组中的值 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P2617
// 本题是讲解160，树套树模版题，现在作为带修改的整体二分模版题
//
// C++ 移植说明：
// 1）下标 1 开始；lowbit / add / sum / query 四个树状数组函数名与 Java 一致
// 2）add(int i, int v) 的形参 v 会遮蔽全局数组 v，语义与 Java 里同名的形参遮蔽字段一致
// 3）清空动作（tree、cnte、cntq）集中在 init()，main / tests 显式调用

#include <iostream>
#include <cstring>

const int MAXN = 100001;

const int MAXE = MAXN << 2;

const int INF = 1000000001;

int n, m;

int arr[MAXN];

// 事件编号组成的数组
int eid[MAXE];

// op == 1，代表修改事件，x处，值y，效果v
// op == 2，代表查询事件，[x..y]范围上查询第v小，q表示问题的编号
int op[MAXE];

int x[MAXE];

int y[MAXE];

int v[MAXE];

int q[MAXE];

int cnte = 0;

int cntq = 0;

// 树状数组
int tree[MAXN];

// 整体二分
int lset[MAXE];

int rset[MAXE];

// 查询的答案
int ans[MAXN];

void init() {
	cnte = 0;
	cntq = 0;
	std::memset(tree, 0, sizeof(tree));
	std::memset(ans, 0, sizeof(ans));
}

int lowbit(int i) {
	return i & -i;
}

void add(int i, int v) {
	while (i <= n) {
		tree[i] += v;
		i += lowbit(i);
	}
}

int sum(int i) {
	int ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

int query(int l, int r) {
	return sum(r) - sum(l - 1);
}

void compute(int el, int er, int vl, int vr) {
	if (el > er) {
		return;
	}
	if (vl == vr) {
		for (int i = el; i <= er; i++) {
			int id = eid[i];
			if (op[id] == 2) {
				ans[q[id]] = vl;
			}
		}
	} else {
		int mid = (vl + vr) >> 1;
		int lsiz = 0, rsiz = 0;
		for (int i = el; i <= er; i++) {
			int id = eid[i];
			if (op[id] == 1) {
				if (y[id] <= mid) {
					add(x[id], v[id]);
					lset[++lsiz] = id;
				} else {
					rset[++rsiz] = id;
				}
			} else {
				int satisfy = query(x[id], y[id]);
				if (v[id] <= satisfy) {
					lset[++lsiz] = id;
				} else {
					v[id] -= satisfy;
					rset[++rsiz] = id;
				}
			}
		}
		for (int i = 1; i <= lsiz; i++) {
			eid[el + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			eid[el + lsiz + i - 1] = rset[i];
		}
		for (int i = 1; i <= lsiz; i++) {
			int id = lset[i];
			if (op[id] == 1 && y[id] <= mid) {
				add(x[id], -v[id]);
			}
		}
		compute(el, el + lsiz - 1, vl, mid);
		compute(el + lsiz, er, mid + 1, vr);
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	init();
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
		op[++cnte] = 1;
		x[cnte] = i;
		y[cnte] = arr[i];
		v[cnte] = 1;
	}
	char type;
	for (int i = 1; i <= m; i++) {
		std::cin >> type;
		if (type == 'C') {
			int a, b;
			std::cin >> a >> b;
			op[++cnte] = 1;
			x[cnte] = a;
			y[cnte] = arr[a];
			v[cnte] = -1;
			op[++cnte] = 1;
			x[cnte] = a;
			y[cnte] = b;
			v[cnte] = 1;
			arr[a] = b;
		} else {
			op[++cnte] = 2;
			x[cnte] = 0;
			y[cnte] = 0;
			v[cnte] = 0;
			std::cin >> x[cnte] >> y[cnte] >> v[cnte];
			q[cnte] = ++cntq;
		}
	}
	for (int i = 1; i <= cnte; i++) {
		eid[i] = i;
	}
	compute(1, cnte, 0, INF);
	for (int i = 1; i <= cntq; i++) {
		std::cout << ans[i] << '\n';
	}
	return 0;
}

#endif