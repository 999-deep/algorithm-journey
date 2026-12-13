// 边权转化为点权的模版题，java版
// 一共有n个节点，给定n-1条边，节点连成一棵树，初始时所有边的权值为0
// 一共有m条操作，每条操作是如下2种类型中的一种
// 操作 P x y : x到y的路径上，每条边的权值增加1
// 操作 Q x y : x和y保证是直接连接的，查询他们之间的边权
// 1 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3038
//
// C++ 移植说明：
// 1）next 与 std::next 同名，按规范改名为 nxt，含义不变
// 2）Java 的 Kattio（BufferedReader + StringTokenizer）换成 fread 手写的 ReaderWriter，接口一致
// 3）清空动作集中到 init()，main 与 tests.cpp 显式调用；Java 每次重新 new 静态数组所以不用清
// 4）递归版 dfs1 / dfs2 原样保留做对照，main 走的是手写栈的迭代版 dfs3 / dfs4（Java 版同样如此）

#include <cstdio>
#include <algorithm>
#include <string>

const int MAXN = 100001;

int n, m;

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
int sum[MAXN << 2];
int addTag[MAXN << 2];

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
	sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void lazy(int i, int v, int len) {
	sum[i] += v * len;
	addTag[i] += v;
}

void down(int i, int ln, int rn) {
	if (addTag[i] != 0) {
		lazy(i << 1, addTag[i], ln);
		lazy(i << 1 | 1, addTag[i], rn);
		addTag[i] = 0;
	}
}

// 范围增加
void add(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i, jobv, r - l + 1);
	} else {
		int mid = (l + r) / 2;
		down(i, mid - l + 1, r - mid);
		if (jobl <= mid) {
			add(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

// 单点查询
int query(int jobi, int l, int r, int i) {
	if (l == r) {
		return sum[i];
	}
	int mid = (l + r) / 2;
	down(i, mid - l + 1, r - mid);
	if (jobi <= mid) {
		return query(jobi, l, mid, i << 1);
	} else {
		return query(jobi, mid + 1, r, i << 1 | 1);
	}
}

// x到y的路径上，每条边的边权变成下方点的点权
// 每条边的边权增加v，就是若干点的点权增加v
// 但是要注意！x和y的最低公共祖先，不能增加点权！
void pathAdd(int x, int y, int v) {
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			add(dfn[top[y]], dfn[y], v, 1, n, 1);
			y = fa[top[y]];
		} else {
			add(dfn[top[x]], dfn[x], v, 1, n, 1);
			x = fa[top[x]];
		}
	}
	// x和y的最低公共祖先，点权不增加！
	add(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), v, 1, n, 1);
}

// 返回x和y之间这条边的边权
int edgeQuery(int x, int y) {
	int downv = std::max(dfn[x], dfn[y]);
	return query(downv, 1, n, 1);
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
	std::fill(sum, sum + lim, 0);
	std::fill(addTag, addTag + lim, 0);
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

	// 读一个字符串，等价于 Kattio 的 next()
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
	m = io.nextInt();
	init();
	for (int i = 1, u, v; i < n; i++) {
		u = io.nextInt();
		v = io.nextInt();
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs3();
	dfs4();
	std::string op;
	for (int i = 1, x, y; i <= m; i++) {
		op = io.next();
		x = io.nextInt();
		y = io.nextInt();
		if (op == "P") {
			pathAdd(x, y, 1);
		} else {
			io.writeInt(edgeQuery(x, y));
			io.writeByte('\n');
		}
	}
	io.flush();
	return 0;
}

#endif
