// 月下毛景树，java版
// 一共有n个节点，节点编号从1到n，所有节点连成一棵树
// 给定n-1条边，边的编号从1到n-1，每条边给定初始边权
// 会进行若干次操作，每条操作的类型是如下4种类型中的一种
// 操作 Change x v  : 第x条边的边权改成v
// 操作 Cover x y v : x号点到y号点的路径上，所有边权改成v
// 操作 Add x y v   : x号点到y号点的路径上，所有边权增加v
// 操作 Max x y     : x号点到y号点的路径上，打印最大的边权
// 1 <= n <= 10^5
// 任何时候的边权 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4315
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt；max 与 std::max 冲突，改名为 maxv
// 2）Java 的 Kattio 换成 fread 手写的 ReaderWriter，接口一致
// 3）清空动作集中到 init()，main 与 tests.cpp 显式调用
// 4）递归版 dfs1 / dfs2 保留做对照，main 走手写栈的迭代版 dfs3 / dfs4（Java 版同样如此）
// 5）Java 里 edgeUpdate 的局部变量叫 down，和函数 down 重名；C++ 里改叫 downv，行为不变

#include <cstdio>
#include <algorithm>
#include <string>

const int MAXN = 100001;

int n;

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

// 线段树查询区间最大值
// 但是需要同时兼顾，区间增加、区间重置，这两种操作
// 那么就牵扯到两种操作相互影响的问题
// 因为区间重置操作会取消之前的区间增加操作
// 讲解110，线段树章节，题目5、题目6，重点讲了这种线段树
int maxv[MAXN << 2];
int addTag[MAXN << 2];
bool updateTag[MAXN << 2];
int change[MAXN << 2];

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
	maxv[i] = std::max(maxv[i << 1], maxv[i << 1 | 1]);
}

void addLazy(int i, int v) {
	maxv[i] += v;
	addTag[i] += v;
}

void updateLazy(int i, int v) {
	maxv[i] = v;
	addTag[i] = 0;
	updateTag[i] = true;
	change[i] = v;
}

void down(int i) {
	// 注意！重置的懒标记一定要在，增加的懒标记之前发送
	// 因为重置操作会取消掉之前所有的增加操作
	if (updateTag[i]) {
		updateLazy(i << 1, change[i]);
		updateLazy(i << 1 | 1, change[i]);
		updateTag[i] = false;
	}
	if (addTag[i] != 0) {
		addLazy(i << 1, addTag[i]);
		addLazy(i << 1 | 1, addTag[i]);
		addTag[i] = 0;
	}
}

// 区间重置
void update(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		updateLazy(i, jobv);
	} else {
		int mid = (l + r) >> 1;
		down(i);
		if (jobl <= mid) {
			update(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

// 区间增加
void add(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		addLazy(i, jobv);
	} else {
		int mid = (l + r) >> 1;
		down(i);
		if (jobl <= mid) {
			add(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

int query(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return maxv[i];
	}
	int mid = (l + r) >> 1;
	down(i);
	int ans = -2147483647 - 1;
	if (jobl <= mid) {
		ans = std::max(ans, query(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::max(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

void edgeUpdate(int ei, int val) {
	int x = arr[ei][0];
	int y = arr[ei][1];
	int downv = std::max(dfn[x], dfn[y]);
	update(downv, downv, val, 1, n, 1);
}

void pathUpdate(int x, int y, int v) {
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			update(dfn[top[y]], dfn[y], v, 1, n, 1);
			y = fa[top[y]];
		} else {
			update(dfn[top[x]], dfn[x], v, 1, n, 1);
			x = fa[top[x]];
		}
	}
	update(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), v, 1, n, 1);
}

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
	add(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), v, 1, n, 1);
}

int pathMax(int x, int y) {
	int ans = -2147483647 - 1;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = std::max(ans, query(dfn[top[y]], dfn[y], 1, n, 1));
			y = fa[top[y]];
		} else {
			ans = std::max(ans, query(dfn[top[x]], dfn[x], 1, n, 1));
			x = fa[top[x]];
		}
	}
	ans = std::max(ans, query(std::min(dfn[x], dfn[y]) + 1, std::max(dfn[x], dfn[y]), 1, n, 1));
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
	std::fill(maxv, maxv + lim, 0);
	std::fill(addTag, addTag + lim, 0);
	std::fill(updateTag, updateTag + lim, false);
	std::fill(change, change + lim, 0);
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
		arr[i][0] = io.nextInt();
		arr[i][1] = io.nextInt();
		arr[i][2] = io.nextInt();
	}
	prepare();
	std::string op = io.next();
	int x, y, v;
	while (op != "Stop") {
		if (op == "Change") {
			x = io.nextInt();
			v = io.nextInt();
			edgeUpdate(x, v);
		} else if (op == "Cover") {
			x = io.nextInt();
			y = io.nextInt();
			v = io.nextInt();
			pathUpdate(x, y, v);
		} else if (op == "Add") {
			x = io.nextInt();
			y = io.nextInt();
			v = io.nextInt();
			pathAdd(x, y, v);
		} else {
			x = io.nextInt();
			y = io.nextInt();
			io.writeInt(pathMax(x, y));
			io.writeByte('\n');
		}
		op = io.next();
	}
	io.flush();
	return 0;
}

#endif