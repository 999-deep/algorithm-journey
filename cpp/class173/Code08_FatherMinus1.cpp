// 区间父变小，java版
// 一棵大小为n树，节点1是树头，给定fa[2..n]表示父亲节点编号
// 对于每个i > 1，都有fa[i] < i，下来有m条操作，操作类型如下
// 操作 1 x y z : [x..y]范围上任何一点i，fa[i] = max(1, fa[i] - z)
// 操作 2 x y   : 查询点x和点y的最低公共祖先
// 2 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1491H
// 测试链接 : https://codeforces.com/problemset/problem/1491/H
//
// C++ 移植说明：
// 1）逻辑逐行对应，没有改名冲突（fa / out / lazy / minusCnt 都不是标准库名字）
// 2）out 数组名在 C++ 里不冲突（std::cout 才是输出流），保留原样
// 3）Java 的 FastReader / PrintWriter → FastIO（fread / fwrite 缓冲）
// 4）（重要常数细节：lazy 上限取 n）
//    原版注释里写了「减少的幅度最多到n，不会更大，这样还可以让lazy保持int类型并且不溢出」，
//    这里照做：lazy[b] = min(n, lazy[b] + v)，保证 lazy 不超过 1e5，
//    后面 fa[i] - lazy[b] 不会把 int 撑爆

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 501;

int n, m;

// 节点的父亲节点
int fa[MAXN];

// 节点如果从所在块出去，会去往的最近节点
int out[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

// 块内所有节点的父亲编号，统一减少的幅度
int lazy[MAXB];

// 块内所有节点的父亲编号，统一削减的次数
int minusCnt[MAXB];

void init() {
	memset(fa, 0, sizeof(fa));
	memset(out, 0, sizeof(out));
	memset(lazy, 0, sizeof(lazy));
	memset(minusCnt, 0, sizeof(minusCnt));
}

void innerUpdate(int b) {
	for (int i = bl[b]; i <= br[b]; i++) {
		fa[i] = std::max(1, fa[i] - lazy[b]);
	}
	lazy[b] = 0;
	for (int i = bl[b]; i <= br[b]; i++) {
		if (fa[i] < bl[b]) {
			out[i] = fa[i];
		} else {
			out[i] = out[fa[i]];
		}
	}
}

void update(int l, int r, int v) {
	if (bi[l] == bi[r]) {
		for (int i = l; i <= r; i++) {
			fa[i] = std::max(1, fa[i] - v);
		}
		innerUpdate(bi[l]);
	} else {
		for (int i = l; i <= br[bi[l]]; i++) {
			fa[i] = std::max(1, fa[i] - v);
		}
		innerUpdate(bi[l]);
		for (int i = bl[bi[r]]; i <= r; i++) {
			fa[i] = std::max(1, fa[i] - v);
		}
		innerUpdate(bi[r]);
		for (int b = bi[l] + 1; b <= bi[r] - 1; b++) {
			// 减少的幅度最多到n，不会更大
			// 这样还可以让lazy保持int类型并且不溢出
			lazy[b] = std::min(n, lazy[b] + v);
			if (++minusCnt[b] <= blen) {
				innerUpdate(b);
			}
		}
	}
}

int jumpFa(int i) {
	return std::max(1, fa[i] - lazy[bi[i]]);
}

int jumpOut(int i) {
	return std::max(1, out[i] - lazy[bi[i]]);
}

int lca(int x, int y) {
	while (bi[x] != bi[y] || jumpOut(x) != jumpOut(y)) {
		if (bi[x] != bi[y]) {
			if (bi[x] < bi[y]) {
				int tmp = x;
				x = y;
				y = tmp;
			}
			x = jumpOut(x);
		} else {
			x = jumpOut(x);
			y = jumpOut(y);
		}
	}
	while (x != y) {
		if (x < y) {
			int tmp = x;
			x = y;
			y = tmp;
		}
		x = jumpFa(x);
	}
	return x;
}

void prepare() {
	blen = std::max(1, (int) std::sqrt(n));
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
		innerUpdate(i);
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
	m = io.nextInt();
	init();
	for (int i = 2; i <= n; i++) {
		fa[i] = io.nextInt();
	}
	prepare();
	for (int i = 1, op, x, y, z; i <= m; i++) {
		op = io.nextInt();
		x = io.nextInt();
		y = io.nextInt();
		if (op == 1) {
			z = io.nextInt();
			update(x, y, z);
		} else {
			io.writeInt(lca(x, y));
			io.writeByte('\n');
		}
	}
	io.flush();
	return 0;
}

#endif