// 树上分块模版题，随机撒点，java版
// 一共有n个节点，每个节点有点权，给定n-1条边，所有节点连成一棵树
// 接下来有m条操作，每条操作都要打印两个答案，描述如下
// 操作 k x1 y1 x2 y2 .. (一共k个点对)
// 每个点对(x, y)，在树上都有从x到y的路径，那么k个点对就有k条路径
// 先打印k条路径上不同点权的数量，再打印点权集合中没有出现的最小非负数(mex)
// 1 <= n、点对总数 <= 10^5    点权 <= 30000
// 题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P3603
//
// C++ 移植说明：
// 1）（重名改名：java 的 next 数组 → C++ 的 nxt，理由同 Code05_HLD2.cpp）
// 2）（随机撒点：java 的 Math.random 无种子，C++ 用 rand()，main 里 srand(time(0))）
//    随机种子不影响正确性：任何一组关键点都能算出精确答案，只影响常数
//    为了测试可复现，tests.cpp 里会用固定的关键点集合（直接写 kthMark），不走随机
// 3）（栈深：原版用迭代版 dfs2，这里原样保留；递归版 dfs1 也保留，与 java 版一致）
// 4）（自定义 BitSet 保留，理由同 Code05_HLD1.cpp：要单独实现 mex）
//    Integer.bitCount → __builtin_popcount，Integer.numberOfTrailingZeros → __builtin_ctz

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <cstdlib>

const int MAXN = 100001;

const int MAXB = 401;

const int MAXV = 30001;

const int MAXP = 17;

struct BitSet {

	int len;

	int set[(MAXV + 31) / 32];

	BitSet() {
		len = (MAXV + 31) / 32;
		memset(set, 0, sizeof(set));
	}

	void clear() {
		for (int i = 0; i < len; i++) {
			set[i] = 0;
		}
	}

	void setOne(int v) {
		set[v / 32] |= 1 << (v % 32);
	}

	void orSet(BitSet &obj) {
		for (int i = 0; i < len; i++) {
			set[i] |= obj.set[i];
		}
	}

	int countOnes() {
		int ans = 0;
		for (int i = 0; i < len; i++) {
			ans += __builtin_popcount((unsigned int) set[i]);
		}
		return ans;
	}

	int mex() {
		for (int i = 0, inv; i < len; i++) {
			inv = ~set[i];
			if (inv != 0) {
				return i * 32 + __builtin_ctz((unsigned int) inv);
			}
		}
		return -1;
	}
};

int n, m, f, k;

int arr[MAXN];

// 链式前向星
int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg = 0;

// 树上倍增，就只是为了快速求出LCA
int dep[MAXN];

int stjump[MAXN][MAXP];

// 随机撒点
// markNum表示关键点数量
int markNum;

// vis[i]表示i号节点是否已经是关键点
bool vis[MAXN];

// markNode[k] = i 表示第k个关键点是编号为i的节点
int markNode[MAXB];

// kthMark[i] = k 表示i号节点是第k个关键点，kthMark[i] = 0 表示i号节点是非关键点
int kthMark[MAXN];

// up[i] = j，表示i号节点是关键点，它往上跳到最近的关键点是j号节点
int up[MAXN];

// downSet[k]的含义，路径是[第k个的关键点 .. 最近的上方关键点)，沿途所有节点值组成的位图
BitSet downSet[MAXB];

BitSet ans;

// 树上倍增迭代版用的栈，讲解118进行了详细讲述
int ufe[MAXN][3];

int stacksize, cur, fath, edge;

void init() {
	cntg = 0;
	memset(head, 0, sizeof(head));
	memset(dep, 0, sizeof(dep));
	memset(stjump, 0, sizeof(stjump));
	memset(vis, 0, sizeof(vis));
	memset(kthMark, 0, sizeof(kthMark));
	memset(up, 0, sizeof(up));
	markNum = 0;
	ans.clear();
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 树上倍增递归版
void dfs1(int u, int fth) {
	dep[u] = dep[fth] + 1;
	stjump[u][0] = fth;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e != 0; e = nxt[e]) {
		if (to[e] != fth) {
			dfs1(to[e], u);
		}
	}
}

void push(int u, int fa, int e) {
	ufe[stacksize][0] = u;
	ufe[stacksize][1] = fa;
	ufe[stacksize][2] = e;
	stacksize++;
}

void pop() {
	--stacksize;
	cur = ufe[stacksize][0];
	fath = ufe[stacksize][1];
	edge = ufe[stacksize][2];
}

// 树上倍增迭代版
void dfs2() {
	stacksize = 0;
	push(1, 0, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) {
			dep[cur] = dep[fath] + 1;
			stjump[cur][0] = fath;
			for (int p = 1; p < MAXP; p++) {
				stjump[cur][p] = stjump[stjump[cur][p - 1]][p - 1];
			}
			edge = head[cur];
		} else {
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(cur, fath, edge);
			if (to[edge] != fath) {
				push(to[edge], cur, -1);
			}
		}
	}
}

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

void query(int x, int xylca) {
	while (kthMark[x] == 0 && x != xylca) {
		ans.setOne(arr[x]);
		x = stjump[x][0];
	}
	while (up[x] > 0 && dep[up[x]] > dep[xylca]) {
		ans.orSet(downSet[kthMark[x]]);
		x = up[x];
	}
	while (x != xylca) {
		ans.setOne(arr[x]);
		x = stjump[x][0];
	}
}

void updateAns(int x, int y) {
	int xylca = lca(x, y);
	query(x, xylca);
	query(y, xylca);
	ans.setOne(arr[xylca]);
}

void prepare() {
	dfs2();
	int len = (int) std::sqrt(n * 10);
	markNum = (n + len - 1) / len;
	for (int b = 1, pick; b <= markNum; b++) {
		do {
			pick = (int) (rand() % n) + 1;
		} while (vis[pick]);
		vis[pick] = true;
		markNode[b] = pick;
		kthMark[pick] = b;
	}
	for (int b = 1, c; b <= markNum; b++) {
		downSet[b].clear();
		downSet[b].setOne(arr[markNode[b]]);
		c = stjump[markNode[b]][0];
		while (c != 0) {
			if (kthMark[c] > 0) {
				up[markNode[b]] = c;
				break;
			} else {
				downSet[b].setOne(arr[c]);
				c = stjump[c][0];
			}
		}
	}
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

	void writeByte(char b) {
		if (oId == BUFSIZE) {
			flush();
		}
		outBuf[oId++] = b;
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
	m = io.nextInt();
	f = io.nextInt();
	init();
	for (int i = 1; i <= n; i++) {
		arr[i] = io.nextInt();
	}
	for (int i = 1, u, v; i < n; i++) {
		u = io.nextInt();
		v = io.nextInt();
		addEdge(u, v);
		addEdge(v, u);
	}
	prepare();
	for (int i = 1, lastAns = 0; i <= m; i++) {
		ans.clear();
		k = io.nextInt();
		for (int j = 1, x, y; j <= k; j++) {
			x = io.nextInt();
			y = io.nextInt();
			if (f > 0) {
				x = x ^ lastAns;
				y = y ^ lastAns;
			}
			updateAns(x, y);
		}
		int ans1 = ans.countOnes();
		int ans2 = ans.mex();
		io.writeInt(ans1);
		io.writeByte(' ');
		io.writeInt(ans2);
		io.writeByte('\n');
		lastAns = ans1 + ans2;
	}
	io.flush();
	return 0;
}

#endif