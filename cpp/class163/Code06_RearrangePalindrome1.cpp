// 最长重排回文路径，java版
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每条边上都有一个字符，字符范围[a~v]，字符一共22种，重排回文路径的定义如下
// 节点a到节点b的路径，如果所有边的字符收集起来，能重新排列成回文串，该路径是重排回文路径
// 打印1~n每个节点为头的子树中，最长重排回文路径的长度
// 1 <= n <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF741D
// 测试链接 : https://codeforces.com/problemset/problem/741/D
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt
// 2）Java 的 FastReader（1<<16 字节缓冲）照搬成 C++ 的 FastReader 结构体，
//    nextInt / nextChar 的语义保持一致（nextChar 取一个 token 的最后一个字节）
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用
// 4）maxdep 是 1 << 22 = 4194304 个 int（16MB），eor 的每一位对应一种字符；
//    不需要每次 memset，cancel 会把整棵子树碰过的位置全部清 0，dfs2(1,0) 结束时自然干净
// 5）dfs1 / dfs2 / effect / cancel / answerFromLight 都是递归，
//    n = 5e5 的链上递归深度 5e5，必须 -Wl,--stack,268435456 才能跑

#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAXN = 500001;
// 字符种类最多22种
const int MAXV = 22;
int n;

// 链式前向星
int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int weight[MAXN];
int cnt = 0;

// 树链剖分
int siz[MAXN];
int dep[MAXN];
int eor[MAXN];
int son[MAXN];

// 树上启发式合并
int maxdep[1 << MAXV];
int ans[MAXN];

void addEdge(int u, int v, int w) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	weight[cnt] = w;
	head[u] = cnt;
}

void dfs1(int u, int d, int x) {
	siz[u] = 1;
	dep[u] = d;
	eor[u] = x;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		dfs1(to[e], d + 1, x ^ (1 << weight[e]));
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		siz[u] += siz[v];
		if (son[u] == 0 || siz[son[u]] < siz[v]) {
			son[u] = v;
		}
	}
}

void effect(int u) {
	maxdep[eor[u]] = std::max(maxdep[eor[u]], dep[u]);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		effect(to[e]);
	}
}

void cancel(int u) {
	maxdep[eor[u]] = 0;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		cancel(to[e]);
	}
}

void answerFromLight(int light, int u) {
	if (maxdep[eor[light]] != 0) {
		ans[u] = std::max(ans[u], maxdep[eor[light]] + dep[light] - dep[u] * 2);
	}
	for (int i = 0; i < MAXV; i++) {
		if (maxdep[eor[light] ^ (1 << i)] != 0) {
			ans[u] = std::max(ans[u], maxdep[eor[light] ^ (1 << i)] + dep[light] - dep[u] * 2);
		}
	}
	for (int e = head[light]; e > 0; e = nxt[e]) {
		answerFromLight(to[e], u);
	}
}

void dfs2(int u, int keep) {
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != son[u]) {
			dfs2(v, 0);
		}
	}
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	// 每一个儿子的子树，里得到的答案
	for (int e = head[u]; e > 0; e = nxt[e]) {
		ans[u] = std::max(ans[u], ans[to[e]]);
	}
	// 选择当前节点，再选择重儿子树上的任意一点，得到的答案
	// 枚举所有可能得到的异或值
	if (maxdep[eor[u]] != 0) {
		ans[u] = std::max(ans[u], maxdep[eor[u]] - dep[u]);
	}
	for (int i = 0; i < MAXV; i++) {
		if (maxdep[eor[u] ^ (1 << i)] != 0) {
			ans[u] = std::max(ans[u], maxdep[eor[u] ^ (1 << i)] - dep[u]);
		}
	}
	// 当前点的异或值，更新最大深度信息
	maxdep[eor[u]] = std::max(maxdep[eor[u]], dep[u]);
	// 选择遍历过的部分里的任意一点，再选择当前遍历到的子树里的任意一点，得到的答案
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != son[u]) {
			answerFromLight(v, u);
			effect(v);
		}
	}
	if (keep == 0) {
		cancel(u);
	}
}

// 多组复用：把上一组留下的状态清干净
// 注意 maxdep 这里也一起清：虽然 cancel 会把它清空，但 tests.cpp 里可能中途换题，
// 一次性 memset 只有 16MB，代价可以接受
void init() {
	cnt = 0;
	std::memset(head, 0, sizeof(head));
	std::memset(nxt, 0, sizeof(nxt));
	std::memset(to, 0, sizeof(to));
	std::memset(weight, 0, sizeof(weight));
	std::memset(siz, 0, sizeof(siz));
	std::memset(dep, 0, sizeof(dep));
	std::memset(eor, 0, sizeof(eor));
	std::memset(son, 0, sizeof(son));
	std::memset(maxdep, 0, sizeof(maxdep));
	std::memset(ans, 0, sizeof(ans));
}

// 读写工具类，照搬 Java 的 FastReader
struct FastReader {
	static const int BUFFER_SIZE = 1 << 16;
	char buffer[BUFFER_SIZE];
	int ptr, len;

	FastReader() : ptr(0), len(0) {}

	bool hasNextByte() {
		if (ptr < len) {
			return true;
		}
		ptr = 0;
		len = (int) std::fread(buffer, 1, BUFFER_SIZE, stdin);
		return len > 0;
	}

	char readByte() {
		if (!hasNextByte()) {
			return -1;
		}
		return buffer[ptr++];
	}

	char nextChar() {
		char c;
		do {
			c = readByte();
			if (c == -1) {
				return 0;
			}
		} while (c <= ' ');
		char res = 0;
		while (c > ' ') {
			res = c;
			c = readByte();
		}
		return res;
	}

	int nextInt() {
		int num = 0;
		char b = readByte();
		while (isWhitespace(b)) {
			b = readByte();
		}
		bool minus = false;
		if (b == '-') {
			minus = true;
			b = readByte();
		}
		while (!isWhitespace(b) && b != -1) {
			num = num * 10 + (b - '0');
			b = readByte();
		}
		return minus ? -num : num;
	}

	static bool isWhitespace(char b) {
		return b == ' ' || b == '\n' || b == '\r' || b == '\t';
	}
};

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	init();
	for (int i = 2, fth, edg; i <= n; i++) {
		fth = in.nextInt();
		edg = in.nextChar() - 'a';
		addEdge(fth, i, edg);
	}
	dfs1(1, 1, 0);
	dfs2(1, 0);
	for (int i = 1; i <= n; i++) {
		std::printf("%d ", ans[i]);
	}
	std::printf("\n");
	return 0;
}

#endif