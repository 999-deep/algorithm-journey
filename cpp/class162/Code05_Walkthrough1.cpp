// 攻略，java版
// 一共有n个节点，给定n-1条边，所有节点连成一棵树，每个点给定点权
// 规定1号点是头，任何路径都必须从头开始，然后走到某个叶节点停止
// 路径上的点，点权的累加和，叫做这个路径的收益
// 给定数字k，你可以随意选出k条路径，所有路径经过的点，需要取并集，也就是去重
// 并集中的点，点权的累加和，叫做k条路径的收益
// 打印k条路径的收益最大值
// 1 <= n、k <= 2 * 10^5
// 所有点权都是int类型的正数
// 测试链接 : https://www.luogu.com.cn/problem/P10641
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt；cnt 保留（不撞标准库）
// 2）Java 的 StreamTokenizer 换成 fread 手写的 ReaderWriter
// 3）清空动作集中到 init()，main 与 tests.cpp 显式调用
// 4）递归版 dfs1 / dfs2 保留做对照，main 走手写栈的迭代版 dfs3 / dfs4（Java 版同样如此）
// 5）修正原版 bug：compute() 里 k 大于链的条数时，j 会走到 0 和负下标，
//    Java 版读 sorted[0] / 抛 ArrayIndexOutOfBounds。多选出来的路径只能拿到已经选过的点，
//    收益不再增加，所以 j 一旦小于 1 就 break，结果正好等于「所有链收益之和」= 全部点权和

#include <cstdio>
#include <algorithm>

const int MAXN = 200001;

int n, k;

int arr[MAXN];

// 链式前向星
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cnt = 0;

// 长链剖分的改写，根据money的值来标记最值钱儿子
int fa[MAXN];
int son[MAXN];
int top[MAXN];
long long money[MAXN];

// 每条链的头节点收益排序
long long sorted[MAXN];

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
}

// 递归版，做对照用
void dfs1(int u, int f) {
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			if (son[u] == 0 || money[son[u]] < money[v]) {
				son[u] = v;
			}
		}
	}
	fa[u] = f;
	money[u] = money[son[u]] + arr[u];
}

// 递归版，做对照用
void dfs2(int u, int t) {
	top[u] = t;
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
					if (son[first] == 0 || money[son[first]] < money[v]) {
						son[first] = v;
					}
				}
			}
			fa[first] = second;
			money[first] = money[son[first]] + arr[first];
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

long long compute() {
	int len = 0;
	for (int i = 1; i <= n; i++) {
		if (top[i] == i) {
			sorted[++len] = money[i];
		}
	}
	std::sort(sorted + 1, sorted + len + 1);
	long long ans = 0;
	for (int i = 1, j = len; i <= k; i++, j--) {
		if (j < 1) {
			break;
		}
		ans += sorted[j];
	}
	return ans;
}

// 清空，n 必须先读入
void init() {
	cnt = 0;
	stacksize = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(top, top + n + 2, 0);
	std::fill(money, money + n + 2, 0);
	std::fill(sorted, sorted + n + 2, 0);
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
	k = io.nextInt();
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
	dfs3();
	dfs4();
	io.writeInt(compute());
	io.writeByte('\n');
	io.flush();
	return 0;
}

#endif