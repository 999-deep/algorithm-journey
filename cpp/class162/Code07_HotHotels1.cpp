// 火热旅馆，java版
// 一共有n个节点，给定n-1条边，所有节点连成一棵树
// 三个点构成一个点组(a, b, c)，打乱顺序认为是同一个点组
// 求树上有多少点组，内部任意两个节点之间的距离是一样的
// 1 <= n <= 10^5
// 答案一定在long类型范围内
// 测试链接 : https://www.luogu.com.cn/problem/P5904
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt
// 2）Java 的 StreamTokenizer 换成 fread 手写的 ReaderWriter
// 3）清空动作集中到 init()，main 与 tests.cpp 显式调用
// 4）dfs1 的形参叫 f，和全局数组 f 同名（Java 里是字段和形参，互不干扰），
//    C++ 里形参会遮蔽数组名，dfs1 内部不用数组 f，所以行为一致，原样保留
// 5）原版只有递归版（注释里写了「不改迭代版也能通过」），这里也只保留递归版

#include <cstdio>
#include <algorithm>

const int MAXN = 100001;

int n;

// 链式前向星
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

// 长链剖分
int fa[MAXN];
int son[MAXN];
int len[MAXN];
int cntd = 0;

// 动态规划
int fid[MAXN];         // 每个点在动态规划表f中的开始位置，就是dfn序
int gid[MAXN];         // 每个点在动态规划表g中的开始位置，课上讲的设计
long long f[MAXN];     // 动态规划表f，f[父][i]依赖f[子][i-1]
long long g[MAXN << 1]; // 动态规划表g，g[父][i]依赖g[子][i+1]
long long ans = 0;     // 答案

void setf(int u, int i, long long v) {
	f[fid[u] + i] = v;
}

long long getf(int u, int i) {
	return f[fid[u] + i];
}

void setg(int u, int i, long long v) {
	g[gid[u] + i] = v;
}

long long getg(int u, int i) {
	return g[gid[u] + i];
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int f) {
	fa[u] = f;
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

// 给每个节点分配fid和gid
void dfs2(int u, int top) {
	fid[u] = cntd++;
	if (son[u] == 0) {
		gid[u] = fid[top] * 2;
		return;
	}
	dfs2(son[u], top);
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != son[u] && v != fa[u]) {
			dfs2(v, v);
		}
	}
	gid[u] = gid[son[u]] + 1;
}

// 计算每个节点的f信息和g信息，同时统计答案
void dfs3(int u) {
	setf(u, 0, 1);
	if (son[u] == 0) {
		return;
	}
	dfs3(son[u]);
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != son[u] && v != fa[u]) {
			dfs3(v);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != son[u] && v != fa[u]) {
			// 情况2，u树上，选择三个点，u没被选中，但跨u选点
			for (int i = 0; i <= len[v]; i++) {
				// 情况2的分支一，之前遍历的子树里选两个点，当前子树里选一个点
				if (i < len[u] && i - 1 >= 0) {
					ans += getg(u, i) * getf(v, i - 1);
				}
				// 情况2的分支二，之前遍历的子树里选一个点，当前子树里选两个点
				if (i > 0 && i + 1 < len[v]) {
					ans += getf(u, i) * getg(v, i + 1);
				}
			}
			for (int i = 0; i <= len[v]; i++) {
				if (i + 1 < len[v]) {
					setg(u, i, getg(u, i) + getg(v, i + 1));
				}
				if (i - 1 >= 0) {
					setg(u, i, getg(u, i) + getf(u, i) * getf(v, i - 1));
				}
			}
			for (int i = 0; i <= len[v]; i++) {
				if (i - 1 >= 0) {
					setf(u, i, getf(u, i) + getf(v, i - 1));
				}
			}
		}
	}
	// 情况1，u树上，选择三个点，u被选中
	ans += getg(u, 0);
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	ans = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(len, len + n + 2, 0);
	std::fill(fa, fa + n + 2, 0);
	std::fill(fid, fid + n + 2, 0);
	std::fill(gid, gid + n + 2, 0);
	std::fill(f, f + n + 2, 0);
	int lim = (n + 2) * 2;
	if (lim > (MAXN << 1)) {
		lim = MAXN << 1;
	}
	std::fill(g, g + lim, 0);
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
	dfs1(1, 0);
	dfs2(1, 1);
	dfs3(1);
	io.writeInt(ans);
	io.writeByte('\n');
	io.flush();
	return 0;
}

#endif