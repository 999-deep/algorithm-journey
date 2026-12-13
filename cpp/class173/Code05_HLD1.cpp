// 树上分块模版题，重链序列分块，java版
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
// 1）（重名改名：java 的 next 数组 → C++ 的 nxt）
//    C++ 的 <algorithm> 里有 std::next，虽然用全局数组 next 也能编过，
//    但为了不踩 std::next / std::begin 这类名字，统一改名 nxt
// 2）（栈深：原版用迭代版 dfs3 / dfs4，就是为了不吃递归栈）
//    重链剖分的 dfs 深度最大可到 n = 10^5，C++ 默认 8MB 栈在 dfs1 递归版上正好会爆
//    老师给的迭代版（讲解118）本身就是为了这个，所以这里原样保留 dfs3 / dfs4，
//    同时把递归版 dfs1 / dfs2 也一并保留（对应 java 版本里同样留着递归版）
// 3）（自定义 BitSet 保留）
//    java 版为了能单独实现 mex（找第一个 0 bit）手写了 BitSet 类，
//    C++ 的 std::bitset 没有"找第一个 0"的成员，所以这里照样手写一套：
//    set / clear / setOne / or / getOnes / mex，位运算和 java 版一一对应
// 4）Integer.bitCount → __builtin_popcount，Integer.numberOfTrailingZeros → __builtin_ctz

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 401;

const int MAXV = 30001;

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

	int getOnes() {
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

// 重链剖分
int fa[MAXN];

int dep[MAXN];

int siz[MAXN];

int son[MAXN];

int top[MAXN];

int dfn[MAXN];

int val[MAXN];

int cntd = 0;

// 分块
int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

BitSet bitSet[MAXB];

BitSet ans;

// 不会改迭代版，去看讲解118，详解了从递归版改迭代版
int fse[MAXN][3];

int stacksize, first, second, edge;

void init() {
	cntg = 0;
	cntd = 0;
	memset(head, 0, sizeof(head));
	memset(son, 0, sizeof(son));
	memset(fa, 0, sizeof(fa));
	memset(dep, 0, sizeof(dep));
	memset(siz, 0, sizeof(siz));
	memset(top, 0, sizeof(top));
	memset(dfn, 0, sizeof(dfn));
	ans.clear();
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int fth) {
	fa[u] = fth;
	dep[u] = dep[fth] + 1;
	siz[u] = 1;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fth) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fth) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
	val[cntd] = arr[u];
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
			val[cntd] = arr[first];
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

void query(int l, int r) {
	if (bi[l] == bi[r]) {
		for (int i = l; i <= r; i++) {
			ans.setOne(val[i]);
		}
	} else {
		for (int i = l; i <= br[bi[l]]; i++) {
			ans.setOne(val[i]);
		}
		for (int i = bl[bi[r]]; i <= r; i++) {
			ans.setOne(val[i]);
		}
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			ans.orSet(bitSet[i]);
		}
	}
}

void updateAns(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) {
			int tmp = x;
			x = y;
			y = tmp;
		}
		query(dfn[top[x]], dfn[x]);
		x = fa[top[x]];
	}
	query(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]));
}

void prepare() {
	dfs3();
	dfs4();
	blen = std::max(1, (int) std::sqrt(n * 20));
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
		bitSet[i].clear();
		for (int j = bl[i]; j <= br[i]; j++) {
			bitSet[i].setOne(val[j]);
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
		int ans1 = ans.getOnes();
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