// 森林，java版
// 一共有n个节点，编号1~n，初始时给定m条边，所有节点可能组成森林结构
// 每个节点都给定非负的点权，一共有t条操作，每条操作是如下两种类型中的一种
// 操作 Q x y k : 点x到点y路径上所有的权值中，打印第k小的权值是多少
//                题目保证x和y联通，并且路径上至少有k个点
// 操作 L x y   : 点x和点y之间连接一条边
//                题目保证操作后，所有节点仍然是森林
// 题目要求强制在线，请不要使用离线算法
// 1 <= n、m、t <= 8 * 10^4    点权 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3302
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt；left / right 与 std::left / std::right 同名，
//    改名为 ls / rs；stack 与 std::stack 同名，改名为 stk。改名只在源码里，逻辑不动
// 2）Python 味的 FastReader 照搬成 C++ 结构体（1<<16 字节缓冲），nextInt / nextChar 语义一致
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用；
//    可持久化线段树的 ls / rs / siz 和 cntt 不用清 —— 新节点一定是先写后读
//    （insert 只从旧版本节点 i 读，i 一定 < 新分配的 rt）
// 4）dfs1 是递归版（Java 会爆栈，所以 main 走迭代版 dfs2）；dfs2 / push / pop 都是手写栈
// 5）connect 用「小树合到大树」：把小的那棵树整棵重新 dfs 一遍，重建它的可持久化线段树

#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAXN = 80001;
const int MAXT = MAXN * 110;
const int MAXP = 20;
int testcase;
int n, m, t;

int arr[MAXN];
int sortedArr[MAXN];
int diff;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

int root[MAXN];
int ls[MAXT];
int rs[MAXT];
int siz[MAXT];
int cntt = 0;

int dep[MAXN];
int stjump[MAXN][MAXP];

int treeHead[MAXN];
int setSiz[MAXN];

// 来自讲解158，题目4
int kth(int num) {
	int left = 1, right = diff, mid;
	while (left <= right) {
		mid = (left + right) / 2;
		if (sortedArr[mid] == num) {
			return mid;
		} else if (sortedArr[mid] < num) {
			left = mid + 1;
		} else {
			right = mid - 1;
		}
	}
	return -1;
}

// 来自讲解158，题目4
void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 来自讲解158，题目4
int insert(int jobi, int l, int r, int i) {
	int rt = ++cntt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	siz[rt] = siz[i] + 1;
	if (l < r) {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[rt] = insert(jobi, l, mid, ls[rt]);
		} else {
			rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
		}
	}
	return rt;
}

// 来自讲解158，题目4
int query(int jobk, int l, int r, int u, int v, int lcaNode, int lcafa) {
	if (l == r) {
		return l;
	}
	int lsize = siz[ls[u]] + siz[ls[v]] - siz[ls[lcaNode]] - siz[ls[lcafa]];
	int mid = (l + r) / 2;
	if (lsize >= jobk) {
		return query(jobk, l, mid, ls[u], ls[v], ls[lcaNode], ls[lcafa]);
	} else {
		return query(jobk - lsize, mid + 1, r, rs[u], rs[v], rs[lcaNode], rs[lcafa]);
	}
}

// 来自讲解158，题目4
int lca(int a, int b) {
	if (dep[a] < dep[b]) {
		int tmp = a;
		a = b;
		b = tmp;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (dep[stjump[a][p]] >= dep[b]) {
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

// 来自讲解158，题目4
int queryKth(int x, int y, int k) {
	int xylca = lca(x, y);
	int lcafa = stjump[xylca][0];
	int i = query(k, 1, diff, root[x], root[y], root[xylca], root[lcafa]);
	return sortedArr[i];
}

// 递归版，C++可以通过，java无法通过，递归会爆栈
void dfs1(int u, int fa, int treeh) {
	root[u] = insert(arr[u], 1, diff, root[fa]);
	dep[u] = dep[fa] + 1;
	treeHead[u] = treeh;
	setSiz[treeh]++;
	stjump[u][0] = fa;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		if (to[e] != fa) {
			dfs1(to[e], u, treeh);
		}
	}
}

// 迭代版，都可以通过
// 讲解118，详解了从递归版改迭代版
int stk[MAXN][4];

int stackSize, cur, father, treehead, edge;

void push(int c, int f, int th, int e) {
	stk[stackSize][0] = c;
	stk[stackSize][1] = f;
	stk[stackSize][2] = th;
	stk[stackSize][3] = e;
	stackSize++;
}

void pop() {
	--stackSize;
	cur = stk[stackSize][0];
	father = stk[stackSize][1];
	treehead = stk[stackSize][2];
	edge = stk[stackSize][3];
}

// dfs1的迭代版
void dfs2(int i, int fa, int treeh) {
	stackSize = 0;
	push(i, fa, treeh, -1);
	while (stackSize > 0) {
		pop();
		if (edge == -1) {
			root[cur] = insert(arr[cur], 1, diff, root[father]);
			dep[cur] = dep[father] + 1;
			treeHead[cur] = treehead;
			setSiz[treehead]++;
			stjump[cur][0] = father;
			for (int p = 1; p < MAXP; p++) {
				stjump[cur][p] = stjump[stjump[cur][p - 1]][p - 1];
			}
			edge = head[cur];
		} else {
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(cur, father, treehead, edge);
			if (to[edge] != father) {
				push(to[edge], cur, treehead, -1);
			}
		}
	}
}

// x所在的树和y所在的树，合并成一棵树
void connect(int x, int y) {
	addEdge(x, y);
	addEdge(y, x);
	int fx = treeHead[x];
	int fy = treeHead[y];
	if (setSiz[fx] >= setSiz[fy]) {
		dfs2(y, x, fx); // 调用dfs1的迭代版
	} else {
		dfs2(x, y, fy); // 调用dfs1的迭代版
	}
}

// 离散化
// 每棵子树建立可持久化线段树
// 记录每个节点的所在子树的头节点
// 记录每棵子树的大小
void prepare() {
	for (int i = 1; i <= n; i++) {
		sortedArr[i] = arr[i];
	}
	std::sort(sortedArr + 1, sortedArr + n + 1);
	diff = 1;
	for (int i = 2; i <= n; i++) {
		if (sortedArr[diff] != sortedArr[i]) {
			sortedArr[++diff] = sortedArr[i];
		}
	}
	for (int i = 1; i <= n; i++) {
		arr[i] = kth(arr[i]);
	}
	for (int i = 1; i <= n; i++) {
		if (treeHead[i] == 0) {
			dfs2(i, 0, i); // 调用dfs1的迭代版
		}
	}
}

// 多组复用：把上一组留下的状态清干净
// 可持久化线段树的 ls / rs / siz 不清：cntt 归零后，新节点一定先写后读，
// 老数据不会被读到（insert 只从旧版本 i 读，i < 新分配的 rt）
void init() {
	cntg = 0;
	cntt = 0;
	std::memset(arr, 0, sizeof(arr));
	std::memset(sortedArr, 0, sizeof(sortedArr));
	diff = 0;
	std::memset(head, 0, sizeof(head));
	std::memset(nxt, 0, sizeof(nxt));
	std::memset(to, 0, sizeof(to));
	std::memset(root, 0, sizeof(root));
	std::memset(dep, 0, sizeof(dep));
	std::memset(stjump, 0, sizeof(stjump));
	std::memset(treeHead, 0, sizeof(treeHead));
	std::memset(setSiz, 0, sizeof(setSiz));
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
	testcase = in.nextInt();
	n = in.nextInt();
	m = in.nextInt();
	t = in.nextInt();
	init();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	for (int i = 1, u, v; i <= m; i++) {
		u = in.nextInt();
		v = in.nextInt();
		addEdge(u, v);
		addEdge(v, u);
	}
	prepare();
	char op;
	int x, y, k, lastAns = 0;
	for (int i = 1; i <= t; i++) {
		op = in.nextChar();
		x = in.nextInt() ^ lastAns;
		y = in.nextInt() ^ lastAns;
		if (op == 'Q') {
			k = in.nextInt() ^ lastAns;
			lastAns = queryKth(x, y, k);
			std::printf("%d\n", lastAns);
		} else {
			connect(x, y);
		}
	}
	return 0;
}

#endif