// 线段树套线段树，java版
// 人有三种属性，身高、活泼度、缘分值
// 身高为int类型，活泼度和缘分值为小数点后最多1位的double类型
// 实现一种结构，提供如下两种类型的操作
// 操作 I a b c   : 加入一个人，身高为a，活泼度为b，缘分值为c
// 操作 Q a b c d : 查询身高范围[a,b]，活泼度范围[c,d]，所有人中的缘分最大值
// 注意操作Q，如果a > b需要交换，如果c > d需要交换
// 100 <= 身高 <= 200
// 0.0 <= 活泼度、缘分值 <= 100.0
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=1823
//
// C++17 移植说明：
// 1. Java 的二维数组 tree[n << 2][m << 2] 原样保留，静态数组在 BSS 里零初始化，
//    但所有格子都要先被 innerBuild 置成 -1，所以不能省 outerBuild。
// 2. 读入用 fread 手写 reader 替代 Java 的 Kattio（Kattio 是按行 StringTokenizer，
//    语义等价，都是"按空白切 token"）。
// 3. Java 的 (int)(x * 10) 原样保留：本集所有浮点数最多 1 位小数，
//    这个转换在 IEEE double 下的行为与 Java 完全一致（同一个乘积、同一个向零截断）。

#include <cstdio>
#include <cstdlib>
#include <algorithm>

// 身高范围内有多少数字
const int n = 101;

// 活泼度范围内有多少数字
const int m = 1001;

// 身高范围对应[MINX, MAXX]，活泼度范围对应[MINY, MAXY]
const int MINX = 100, MAXX = 200, MINY = 0, MAXY = 1000;

// 外层是身高线段树，内层是活泼度线段树
// 每一个外层线段树的节点，对应着一棵内层线段树
// 内层线段树收集缘分值
int tree[n << 2][m << 2];

void innerBuild(int yl, int yr, int xi, int yi) {
	tree[xi][yi] = -1;
	if (yl < yr) {
		int mid = (yl + yr) / 2;
		innerBuild(yl, mid, xi, yi << 1);
		innerBuild(mid + 1, yr, xi, yi << 1 | 1);
	}
}

void innerUpdate(int jobi, int jobv, int yl, int yr, int xi, int yi) {
	if (yl == yr) {
		tree[xi][yi] = std::max(tree[xi][yi], jobv);
	} else {
		int mid = (yl + yr) / 2;
		if (jobi <= mid) {
			innerUpdate(jobi, jobv, yl, mid, xi, yi << 1);
		} else {
			innerUpdate(jobi, jobv, mid + 1, yr, xi, yi << 1 | 1);
		}
		tree[xi][yi] = std::max(tree[xi][yi << 1], tree[xi][yi << 1 | 1]);
	}
}

int innerQuery(int jobl, int jobr, int yl, int yr, int xi, int yi) {
	if (jobl <= yl && yr <= jobr) {
		return tree[xi][yi];
	}
	int mid = (yl + yr) / 2;
	int ans = -1;
	if (jobl <= mid) {
		ans = innerQuery(jobl, jobr, yl, mid, xi, yi << 1);
	}
	if (jobr > mid) {
		ans = std::max(ans, innerQuery(jobl, jobr, mid + 1, yr, xi, yi << 1 | 1));
	}
	return ans;
}

void outerBuild(int xl, int xr, int xi) {
	innerBuild(MINY, MAXY, xi, 1);
	if (xl < xr) {
		int mid = (xl + xr) / 2;
		outerBuild(xl, mid, xi << 1);
		outerBuild(mid + 1, xr, xi << 1 | 1);
	}
}

void outerUpdate(int jobx, int joby, int jobv, int xl, int xr, int xi) {
	innerUpdate(joby, jobv, MINY, MAXY, xi, 1);
	if (xl < xr) {
		int mid = (xl + xr) / 2;
		if (jobx <= mid) {
			outerUpdate(jobx, joby, jobv, xl, mid, xi << 1);
		} else {
			outerUpdate(jobx, joby, jobv, mid + 1, xr, xi << 1 | 1);
		}
	}
}

int outerQuery(int jobxl, int jobxr, int jobyl, int jobyr, int xl, int xr, int xi) {
	if (jobxl <= xl && xr <= jobxr) {
		return innerQuery(jobyl, jobyr, MINY, MAXY, xi, 1);
	}
	int mid = (xl + xr) / 2;
	int ans = -1;
	if (jobxl <= mid) {
		ans = outerQuery(jobxl, jobxr, jobyl, jobyr, xl, mid, xi << 1);
	}
	if (jobxr > mid) {
		ans = std::max(ans, outerQuery(jobxl, jobxr, jobyl, jobyr, mid + 1, xr, xi << 1 | 1));
	}
	return ans;
}

// 读写工具类，对应 Java 里的 Kattio（fread 版）
static char rbuf[1 << 16];
static int rptr = 0, rlen = 0;
static char rtoken[64];

static int readByte() {
	if (rptr >= rlen) {
		rlen = (int) fread(rbuf, 1, sizeof(rbuf), stdin);
		rptr = 0;
		if (rlen <= 0) {
			return -1;
		}
	}
	return rbuf[rptr++];
}

static const char *nextToken() {
	int c = readByte();
	while (c != -1 && c <= ' ') {
		c = readByte();
	}
	int len = 0;
	while (c != -1 && c > ' ' && len < 63) {
		rtoken[len++] = (char) c;
		c = readByte();
	}
	rtoken[len] = 0;
	return rtoken;
}

static int nextInt() {
	return atoi(nextToken());
}

static double nextDouble() {
	return atof(nextToken());
}

#ifndef NO_MAIN
int main() {
	int q = nextInt();
	int a, b, c, d;
	while (q != 0) {
		outerBuild(MINX, MAXX, 1);
		for (int i = 1; i <= q; i++) {
			const char *op = nextToken();
			if (op[0] == 'I') {
				a = nextInt();
				b = (int) (nextDouble() * 10);
				c = (int) (nextDouble() * 10);
				outerUpdate(a, b, c, MINX, MAXX, 1);
			} else {
				a = nextInt();
				b = nextInt();
				c = (int) (nextDouble() * 10);
				d = (int) (nextDouble() * 10);
				int xl = std::min(a, b);
				int xr = std::max(a, b);
				int yl = std::min(c, d);
				int yr = std::max(c, d);
				int ans = outerQuery(xl, xr, yl, yr, MINX, MAXX, 1);
				if (ans == -1) {
					printf("-1\n");
				} else {
					printf("%.1f\n", ans / 10.0);
				}
			}
		}
		q = nextInt();
	}
	return 0;
}
#endif
