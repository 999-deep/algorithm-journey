// 动态排名，java版
// 给定一个长度为n的数组arr，下标1~n，每条操作都是如下2种类型中的一种，一共进行m次操作
// 操作 Q x y z : 查询arr[x..y]中排第z名的数字
// 操作 C x y   : arr中x位置的数字改成y
// 1 <= n、m <= 10^5
// 数组中的值永远在[0, 10^9]范围内
// 测试链接 : https://www.luogu.com.cn/problem/P2617
//
// C++17 移植说明：
// 1. 树状数组（下标=arr 的位置）套权值线段树（下标=离散化后的数字排名），
//    和题目4（P3380）是同一套骨架，只是少了排名/前驱/后继，只保留"第k小"。
// 2. left/right 改名 ls/rs，避开 std::left / std::right 的同名冲突。
// 3. 输入里的 Q / C 是字母，Java 用 Kattio.nextToken().equals("Q") 判断，
//    C++ 版用 nextToken() 取到 token 后看首字符。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

const int MAXN = 100001;
const int MAXT = MAXN * 130;
int n, m, s;
int arr[MAXN];
int ques[MAXN][4];

// 离散化用
int sorted[MAXN * 2];

// 树状数组套权值线段树
int root[MAXN];
int sum[MAXT];
int ls[MAXT];
int rs[MAXT];
int cntt = 0;

// 查询时用到的两组根节点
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

void add(int i, int cnt) {
	for (int j = i; j <= n; j += lowbit(j)) {
		root[j] = innerAdd(arr[i], cnt, 1, s, root[j]);
	}
}

void update(int i, int v) {
	add(i, -1);
	arr[i] = kth(v);
	add(i, 1);
}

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

void prepare() {
	s = 0;
	for (int i = 1; i <= n; i++) {
		sorted[++s] = arr[i];
	}
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 2) {
			// 操作C，即修改操作，新值也要参与离散化
			sorted[++s] = ques[i][2];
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
		add(i, 1);
	}
}

// 读写工具类，对应 Java 里的 Kattio（fread 版）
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
		ques[i][0] = nextToken()[0] == 'Q' ? 1 : 2;
		ques[i][1] = nextInt();
		ques[i][2] = nextInt();
		if (ques[i][0] == 1) {
			ques[i][3] = nextInt();
		}
	}
	prepare();
	for (int i = 1, op, x, y, z; i <= m; i++) {
		op = ques[i][0];
		x = ques[i][1];
		y = ques[i][2];
		if (op == 1) {
			z = ques[i][3];
			printf("%d\n", number(x, y, z));
		} else {
			update(x, y);
		}
	}
	return 0;
}
#endif