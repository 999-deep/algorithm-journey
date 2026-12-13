// 矩阵内第k小，第二种写法，C++版
// 给定一个n * n的矩阵，接下来有q条查询，格式如下
// 查询 a b c d k : 左上角(a, b)，右下角(c, d)，打印该区域中第k小的数
// 1 <= n <= 500
// 1 <= q <= 6 * 10^4
// 0 <= 矩阵中的数字 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P1527
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
// （原 Java 文件里这段 C++ 是被注释掉的，这里放开并按规范整理）

#include <iostream>
#include <algorithm>

const int MAXN = 501;
const int MAXQ = 1000001;

struct Number {
	int x, y, v;
};

bool numberCmp(const Number& p, const Number& q) {
	return p.v < q.v;
}

int n, q;

Number xyv[MAXN * MAXN];
int cntv = 0;

int qid[MAXQ];
int a[MAXQ];
int b[MAXQ];
int c[MAXQ];
int d[MAXQ];
int k[MAXQ];

int tree[MAXN][MAXN];
int used = 0;

int lset[MAXQ];
int rset[MAXQ];

int ans[MAXQ];

int lowbit(int i) {
	return i & -i;
}

void add(int x, int y, int v) {
	for (int i = x; i <= n; i += lowbit(i)) {
		for (int j = y; j <= n; j += lowbit(j)) {
			tree[i][j] += v;
		}
	}
}

int sum(int x, int y) {
	int ret = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		for (int j = y; j > 0; j -= lowbit(j)) {
			ret += tree[i][j];
		}
	}
	return ret;
}

int query(int ja, int jb, int jc, int jd) {
	return sum(jc, jd) - sum(ja - 1, jd) - sum(jc, jb - 1) + sum(ja - 1, jb - 1);
}

void compute(int ql, int qr, int vl, int vr) {
	if (ql > qr) {
		return;
	}
	if (vl == vr) {
		for (int i = ql; i <= qr; i++) {
			ans[qid[i]] = xyv[vl].v;
		}
	} else {
		int mid = (vl + vr) >> 1;
		int lsiz = 0, rsiz = 0;
		while (used < mid) {
			used++;
			add(xyv[used].x, xyv[used].y, 1);
		}
		while (used > mid) {
			add(xyv[used].x, xyv[used].y, -1);
			used--;
		}
		for (int i = ql; i <= qr; i++) {
			int id = qid[i];
			int satisfy = query(a[id], b[id], c[id], d[id]);
			if (satisfy >= k[id]) {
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
	std::cin >> n >> q;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			xyv[++cntv].x = i;
			xyv[cntv].y = j;
			std::cin >> xyv[cntv].v;
		}
	}
	for (int i = 1; i <= q; i++) {
		qid[i] = i;
		std::cin >> a[i] >> b[i] >> c[i] >> d[i] >> k[i];
	}
	std::sort(xyv + 1, xyv + cntv + 1, numberCmp);
	compute(1, q, 1, cntv);
	for (int i = 1; i <= q; i++) {
		std::cout << ans[i] << '\n';
	}
	return 0;
}

#endif