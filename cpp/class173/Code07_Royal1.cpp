// 王室联邦，java版
// 一共有n个城市，编号1~n，给定n-1条边，所有城市连成一棵树
// 给定数值b，请把树划分成若干个省，划分要求如下
// 每个省至少要有b个城市，最多有3 * b个城市，每个省必须有一个省会
// 省会可在省内也可在省外，一个城市可以是多个省的省会
// 一个省里，任何城市到达省会的路径上，除了省会之外的其他城市，必须都在省内
// 根据要求完成一种有效划分即可，先打印划分了多少个省，假设数量为k
// 然后打印n个数字，范围[1, k]，表示每个城市被划分给了哪个省
// 最后打印k个数字，表示每个省会的城市编号
// 1 <= n、b <= 10^3
// 测试链接 : https://www.luogu.com.cn/problem/P2325
//
// C++ 移植说明：
// 1）（重名改名：java 的 next 数组 → C++ 的 nxt，理由同 Code05_HLD2.cpp）
// 2）dfs 只有 n <= 1000，递归深度最多 1000，直接保留原版递归写法
// 3）这题是 special judge：任何一组合法划分都给分，
//    所以 tests.cpp 里对拍不能逐字 diff，要写规划校验器（省大小 b..3b、省会合法性、路径闭合）

#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAXN = 1001;

int n, b;

int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg;

int capital[MAXN];

int belong[MAXN];

int cntb;

int stack[MAXN];

int siz;

void init() {
	cntg = 0;
	cntb = 0;
	siz = 0;
	memset(head, 0, sizeof(head));
	memset(capital, 0, sizeof(capital));
	memset(belong, 0, sizeof(belong));
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs(int u, int f) {
	int x = siz;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs(v, u);
			if (siz - x >= b) {
				capital[++cntb] = u;
				while (siz != x) {
					belong[stack[siz--]] = cntb;
				}
			}
		}
	}
	stack[++siz] = u;
}

// 读写工具类，对标 Java 版的 FastReader / PrintWriter
struct FastIO {

	static const int BUFSIZE = 1 << 20;

	char inBuf[BUFSIZE];
	int bId = 0, bSize = 0;

	char outBuf[BUFSIZE];
	int oId = 0;

	int readByte() {
		if (bId == bSize) {
			bSize = (int) std::fread(inBuf, 1, BUFSIZE, stdin);
			bId = 0;
			if (bSize <= 0) {
				return -1;
			}
		}
		return (unsigned char) inBuf[bId++];
	}

	int nextInt() {
		int c = readByte();
		while (c <= ' ' && c != -1) {
			c = readByte();
		}
		bool neg = false;
		if (c == '-') {
			neg = true;
			c = readByte();
		}
		int val = 0;
		while (c > ' ' && c != -1) {
			val = val * 10 + (c - '0');
			c = readByte();
		}
		return neg ? -val : val;
	}

	void writeByte(char ch) {
		if (oId == BUFSIZE) {
			flush();
		}
		outBuf[oId++] = ch;
	}

	void writeInt(int x) {
		if (x == 0) {
			writeByte('0');
			return;
		}
		if (x < 0) {
			writeByte('-');
			x = -x;
		}
		int len = 0;
		char tmp[12];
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
	FastIO io;
	n = io.nextInt();
	b = io.nextInt();
	init();
	for (int i = 1, u, v; i < n; i++) {
		u = io.nextInt();
		v = io.nextInt();
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs(1, 0);
	if (cntb == 0) {
		capital[++cntb] = 1;
	}
	while (siz > 0) {
		belong[stack[siz--]] = cntb;
	}
	io.writeInt(cntb);
	io.writeByte('\n');
	for (int i = 1; i <= n; i++) {
		io.writeInt(belong[i]);
		io.writeByte(' ');
	}
	io.writeByte('\n');
	for (int i = 1; i <= cntb; i++) {
		io.writeInt(capital[i]);
		io.writeByte(' ');
	}
	io.writeByte('\n');
	io.flush();
	return 0;
}

#endif