// 字符串树，java版
// 一共有n个节点，n-1条边，组成一棵树，每条边的边权为字符串
// 一共有m条查询，每条查询的格式为
// u v s : 查询节点u到节点v的路径中，有多少边的字符串以字符串s作为前缀
// 1 <= n、m <= 10^5
// 所有字符串长度不超过10，并且都由字符a~z组成
// 测试链接 : https://www.luogu.com.cn/problem/P6088
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）next 与 std::next 同名，按规范改名为 nxt，含义不变（链式前向星的边指针）
// 2）Java 的 String 边权改成 char weight[MAXN << 1][11]（题面保证长度 <= 10）
// 3）Java 的 Kattio（按行 StringTokenizer）照原样保留为 C++ 的 Kattio，内部用 fread 取 token
// 4）dfs2 是原版给的「手写栈迭代版」，这里照原样保留并在 main 里使用；
//    dfs1 是递归对照版，同样保留（NO_MAIN 时由 tests 调用）

#include <cstdio>
#include <cstring>

const int MAXN = 100001;

const int MAXT = 1000001;

const int MAXP = 20;

int n, m;

// 链式前向星需要
int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

char weight[MAXN << 1][11];

int cntg = 0;

// 可持久化前缀树需要
int root[MAXN];

int tree[MAXT][27];

int pass[MAXT];

int cntt = 0;

// 树上倍增和LCA需要
int deep[MAXN];

int stjump[MAXN][MAXP];

// 读写工具类，对应 java 的 Kattio
struct Kattio {
	static const int BUFFER_SIZE = 1 << 16;
	unsigned char buffer[BUFFER_SIZE];
	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			ptr = 0;
			len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
			if (len <= 0) {
				return -1;
			}
		}
		return buffer[ptr++];
	}

	static bool isWhitespace(int b) {
		return b == ' ' || b == '\n' || b == '\r' || b == '\t';
	}

	int nextInt() {
		int b = readByte();
		while (isWhitespace(b)) {
			b = readByte();
		}
		bool minus = false;
		if (b == '-') {
			minus = true;
			b = readByte();
		}
		int num = 0;
		while (!isWhitespace(b) && b != -1) {
			num = num * 10 + (b - '0');
			b = readByte();
		}
		return minus ? -num : num;
	}

	// 读一个由 a~z 组成的单词
	void nextString(char *s) {
		int b = readByte();
		while (isWhitespace(b)) {
			b = readByte();
		}
		int k = 0;
		while (b > ' ') {
			s[k++] = (char) b;
			b = readByte();
		}
		s[k] = 0;
	}
};

void addEdge(int u, int v, const char *w) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	strcpy(weight[cntg], w);
	head[u] = cntg;
}

int num(char cha) {
	return cha - 'a' + 1;
}

int clone(int i) {
	int rt = ++cntt;
	for (int cha = 1; cha <= 26; cha++) {
		tree[rt][cha] = tree[i][cha];
	}
	pass[rt] = pass[i];
	return rt;
}

int insert(const char *str, int i) {
	int rt = clone(i);
	pass[rt]++;
	for (int j = 0, path = 0, pre = rt, cur = 0; j < (int) strlen(str); j++, pre = cur) {
		path = num(str[j]);
		i = tree[i][path];
		cur = clone(i);
		pass[cur]++;
		tree[pre][path] = cur;
	}
	return rt;
}

int query(const char *str, int i) {
	for (int j = 0, path = 0; j < (int) strlen(str); j++) {
		path = num(str[j]);
		i = tree[i][path];
		if (i == 0) {
			return 0;
		}
	}
	return pass[i];
}

// 递归版，C++可以通过，java无法通过，递归会爆栈
void dfs1(int u, int fa, const char *path) {
	root[u] = insert(path, root[fa]);
	deep[u] = deep[fa] + 1;
	stjump[u][0] = fa;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		if (to[e] != fa) {
			dfs1(to[e], u, weight[e]);
		}
	}
}

// 迭代版，都可以通过
// 讲解118，详解了从递归版改迭代版
int us[MAXN];
int fs[MAXN];
int es[MAXN];
char ps[MAXN][11];
int stackSize;
int u;
int f;
int e;
char p[11];

void push(int u, int f, int e, const char *p) {
	us[stackSize] = u;
	fs[stackSize] = f;
	es[stackSize] = e;
	strcpy(ps[stackSize], p);
	stackSize++;
}

void pop() {
	--stackSize;
	u = us[stackSize];
	f = fs[stackSize];
	e = es[stackSize];
	strcpy(p, ps[stackSize]);
}

// dfs1方法改成迭代版
void dfs2() {
	stackSize = 0;
	push(1, 0, -1, "");
	while (stackSize > 0) {
		pop();
		if (e == -1) {
			root[u] = insert(p, root[f]);
			deep[u] = deep[f] + 1;
			stjump[u][0] = f;
			for (int q = 1; q < MAXP; q++) {
				stjump[u][q] = stjump[stjump[u][q - 1]][q - 1];
			}
			e = head[u];
		} else {
			e = nxt[e];
		}
		if (e != 0) {
			push(u, f, e, p);
			if (to[e] != f) {
				push(to[e], u, -1, weight[e]);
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

int compute(int u, int v, const char *s) {
	return query(s, root[u]) + query(s, root[v]) - 2 * query(s, root[lca(u, v)]);
}

#ifndef NO_MAIN

int main() {
	Kattio io;
	n = io.nextInt();
	int u, v;
	char s[11];
	for (int i = 1; i < n; i++) {
		u = io.nextInt();
		v = io.nextInt();
		io.nextString(s);
		addEdge(u, v, s);
		addEdge(v, u, s);
	}
	dfs2(); // 使用迭代版防止爆栈
	m = io.nextInt();
	for (int i = 1; i <= m; i++) {
		u = io.nextInt();
		v = io.nextInt();
		io.nextString(s);
		printf("%d\n", compute(u, v, s));
	}
	return 0;
}

#endif