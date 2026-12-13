// 网络管理，java版
// 一共有n个点，编号1~n，每个点给定点权，给定n-1条边，所有点连成一棵树
// 实现如下类型的操作，操作一共发生m次
// 操作 0 x y : x号点的点权变成y
// 操作 k x y : 保证k > 0，点x到点y的路径上，打印第k大的值
//              如果路径上不够k个点，打印"invalid request!"
// 1 <= n、m <= 8 * 10^4
// 点权 <= 10^8
// 测试链接 : https://www.luogu.com.cn/problem/P4175
//
// C++17 移植说明：
// 1. 树链剖分化成 dfn 序后，"x 到 y 路径上点权的第 k 大"变成四个树状数组前缀的差：
//    dfn[x] + dfn[y] - dfn[lca] - dfn[father(lca)]，每个树状数组节点挂一棵权值线段树。
// 2. 点权修改不用真的做树上差分，改成：add(dfn[i], 老值, -1)、add(dfn[i]+siz[i], 老值, +1)，
//    再对新值做相反的两笔，这样单点子树区间 [dfn[i], dfn[i]+siz[i]-1] 整体生效。
// 3. left/right/next/size 改名 ls/rs/nxt/siz（std 里有同名符号）。
// 4. 老师给了 dfs1 递归版和 dfs2 迭代版两份：Java 递归版会爆栈，C++ 递归版不会；
//    这里两份都保留，prepare() 用的是迭代版 dfs2，和 Java 版一致。

#include <cstdio>
#include <cstdlib>
#include <climits>
#include <algorithm>

const int MAXN = 80001;
// 原视频 Java 版是 MAXN * 100，这里放大到 MAXN * 200：
// innerQuery 里 down() 会新建节点，所以查询也消耗节点池，实测满数据要用约 1.23 * 10^7 个
// （MAXN * 110 = 8.8 * 10^6 不够），放大后约 1.6 * 10^7 个，内存约 192 MB
const int MAXT = MAXN * 200;
const int MAXP = 18;
int n, m, s;
int arr[MAXN];
int ques[MAXN][3];

// 离散化用
int sorted[MAXN << 1];

// 链式前向星需要
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

// 外层的树状数组
int root[MAXN];
int ls[MAXT];
int rs[MAXT];
int sum[MAXT];
int cntt = 0;

// 树上倍增需要
int deep[MAXN];
int siz[MAXN];
int dfn[MAXN];
int stjump[MAXN][MAXP];
int cntd = 0;

int addTree[MAXN];
int minusTree[MAXN];
int cntadd;
int cntminus;

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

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

// dfs1是递归版，java版本提交会爆栈，C++版本不会爆栈
void dfs1(int u, int fa) {
	deep[u] = deep[fa] + 1;
	siz[u] = 1;
	dfn[u] = ++cntd;
	stjump[u][0] = fa;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		if (to[e] != fa) {
			dfs1(to[e], u);
		}
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		if (to[e] != fa) {
			siz[u] += siz[to[e]];
		}
	}
}

// dfs迭代版，都可以通过
// 讲解118，详解了从递归版改迭代版
int ufe[MAXN][3];
int stackSize, u, f, e;

void push(int u, int f, int e) {
	ufe[stackSize][0] = u;
	ufe[stackSize][1] = f;
	ufe[stackSize][2] = e;
	stackSize++;
}

void pop() {
	--stackSize;
	u = ufe[stackSize][0];
	f = ufe[stackSize][1];
	e = ufe[stackSize][2];
}

// dfs1的迭代版
void dfs2() {
	stackSize = 0;
	push(1, 0, -1);
	while (stackSize > 0) {
		pop();
		if (e == -1) {
			deep[u] = deep[f] + 1;
			siz[u] = 1;
			dfn[u] = ++cntd;
			stjump[u][0] = f;
			for (int p = 1; p < MAXP; p++) {
				stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
			}
			e = head[u];
		} else {
			e = nxt[e];
		}
		if (e != 0) {
			push(u, f, e);
			if (to[e] != f) {
				push(to[e], u, -1);
			}
		} else {
			for (int e = head[u]; e > 0; e = nxt[e]) {
				if (to[e] != f) {
					siz[u] += siz[to[e]];
				}
			}
		}
	}
}

int lca(int a, int b) {
	if (deep[a] < deep[b]) {
		int tmp = a;
		a = b;
		b = tmp;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (deep[stjump[a][p]] >= deep[b]) {
			a = stjump[a][p];
		}
	}
	if (a == b) {
		return a;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (stjump[a][p] != stjump[b][p]) {
			a = stjump[a][p];
			b = stjump[b][p];
		}
	}
	return stjump[a][0];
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

// i是dfn序号，val这是值，增加cnt的计数
void add(int i, int val, int cnt) {
	for (; i <= n; i += lowbit(i)) {
		root[i] = innerAdd(val, cnt, 1, s, root[i]);
	}
}

void update(int i, int v) {
	add(dfn[i], arr[i], -1);
	add(dfn[i] + siz[i], arr[i], 1);
	arr[i] = kth(v);
	add(dfn[i], arr[i], 1);
	add(dfn[i] + siz[i], arr[i], -1);
}

int query(int x, int y, int k) {
	int xylca = lca(x, y);
	int lcafa = stjump[xylca][0];
	int num = deep[x] + deep[y] - deep[xylca] - deep[lcafa];
	if (num < k) {
		return -1;
	}
	cntadd = cntminus = 0;
	for (int i = dfn[x]; i > 0; i -= lowbit(i)) {
		addTree[++cntadd] = root[i];
	}
	for (int i = dfn[y]; i > 0; i -= lowbit(i)) {
		addTree[++cntadd] = root[i];
	}
	for (int i = dfn[xylca]; i > 0; i -= lowbit(i)) {
		minusTree[++cntminus] = root[i];
	}
	for (int i = dfn[lcafa]; i > 0; i -= lowbit(i)) {
		minusTree[++cntminus] = root[i];
	}
	return sorted[innerQuery(num - k + 1, 1, s)];
}

void prepare() {
	s = 0;
	for (int i = 1; i <= n; i++) {
		sorted[++s] = arr[i];
	}
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 0) {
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
	}
	dfs2();
	for (int i = 1; i <= n; i++) {
		add(dfn[i], arr[i], 1);
		add(dfn[i] + siz[i], arr[i], -1);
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
	for (int i = 1, u0, v0; i < n; i++) {
		u0 = nextInt();
		v0 = nextInt();
		addEdge(u0, v0);
		addEdge(v0, u0);
	}
	for (int i = 1; i <= m; i++) {
		ques[i][0] = nextInt();
		ques[i][1] = nextInt();
		ques[i][2] = nextInt();
	}
	prepare();
	for (int i = 1, k, x, y; i <= m; i++) {
		k = ques[i][0];
		x = ques[i][1];
		y = ques[i][2];
		if (k == 0) {
			update(x, y);
		} else {
			int ans = query(x, y, k);
			if (ans == -1) {
				printf("invalid request!\n");
			} else {
				printf("%d\n", ans);
			}
		}
	}
	return 0;
}
#endif