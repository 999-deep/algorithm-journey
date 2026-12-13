// 树上k级祖先，java版
// 一共有n个节点，编号1~n，给定一个长度为n的数组arr，表示依赖关系
// 如果arr[i] = j，表示i号节点的父节点是j，如果arr[i] == 0，表示i号节点是树头
// 一共有m条查询，每条查询 x k : 打印x往上走k步的祖先节点编号
// 题目要求预处理的时间复杂度O(n * log n)，处理每条查询的时间复杂度O(1)
// 题目要求强制在线，必须按顺序处理每条查询，如何得到每条查询的入参，请打开测试链接查看
// 1 <= n <= 5 * 10^5
// 1 <= m <= 5 * 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P5903
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt；up / down 和函数 setUp / getUp 只差大小写太容易看错，
//    改名为 upArr / downArr，含义不变
// 2）Java 没有无符号整数，get() 用 long 加 0xffffffffL 掩码模拟 32 位无符号数；
//    C++ 直接用 unsigned int，左移溢出按 2^32 取模、右移是逻辑右移，两种写法结果逐位相同
// 3）Java 的 StreamTokenizer 换成 fread 手写的 ReaderWriter（seed 可能到 4e9，用 nextLong 读再强转）
// 4）清空动作集中到 init()，main 与 tests.cpp 显式调用
// 5）递归版 dfs1 / dfs2 保留做对照，main 走手写栈的迭代版 dfs3 / dfs4（Java 版同样如此）

#include <cstdio>
#include <algorithm>

const int MAXN = 500001;
const int MAXP = 20;

int n, m;
unsigned int s;
int root;

// 链式前向星，注意是有向图，所以边的数量不需要增倍
int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cntg = 0;

// 倍增表 + 长链剖分
int stjump[MAXN][MAXP];
int dep[MAXN];
int len[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int cntd = 0;

// 查询答案需要
int high[MAXN];
int upArr[MAXN];
int downArr[MAXN];

// 题目规定如何得到输入数据的函数
unsigned int get(unsigned int x) {
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	return s = x;
}

void setUp(int u, int i, int v) {
	upArr[dfn[u] + i] = v;
}

int getUp(int u, int i) {
	return upArr[dfn[u] + i];
}

void setDown(int u, int i, int v) {
	downArr[dfn[u] + i] = v;
}

int getDown(int u, int i) {
	return downArr[dfn[u] + i];
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 递归版，做对照用
void dfs1(int u, int f) {
	stjump[u][0] = f;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	dep[u] = dep[f] + 1;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			if (son[u] == 0 || len[son[u]] < len[v]) {
				son[u] = v;
			}
		}
	}
	len[u] = len[son[u]] + 1;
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
		if (v != stjump[u][0] && v != son[u]) {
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
	push(root, 0, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) {
			stjump[first][0] = second;
			for (int p = 1; p < MAXP; p++) {
				stjump[first][p] = stjump[stjump[first][p - 1]][p - 1];
			}
			dep[first] = dep[second] + 1;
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
					if (son[first] == 0 || len[son[first]] < len[v]) {
						son[first] = v;
					}
				}
			}
			len[first] = len[son[first]] + 1;
		}
	}
}

// dfs2的迭代版
void dfs4() {
	stacksize = 0;
	push(root, root, -1);
	while (stacksize > 0) {
		pop();
		// edge == -1，表示第一次来到当前节点，并且先处理重儿子
		if (edge == -1) {
			top[first] = second;
			dfn[first] = ++cntd;
			if (son[first] == 0) {
				continue;
			}
			push(first, second, -2);
			push(son[first], second, -1);
			continue;
			// edge == -2，表示处理完当前节点的重儿子，回到了当前节点
		} else if (edge == -2) {
			edge = head[first];
			// edge >= 0, 继续处理其他的边
		} else {
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(first, second, edge);
			if (to[edge] != stjump[first][0] && to[edge] != son[first]) {
				push(to[edge], to[edge], -1);
			}
		}
	}
}

void prepare() {
	dfs3();
	dfs4();
	high[0] = -1;
	for (int i = 1; i <= n; i++) {
		high[i] = high[i / 2] + 1;
	}
	for (int u = 1; u <= n; u++) {
		if (top[u] == u) {
			for (int i = 0, a = u, b = u; i < len[u]; i++, a = stjump[a][0], b = son[b]) {
				setUp(u, i, a);
				setDown(u, i, b);
			}
		}
	}
}

int query(int x, int k) {
	if (k == 0) {
		return x;
	}
	if (k == (1 << high[k])) {
		return stjump[x][high[k]];
	}
	x = stjump[x][high[k]];
	k -= 1 << high[k];
	k -= dep[x] - dep[top[x]];
	x = top[x];
	return (k >= 0) ? getUp(x, k) : getDown(x, -k);
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	stacksize = 0;
	root = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(top, top + n + 2, 0);
	std::fill(dfn, dfn + n + 2, 0);
	std::fill(len, len + n + 2, 0);
	std::fill(upArr, upArr + n + 2, 0);
	std::fill(downArr, downArr + n + 2, 0);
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

	void writeByte(char b) {
		if (oId == BUFFER_SIZE) {
			flush();
		}
		outBuf[oId++] = b;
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
	s = (unsigned int) io.nextLong();
	init();
	for (int i = 1, father; i <= n; i++) {
		father = io.nextInt();
		if (father == 0) {
			root = i;
		} else {
			addEdge(father, i);
		}
	}
	prepare();
	long long ans = 0;
	for (int i = 1, x, k, lastAns = 0; i <= m; i++) {
		x = (int) ((get(s) ^ (unsigned int) lastAns) % (unsigned int) n + 1);
		k = (int) ((get(s) ^ (unsigned int) lastAns) % (unsigned int) dep[x]);
		lastAns = query(x, k);
		ans ^= (long long) i * lastAns;
	}
	io.writeInt(ans);
	io.writeByte('\n');
	io.flush();
	return 0;
}

#endif