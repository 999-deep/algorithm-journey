// 陨石雨，第二种写法，java版
// 一共有n个国家，给定n个数字，表示每个国家希望收集到的陨石数量
// 一共有m个区域，1号区顺时针到2号区...m号区顺时针到1号区，即环形相连
// 每个区域只属于某一个国家，给定m个数字，表示每个区域归属给哪个国家
// 接下来会依次发生k场陨石雨，陨石雨格式 l r num，含义如下
// 从l号区域顺时针到r号区域发生了陨石雨，每个区域都增加num个陨石
// 打印每个国家经历前几场陨石雨，可以达到收集要求，如果无法满足，打印"NIE"
// 1 <= n、m、k <= 3 * 10^5    1 <= 陨石数量 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3527
// 提交以下的code，提交时请把类名改成"Main"
// java实现的逻辑一定是正确的，但无法通过所有测试用例，内存使用过大
// 因为这道题只考虑C++能通过的空间极限，根本没考虑java的用户
// 想通过用C++实现，本节课Code03_Meteors4文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// 第二种写法用全局游标 used，差分树状数组里永远是"前used场陨石雨"的累计，
// 所以往右走时不用 need -= satisfy（详见 Code01_RangeKth2.cpp 顶部说明）。

#include <iostream>

const int MAXN = 300001;

int n, m, k;

int qid[MAXN];
int need[MAXN];

int rainl[MAXN];
int rainr[MAXN];
int num[MAXN];

int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cnt = 0;

long long tree[MAXN << 1];
// 下了多少场陨石雨
int used = 0;

int lset[MAXN];
int rset[MAXN];

int ans[MAXN];

void addEdge(int i, int v) {
	nxt[++cnt] = head[i];
	to[cnt] = v;
	head[i] = cnt;
}

int lowbit(int i) {
	return i & -i;
}

void add(int i, int v) {
	if (i <= 0) {
		return;
	}
	int siz = m * 2;
	while (i <= siz) {
		tree[i] += v;
		i += lowbit(i);
	}
}

void addRange(int l, int r, int v) {
	add(l, v);
	add(r + 1, -v);
}

long long query(int i) {
	long long ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

void compute(int ql, int qr, int vl, int vr) {
	if (ql > qr) {
		return;
	}
	if (vl == vr) {
		for (int i = ql; i <= qr; i++) {
			ans[qid[i]] = vl;
		}
	} else {
		int mid = (vl + vr) >> 1;
		int lsiz = 0, rsiz = 0;
		// 数据不够就叠加
		while (used < mid) {
			used++;
			addRange(rainl[used], rainr[used], num[used]);
		}
		// 数据超了就撤销
		while (used > mid) {
			addRange(rainl[used], rainr[used], -num[used]);
			used--;
		}
		for (int i = ql; i <= qr; i++) {
			int id = qid[i];
			long long satisfy = 0;
			for (int e = head[id]; e > 0; e = nxt[e]) {
				satisfy += query(to[e]) + query(to[e] + m);
				if (satisfy >= need[id]) {
					break;
				}
			}
			if (satisfy >= need[id]) {
				lset[++lsiz] = id;
			} else {
				rset[++rsiz] = id;
			}
		}
		for (int i = 1; i <= lsiz; i++) {
			qid[ql + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			qid[ql + lsiz + i - 1] = rset[i];
		}
		compute(ql, ql + lsiz - 1, vl, mid);
		compute(ql + lsiz, qr, mid + 1, vr);
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	for (int i = 1, nation; i <= m; i++) {
		std::cin >> nation;
		addEdge(nation, i);
	}
	for (int i = 1; i <= n; i++) {
		qid[i] = i;
		std::cin >> need[i];
	}
	std::cin >> k;
	for (int i = 1; i <= k; i++) {
		std::cin >> rainl[i] >> rainr[i] >> num[i];
		if (rainr[i] < rainl[i]) {
			rainr[i] += m;
		}
	}
	compute(1, n, 1, k + 1);
	for (int i = 1; i <= n; i++) {
		if (ans[i] == k + 1) {
			std::cout << "NIE" << "\n";
		} else {
			std::cout << ans[i] << "\n";
		}
	}
	return 0;
}

#endif