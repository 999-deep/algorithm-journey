// 长链剖分优化动态规划模版题，java版
// 一共有n个节点，给定n-1条边，所有节点连成一棵树，规定1号节点是头
// 规定任何点到自己的距离为0
// 定义d(u, x)，以u为头的子树中，到u的距离为x的节点数
// 对于每个点u，想知道哪个尽量小的x，能取得最大的d(u, x)值
// 打印每个点的答案x
// 1 <= n <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/CF1009F
// 测试链接 : https://codeforces.com/problemset/problem/1009/F
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt
// 2）Java 的 StreamTokenizer 换成 fread 手写的 ReaderWriter
// 3）清空动作集中到 init()，main 与 tests.cpp 显式调用
// 4）dfs1 / dfs2 递归版保留做对照，main 走手写栈的迭代版 dfs3 / dfs4（Java 版同样如此，n = 10^6 递归必爆）
// 5）局部变量 e 和全局 e 同名、for 里又遮蔽了它，这是原版写法，C++ 里行为一致，保留

#include <cstdio>
#include <algorithm>

const int MAXN = 1000001;

int n;

// 链式前向星
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

// 长链剖分
int len[MAXN];
int son[MAXN];
int dfn[MAXN];
int cntd = 0;

// 动态规划
int dp[MAXN];

// 答案数组
int ansx[MAXN];

void setdp(int u, int i, int v) {
	dp[dfn[u] + i] = v;
}

int getdp(int u, int i) {
	return dp[dfn[u] + i];
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 递归版，C++可以通过，java会爆栈，迭代版是dfs3方法
void dfs1(int u, int fa) {
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa) {
			if (son[u] == 0 || len[son[u]] < len[v]) {
				son[u] = v;
			}
		}
	}
	len[u] = len[son[u]] + 1;
}

// 递归版，C++可以通过，java会爆栈，迭代版是dfs4方法
void dfs2(int u, int fa) {
	dfn[u] = ++cntd;
	setdp(u, 0, 1);
	ansx[u] = 0;
	if (son[u] == 0) {
		return;
	}
	dfs2(son[u], u);
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa && v != son[u]) {
			dfs2(v, u);
		}
	}
	// 注意一定要在合并其他儿子dp信息的过程中，去更新ansx
	// 千万不要，最后再遍历一遍u的dp信息，然后更新ansx
	// 因为任何for循环，都不能是长链的规模！
	// 如果for循环是长链的规模，那么u遍历下去，u的重儿子又遍历下去，长链上每个节点都遍历下去
	// 时间复杂度必然不再是O(n)，而是O(n^2)，长链剖分的优势就不存在了！
	// 所以长链信息会被u直接继承，绝对不要有任何与长链的长度等规模的循环出现！
	ansx[u] = ansx[son[u]] + 1;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa && v != son[u]) {
			for (int i = 1; i <= len[v]; i++) {
				setdp(u, i, getdp(u, i) + getdp(v, i - 1));
				if (getdp(u, i) > getdp(u, ansx[u]) || (getdp(u, i) == getdp(u, ansx[u]) && i < ansx[u])) {
					ansx[u] = i;
				}
			}
		}
	}
	// 如果u的某个距离，获得的最大节点数为1
	// 那么u答案就是0距离，因为u到u自己的距离是0，也有1个节点了
	// 根据题目要求，返回尽量小的距离
	if (getdp(u, ansx[u]) == 1) {
		ansx[u] = 0;
	}
}

// 手写栈
int ufe[MAXN][3];

int stacksize, u, f, e;

void push(int a, int b, int c) {
	ufe[stacksize][0] = a;
	ufe[stacksize][1] = b;
	ufe[stacksize][2] = c;
	stacksize++;
}

void pop() {
	--stacksize;
	u = ufe[stacksize][0];
	f = ufe[stacksize][1];
	e = ufe[stacksize][2];
}

// dfs1的迭代版
void dfs3() {
	stacksize = 0;
	push(1, 0, -1);
	int v;
	while (stacksize > 0) {
		pop();
		if (e == -1) {
			e = head[u];
		} else {
			e = nxt[e];
		}
		if (e != 0) {
			push(u, f, e);
			v = to[e];
			if (v != f) {
				push(v, u, -1);
			}
		} else {
			for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
				v = to[ei];
				if (v != f) {
					if (son[u] == 0 || len[son[u]] < len[v]) {
						son[u] = v;
					}
				}
			}
			len[u] = len[son[u]] + 1;
		}
	}
}

// dfs2的迭代版
void dfs4() {
	stacksize = 0;
	push(1, 0, -1);
	int v;
	while (stacksize > 0) {
		pop();
		if (e == -1) {
			dfn[u] = ++cntd;
			setdp(u, 0, 1);
			ansx[u] = 0;
			if (son[u] == 0) {
				continue;
			}
			push(u, f, -2);
			push(son[u], u, -1);
			continue;
		} else if (e == -2) {
			e = head[u];
		} else {
			e = nxt[e];
		}
		if (e != 0) {
			push(u, f, e);
			v = to[e];
			if (v != f && v != son[u]) {
				push(v, u, -1);
			}
		} else {
			ansx[u] = ansx[son[u]] + 1;
			for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
				v = to[ei];
				if (v != f && v != son[u]) {
					for (int i = 1; i <= len[v]; i++) {
						setdp(u, i, getdp(u, i) + getdp(v, i - 1));
						if (getdp(u, i) > getdp(u, ansx[u]) || (getdp(u, i) == getdp(u, ansx[u]) && i < ansx[u])) {
							ansx[u] = i;
						}
					}
				}
			}
			if (getdp(u, ansx[u]) == 1) {
				ansx[u] = 0;
			}
		}
	}
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	stacksize = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(len, len + n + 2, 0);
	std::fill(dfn, dfn + n + 2, 0);
	std::fill(dp, dp + n + 2, 0);
	std::fill(ansx, ansx + n + 2, 0);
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
	init();
	for (int i = 1, x, y; i < n; i++) {
		x = io.nextInt();
		y = io.nextInt();
		addEdge(x, y);
		addEdge(y, x);
	}
	dfs3();
	dfs4();
	for (int i = 1; i <= n; i++) {
		io.writeInt(ansx[i]);
		io.writeByte('\n');
	}
	io.flush();
	return 0;
}

#endif