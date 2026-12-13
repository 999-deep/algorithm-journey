// 树状数组套线段树，java版
// 给定一个长度为n的数组arr，下标1~n，每条操作都是如下5种类型中的一种，一共进行m次操作
// 操作 1 x y z : 查询数字z在arr[x..y]中的排名
// 操作 2 x y z : 查询arr[x..y]中排第z名的数字
// 操作 3 x y   : arr中x位置的数字改成y
// 操作 4 x y z : 查询数字z在arr[x..y]中的前驱，不存在返回-2147483647
// 操作 5 x y z : 查询数字z在arr[x..y]中的后继，不存在返回+2147483647
// 1 <= n、m <= 2 * 10^5
// 数组中的值永远在[0, 10^8]范围内
// 测试链接 : https://www.luogu.com.cn/problem/P3380
// 本题之后增加了测试用例，数据范围放大到 2 * 10^5
// 树状数组套线段树的java实现和C++实现都能通过
//
// C++17 移植说明：
// 1. 外层是树状数组（下标是 arr 的位置），每个树状数组节点 root[i] 挂一棵权值线段树
//    （下标是离散化后的数字排名 1~s），与 Java 版逐行对应。
// 2. left/right 改名 ls/rs：std::left / std::right 与全局数组同名会冲突，纯改名。
// 3. 查询时把 r 位置的 O(log n) 棵树记进 addTree、l-1 位置的记进 minusTree，
//    然后在权值线段树上同步向下走、边减边累加，所以 innerSmall / innerQuery
//    不需要头节点参数，靠两个全局数组就够了（这是树状数组套线段树相对
//    线段树套线段树的关键优化，少一个 log）。

#include <cstdio>
#include <cstdlib>
#include <climits>
#include <algorithm>

const int MAXN = 200001;
const int MAXT = MAXN * 160;
const int INF = INT_MAX;
int n, m, s;
int arr[MAXN];
int ques[MAXN][4];

// 离散化用
int sorted[MAXN * 2];

// 一切有关线段树的部分，讲解111和讲解114
// 线段树下标的范围[1, s]，s是不同数字的个数
// 线段树收集的信息：某个数字出现的次数
int root[MAXN];
int sum[MAXT];
int ls[MAXT];
int rs[MAXT];
int cntt = 0;

// 树状数组下标范围[1, n]，每个位置对应一棵线段树
// addTree[i] 记录 +1 的线段树根节点编号，minusTree[i] 记录 -1 的线段树根节点编号
int addTree[MAXN];
int minusTree[MAXN];
int cntadd;
int cntminus;

int kth(int num) {
	int l = 1, r = s, mid;
	while (l <= r) {
		mid = (l + r) / 2;
		if (sorted[mid] == num) {
			return mid;
		} else if (sorted[mid] < num) {
			l = mid + 1;
		} else {
			r = mid - 1;
		}
	}
	return -1;
}

int lowbit(int i) {
	return i & -i;
}

// 第jobi小的数字，增加jobv的计数，数字范围l~r，节点编号i，返回头节点编号
int innerAdd(int jobi, int jobv, int l, int r, int i) {
	if (i == 0) {
		i = ++cntt;
	}
	if (l == r) {
		sum[i] += jobv;
	} else {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[i] = innerAdd(jobi, jobv, l, mid, ls[i]);
		} else {
			rs[i] = innerAdd(jobi, jobv, mid + 1, r, rs[i]);
		}
		sum[i] = sum[ls[i]] + sum[rs[i]];
	}
	return i;
}

// 查询比jobi小的数字个数，数字范围l~r
// 不需要头节点编号，因为有多棵树，所有的头节点记录在addTree、minusTree
int innerSmall(int jobi, int l, int r) {
	if (l == r) {
		return 0;
	}
	int mid = (l + r) / 2;
	if (jobi <= mid) {
		for (int i = 1; i <= cntadd; i++) {
			addTree[i] = ls[addTree[i]];
		}
		for (int i = 1; i <= cntminus; i++) {
			minusTree[i] = ls[minusTree[i]];
		}
		return innerSmall(jobi, l, mid);
	} else {
		int leftsum = 0;
		for (int i = 1; i <= cntadd; i++) {
			leftsum += sum[ls[addTree[i]]];
			addTree[i] = rs[addTree[i]];
		}
		for (int i = 1; i <= cntminus; i++) {
			leftsum -= sum[ls[minusTree[i]]];
			minusTree[i] = rs[minusTree[i]];
		}
		return leftsum + innerSmall(jobi, mid + 1, r);
	}
}

// 查询第jobk小的数字，数字范围l~r
// 不需要头节点编号，因为有多棵树，所有的头节点记录在addTree、minusTree
int innerQuery(int jobk, int l, int r) {
	if (l == r) {
		return l;
	}
	int mid = (l + r) / 2;
	int leftsum = 0;
	for (int i = 1; i <= cntadd; i++) {
		leftsum += sum[ls[addTree[i]]];
	}
	for (int i = 1; i <= cntminus; i++) {
		leftsum -= sum[ls[minusTree[i]]];
	}
	if (jobk <= leftsum) {
		for (int i = 1; i <= cntadd; i++) {
			addTree[i] = ls[addTree[i]];
		}
		for (int i = 1; i <= cntminus; i++) {
			minusTree[i] = ls[minusTree[i]];
		}
		return innerQuery(jobk, l, mid);
	} else {
		for (int i = 1; i <= cntadd; i++) {
			addTree[i] = rs[addTree[i]];
		}
		for (int i = 1; i <= cntminus; i++) {
			minusTree[i] = rs[minusTree[i]];
		}
		return innerQuery(jobk - leftsum, mid + 1, r);
	}
}

// arr中i下标的数字，增加cnt的计数
void add(int i, int cnt) {
	for (int j = i; j <= n; j += lowbit(j)) {
		root[j] = innerAdd(arr[i], cnt, 1, s, root[j]);
	}
}

// arr中i下标的数字，改成v
void update(int i, int v) {
	add(i, -1);
	arr[i] = kth(v);
	add(i, 1);
}

// arr[l..r]范围上，比v小的数字个数
int small(int l, int r, int v) {
	cntadd = cntminus = 0;
	for (int i = r; i > 0; i -= lowbit(i)) {
		addTree[++cntadd] = root[i];
	}
	for (int i = l - 1; i > 0; i -= lowbit(i)) {
		minusTree[++cntminus] = root[i];
	}
	return innerSmall(v, 1, s);
}

// arr[l..r]范围上，查询第k小的数字是什么
int number(int l, int r, int k) {
	cntadd = cntminus = 0;
	for (int i = r; i > 0; i -= lowbit(i)) {
		addTree[++cntadd] = root[i];
	}
	for (int i = l - 1; i > 0; i -= lowbit(i)) {
		minusTree[++cntminus] = root[i];
	}
	return sorted[innerQuery(k, 1, s)];
}

// arr[l..r]范围上，查询v的前驱
int pre(int l, int r, int v) {
	int rank = small(l, r, v) + 1;
	if (rank == 1) {
		return -INF;
	}
	return number(l, r, rank - 1);
}

// arr[l..r]范围上，查询v的后继
int post(int l, int r, int v) {
	if (v == s) {
		return INF;
	}
	int sml = small(l, r, v + 1);
	if (sml == r - l + 1) {
		return INF;
	}
	return number(l, r, sml + 1);
}

void prepare() {
	s = 0;
	for (int i = 1; i <= n; i++) {
		sorted[++s] = arr[i];
	}
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 3) {
			sorted[++s] = ques[i][2];
		} else if (ques[i][0] != 2) {
			// 操作1、4、5涉及到的数字
			sorted[++s] = ques[i][3];
		}
	}
	std::sort(sorted + 1, sorted + s + 1);
	int len = 1;
	for (int i = 2; i <= s; i++) {
		if (sorted[len] != sorted[i]) {
			sorted[++len] = sorted[i];
		}
	}
	s = len;
	for (int i = 1; i <= n; i++) {
		arr[i] = kth(arr[i]);
		add(i, 1); // arr中i位置的数字，增加1个词频
	}
}

// 读写工具类，对应 Java 里的 StreamTokenizer
static char rbuf[1 << 16];
static int rptr = 0, rlen = 0;
static char rtoken[64];

static int readByte() {
	if (rptr >= rlen) {
		rlen = (int) fread(rbuf, 1, sizeof(rbuf), stdin);
		rptr = 0;
		if (rlen <= 0) {
			return -1;
		}
	}
	return rbuf[rptr++];
}

static const char *nextToken() {
	int c = readByte();
	while (c != -1 && c <= ' ') {
		c = readByte();
	}
	int len = 0;
	while (c != -1 && c > ' ' && len < 63) {
		rtoken[len++] = (char) c;
		c = readByte();
	}
	rtoken[len] = 0;
	return rtoken;
}

static int nextInt() {
	return atoi(nextToken());
}

#ifndef NO_MAIN
int main() {
	n = nextInt();
	m = nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = nextInt();
	}
	for (int i = 1; i <= m; i++) {
		ques[i][0] = nextInt();
		ques[i][1] = nextInt();
		ques[i][2] = nextInt();
		if (ques[i][0] != 3) {
			ques[i][3] = nextInt();
		}
	}
	prepare();
	for (int i = 1, op, x, y, z; i <= m; i++) {
		op = ques[i][0];
		x = ques[i][1];
		y = ques[i][2];
		if (op == 3) {
			update(x, y);
		} else {
			z = ques[i][3];
			if (op == 1) {
				printf("%d\n", small(x, y, kth(z)) + 1);
			} else if (op == 2) {
				printf("%d\n", number(x, y, z));
			} else if (op == 4) {
				printf("%d\n", pre(x, y, kth(z)));
			} else {
				printf("%d\n", post(x, y, kth(z)));
			}
		}
	}
	return 0;
}
#endif