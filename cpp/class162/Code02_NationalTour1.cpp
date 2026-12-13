// 国家集训队旅游，java版
// 一共有n个节点，节点编号从0到n-1，所有节点连成一棵树
// 给定n-1条边，边的编号从1到n-1，每条边给定初始边权
// 一共有m条操作，每条操作的类型是如下5种类型中的一种
// 操作 C x y   : 第x条边的边权改成y
// 操作 N x y   : x号点到y号点的路径上，所有边权变成相反数
// 操作 SUM x y : x号点到y号点的路径上，查询所有边权的累加和
// 操作 MAX x y : x号点到y号点的路径上，查询所有边权的最大值
// 操作 MIN x y : x号点到y号点的路径上，查询所有边权的最小值
// 1 <= n、m <= 2 * 10^5
// -1000 <= 任何时候的边权 <= +1000
// 测试链接 : https://www.luogu.com.cn/problem/P1505
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt；sum / max / min 与 std:: 同名且会被 using 引入，
//    改名为 sumv / maxv / minv，含义不变（否则 max(a,b) 会被全局数组名遮蔽，编译不过）
// 2）Java 的 Kattio 换成 fread 手写的 ReaderWriter，接口一致
// 3）清空动作集中到 init()，main 与 tests.cpp 显式调用
// 4）递归版 dfs1 / dfs2 保留做对照，main 走手写栈的迭代版 dfs3 / dfs4（Java 版同样如此）

#include <cstdio>
#include <algorithm>
#include <string>

const int MAXN = 200001;

int n, m;

// arr[i][0] : 第i条边的其中一点
// arr[i][1] : 第i条边的另外一点
// arr[i][2] : 第i条边的初始边权
int arr[MAXN][3];

// 链式前向星
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

// 重链剖分
int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int cntd = 0;

// 线段树
int sumv[MAXN << 2];
int maxv[MAXN << 2];
int minv[MAXN << 2];
bool negativeTag[MAXN << 2];

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 递归版，做对照用
void dfs1(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

// 递归版，做对照用
void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
	if (son[u] == 0) {
		return;
	}
	dfs2(son[u], t);
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

// 手写栈
int fse[MAXN][3];

int stacksize, first, second, edge;

void push(int fir, int sec, int edg) {
	fse[stacksize][0] = fir;
	fse[stacksize][1] = sec;
	fse[stacksize][2] = edg;
	stacksize++;
}

void pop() {
	--stacksize;
	first = fse[stacksize][0];
	second = fse[stacksize][1];
	edge = fse[stacksize][2];
}

// dfs1的迭代版
void dfs3() {
	stacksize = 0;
	push(1, 0, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) {
			fa[first] = second;
			dep[first] = dep[second] + 1;
			siz[first] = 1;
			edge = head[first];
		} else {
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(first, second, edge);
			if (to[edge] != second) {
				push(to[edge], first, -1);
			}
		} else {
			for (int e = head[first], v; e > 0; e = nxt[e]) {
				v = to[e];
				if (v != second) {
					siz[first] += siz[v];
					if (son[first] == 0 || siz[son[first]] < siz[v]) {
						son[first] = v;
					}
				}
			}
		}
	}
}

// dfs2的迭代版
void dfs4() {
	stacksize = 0;
	push(1, 1, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) {
			top[first] = second;
			dfn[first] = ++cntd;
			if (son[first] == 0) {
				continue;
			}
			push(first, second, -2);
			push(son[first], second, -1);
			continue;
		} else if (edge == -2) {
			edge = head[first];
		} else {
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(first, second, edge);
			if (to[edge] != fa[first] && to[edge] != son[first]) {
				push(to[edge], to[edge], -1);
			}
		}
	}
}

void up(int i) {
	int l = i << 1, r = i << 1 | 1;
	sumv[i] = sumv[l] + sumv[r];
	maxv[i] = std::max(maxv[l], maxv[r]);
	minv[i] = std::min(minv[l], minv[r]);
}

void lazy(int i) {
	sumv[i] = -sumv[i];
	int tmp = maxv[i];
	maxv[i] = -minv[i];
	minv[i] = -tmp;
	negativeTag[i] = !negativeTag[i];
}

void down(int i) {
	if (negativeTag[i]) {
		lazy(i << 1);
		lazy(i << 1 | 1);
		negativeTag[i] = false;
	}
}

void update(int jobi, int jobv, int l, int r, int i) {
	if (l == r) {
		sumv[i] = maxv[i] = minv[i] = jobv;
	} else {
		down(i);
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			update(jobi, jobv, l, mid, i << 1);
		} else {
			update(jobi, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

void negative(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i);
	} else {
		down(i);
		int mid = (l + r) / 2;
		if (jobl <= mid) {
			negative(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			negative(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

int querySum(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return sumv[i];
	}
	down(i);
	int mid = (l + r) / 2;
	int ans = 0;
	if (jobl <= mid) {
		ans += querySum(jobl, jobr, l, mid, i << 1);
	}
	if (jobr > mid) {
		ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
	}
	return ans;
}

int queryMax(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return maxv[i];
	}
	down(i);
	int mid = (l + r) / 2;
	int ans = -2147483647 - 1;
	if (jobl <= mid) {
		ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

int queryMin(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return minv[i];
	}
	down(i);
	int mid = (l + r) / 2;
	int ans = 2147483647;
	if (jobl <= mid) {
		ans = std::min(ans, queryMin(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::min(ans, queryMin(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

void edgeUpdate(int ei, int val) {
	int x = arr[ei][0];
	int y = arr[ei][1];
	int downv = std::max(dfn[x], dfn[y]);
	update(downv, val, 1, n, 1);
}

void pathNegative(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			negative(dfn[top[y]], dfn[y], 1, n, 1);
			y = fa[top[y]];
		} else {
			negative(dfn[top[x]], dfn[x], 1, n, 1);
			x = fa[top[x]];
		}
	}
	negative(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1);
}

int pathSum(int x, int y) {
	int ans = 0;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans += querySum(dfn[top[y]], dfn[y], 1, n, 1);
			y = fa[top[y]];
		} else {
			ans += querySum(dfn[top[x]], dfn[x], 1, n, 1);
			x = fa[top[x]];
		}
	}
	ans += querySum(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1);
	return ans;
}

int pathMax(int x, int y) {
	int ans = -2147483647 - 1;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = std::max(ans, queryMax(dfn[top[y]], dfn[y], 1, n, 1));
			y = fa[top[y]];
		} else {
			ans = std::max(ans, queryMax(dfn[top[x]], dfn[x], 1, n, 1));
			x = fa[top[x]];
		}
	}
	ans = std::max(ans, queryMax(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1));
	return ans;
}

int pathMin(int x, int y) {
	int ans = 2147483647;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = std::min(ans, queryMin(dfn[top[y]], dfn[y], 1, n, 1));
			y = fa[top[y]];
		} else {
			ans = std::min(ans, queryMin(dfn[top[x]], dfn[x], 1, n, 1));
			x = fa[top[x]];
		}
	}
	ans = std::min(ans, queryMin(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1));
	return ans;
}

void prepare() {
	for (int i = 1; i < n; i++) {
		addEdge(arr[i][0], arr[i][1]);
		addEdge(arr[i][1], arr[i][0]);
	}
	dfs3();
	dfs4();
	for (int i = 1; i < n; i++) {
		edgeUpdate(i, arr[i][2]);
	}
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	stacksize = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(top, top + n + 2, 0);
	std::fill(dfn, dfn + n + 2, 0);
	int lim = (n + 2) << 2;
	if (lim > (MAXN << 2)) {
		lim = MAXN << 2;
	}
	std::fill(sumv, sumv + lim, 0);
	std::fill(maxv, maxv + lim, 0);
	std::fill(minv, minv + lim, 0);
	std::fill(negativeTag, negativeTag + lim, false);
}

// 读写工具类
struct ReaderWriter {

	static const int BUFFER_SIZE = 1 << 16;

	char inBuf[BUFFER_SIZE];
	int bId, bSize;

	char outBuf[BUFFER_SIZE];
	int oId;

	ReaderWriter() : bId(0), bSize(0), oId(0) {
	}

	int read() {
		if (bId == bSize) {
			bSize = (int) std::fread(inBuf, 1, BUFFER_SIZE, stdin);
			bId = 0;
			if (bSize <= 0) {
				return -1;
			}
		}
		return (unsigned char) inBuf[bId++];
	}

	int nextInt() {
		int s = 0;
		int c = read();
		while (c <= ' ') {
			if (c == -1) {
				return -1;
			}
			c = read();
		}
		bool neg = (c == '-');
		if (neg) {
			c = read();
		}
		while (c >= '0' && c <= '9') {
			s = s * 10 + (c - '0');
			c = read();
		}
		return neg ? -s : s;
	}

	long long nextLong() {
		long long s = 0;
		int c = read();
		while (c <= ' ') {
			if (c == -1) {
				return -1;
			}
			c = read();
		}
		bool neg = (c == '-');
		if (neg) {
			c = read();
		}
		while (c >= '0' && c <= '9') {
			s = s * 10 + (c - '0');
			c = read();
		}
		return neg ? -s : s;
	}

	std::string next() {
		std::string s;
		int c = read();
		while (c <= ' ') {
			if (c == -1) {
				return s;
			}
			c = read();
		}
		while (c > ' ') {
			s.push_back((char) c);
			c = read();
		}
		return s;
	}

	void writeByte(char b) {
		if (oId == BUFFER_SIZE) {
			flush();
		}
		outBuf[oId++] = b;
	}

	void write(const char* s) {
		for (int i = 0; s[i] != '\0'; i++) {
			writeByte(s[i]);
		}
	}

	void writeInt(long long x) {
		if (x == 0) {
			writeByte('0');
			return;
		}
		if (x < 0) {
			writeByte('-');
			x = -x;
		}
		int len = 0;
		char tmp[24];
		while (x > 0) {
			tmp[len++] = (char) ((x % 10) + '0');
			x /= 10;
		}
		while (len-- > 0) {
			writeByte(tmp[len]);
		}
	}

	void flush() {
		if (oId > 0) {
			std::fwrite(outBuf, 1, oId, stdout);
			oId = 0;
		}
	}
};

#ifndef NO_MAIN

int main() {
	ReaderWriter io;
	n = io.nextInt();
	init();
	for (int i = 1; i < n; i++) {
		arr[i][0] = io.nextInt() + 1;
		arr[i][1] = io.nextInt() + 1;
		arr[i][2] = io.nextInt();
	}
	prepare();
	m = io.nextInt();
	std::string op;
	for (int i = 1, x, y; i <= m; i++) {
		op = io.next();
		if (op == "C") {
			x = io.nextInt();
			y = io.nextInt();
			edgeUpdate(x, y);
		} else {
			x = io.nextInt() + 1;
			y = io.nextInt() + 1;
			if (op == "N") {
				pathNegative(x, y);
			} else if (op == "SUM") {
				io.writeInt(pathSum(x, y));
				io.writeByte('\n');
			} else if (op == "MAX") {
				io.writeInt(pathMax(x, y));
				io.writeByte('\n');
			} else {
				io.writeInt(pathMin(x, y));
				io.writeByte('\n');
			}
		}
	}
	io.flush();
	return 0;
}

#endif