// 矩阵内第k小，第一种写法，java版
// 给定一个n * n的矩阵，接下来有q条查询，格式如下
// 查询 a b c d k : 左上角(a, b)，右下角(c, d)，打印该区域中第k小的数
// 1 <= n <= 500
// 1 <= q <= 6 * 10^4
// 0 <= 矩阵中的数字 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P1527
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）Java 的 int[][] xyv 不能直接 std::sort，改成 struct Number { x, y, v }
// 2）Java 的 FastReader 换成 cin 关同步
// 3）二维树状数组存的是"该位置是否被插入"，每个位置最多 1，所以 int 够用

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

// 矩阵中的每个数字，所在行x、所在列y、数值v
Number xyv[MAXN * MAXN];
// 矩阵中一共有多少个数字，cntv就是矩阵的规模
int cntv = 0;

// 查询任务的编号
int qid[MAXQ];
// 查询范围的左上角坐标
int a[MAXQ];
int b[MAXQ];
// 查询范围的右下角坐标
int c[MAXQ];
int d[MAXQ];
// 查询矩阵内第k小
int k[MAXQ];

// 二维树状数组
int tree[MAXN][MAXN];

// 整体二分
int lset[MAXQ];
int rset[MAXQ];

// 每条查询的答案
int ans[MAXQ];

int lowbit(int i) {
	return i & -i;
}

// 二维空间中，(x,y)位置的词频加v
void add(int x, int y, int v) {
	for (int i = x; i <= n; i += lowbit(i)) {
		for (int j = y; j <= n; j += lowbit(j)) {
			tree[i][j] += v;
		}
	}
}

// 二维空间中，左上角(1,1)到右下角(x,y)范围上的词频累加和
int sum(int x, int y) {
	int ret = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		for (int j = y; j > 0; j -= lowbit(j)) {
			ret += tree[i][j];
		}
	}
	return ret;
}

// 二维空间中，左上角(a,b)到右下角(c,d)范围上的词频累加和
int query(int ja, int jb, int jc, int jd) {
	return sum(jc, jd) - sum(ja - 1, jd) - sum(jc, jb - 1) + sum(ja - 1, jb - 1);
}

// 整体二分：问题范围[ql..qr]，答案范围[vl..vr]，答案范围是数字的排名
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
		// 把排名在[vl..mid]的数字插到对应的二维位置上
		for (int i = vl; i <= mid; i++) {
			add(xyv[i].x, xyv[i].y, 1);
		}
		int lsiz = 0, rsiz = 0;
		for (int i = ql; i <= qr; i++) {
			int id = qid[i];
			int satisfy = query(a[id], b[id], c[id], d[id]);
			if (satisfy >= k[id]) {
				lset[++lsiz] = id;
			} else {
				k[id] -= satisfy;
				rset[++rsiz] = id;
			}
		}
		for (int i = 1; i <= lsiz; i++) {
			qid[ql + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			qid[ql + lsiz + i - 1] = rset[i];
		}
		// 撤回数据状况
		for (int i = vl; i <= mid; i++) {
			add(xyv[i].x, xyv[i].y, -1);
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
		std::cout << ans[i] << "\n";
	}
	return 0;
}

#endif