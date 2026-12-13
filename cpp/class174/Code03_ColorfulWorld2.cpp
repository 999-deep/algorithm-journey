// 五彩斑斓的世界，C++版
// 给定一个长度为n的数组arr，一共有m条操作，每条操作类型如下
// 操作 1 l r x : arr[l..r]范围上，所有大于x的数减去x
// 操作 2 l r x : arr[l..r]范围上，查询x出现的次数
// 1 <= n <= 10^6
// 1 <= m <= 5 * 10^5
// 0 <= arr[i]、x <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4117
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std，并补了 init() 复位

#include <cstdio>
#include <cstring>
#include <cmath>

const int MAXN = 1000001;
const int MAXM = 500001;
const int MAXV = 100002;

int n, m;
int blen, bnum;

int arr[MAXN];
int op[MAXM];
int ql[MAXM];
int qr[MAXM];
int qx[MAXM];

int maxv, lazy;
int fa[MAXV];
int pre0[MAXN];
int cntv[MAXV];

int ans[MAXM];

int find(int x) {
	if (x != fa[x]) {
		fa[x] = find(fa[x]);
	}
	return fa[x];
}

void change(int x, int y) {
	fa[x] = y;
}

void down(int l, int r) {
	for (int i = l; i <= r; i++) {
		arr[i] = find(arr[i]);
	}
}

void update(int qi, int l, int r) {
	int jobl = ql[qi], jobr = qr[qi], jobx = qx[qi];
	if (jobx >= maxv - lazy || jobl > r || jobr < l) {
		return;
	}
	if (jobl <= l && r <= jobr) {
		if ((jobx << 1) <= maxv - lazy) {
			for (int v = lazy + 1; v <= lazy + jobx; v++) {
				cntv[v + jobx] += cntv[v];
				cntv[v] = 0;
				change(v, v + jobx);
			}
			lazy += jobx;
		} else {
			for (int v = lazy + jobx + 1; v <= maxv; v++) {
				cntv[v - jobx] += cntv[v];
				cntv[v] = 0;
				change(v, v - jobx);
			}
			for (int v = maxv; v >= 0; v--) {
				if (cntv[v] != 0) {
					maxv = v;
					break;
				}
			}
		}
	} else {
		down(l, r);
		for (int i = (l > jobl ? l : jobl); i <= (r < jobr ? r : jobr); i++) {
			if (arr[i] - lazy > jobx) {
				cntv[arr[i]]--;
				arr[i] -= jobx;
				cntv[arr[i]]++;
			}
		}
		for (int v = maxv; v >= 0; v--) {
			if (cntv[v] != 0) {
				maxv = v;
				break;
			}
		}
	}
}

void query(int qi, int l, int r) {
	int jobl = ql[qi], jobr = qr[qi], jobx = qx[qi];
	if (jobx == 0 || jobx > maxv - lazy || jobl > r || jobr < l) {
		return;
	}
	if (jobl <= l && r <= jobr) {
		ans[qi] += cntv[jobx + lazy];
	} else {
		down(l, r);
		for (int i = (l > jobl ? l : jobl); i <= (r < jobr ? r : jobr); i++) {
			if (arr[i] - lazy == jobx) {
				ans[qi]++;
			}
		}
	}
}

void compute(int l, int r) {
	memset(cntv, 0, sizeof(int) * MAXV);
	maxv = lazy = 0;
	for (int i = l; i <= r; i++) {
		maxv = maxv < arr[i] ? arr[i] : maxv;
		cntv[arr[i]]++;
	}
	for (int v = 0; v <= maxv; v++) {
		fa[v] = v;
	}
	for (int i = 1; i <= m; i++) {
		if (op[i] == 1) {
			update(i, l, r);
		} else {
			query(i, l, r);
		}
	}
}

void prepare() {
	blen = (int) sqrt((double) n);
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		pre0[i] = pre0[i - 1] + (arr[i] == 0 ? 1 : 0);
	}
	for (int i = 1; i <= m; i++) {
		if (op[i] == 2 && qx[i] == 0) {
			ans[i] = pre0[qr[i]] - pre0[ql[i] - 1];
		}
	}
}

// 复位跨块累加的信息，n、m 与 arr/op 数组要先读入
void init() {
	pre0[0] = 0;
	memset(ans, 0, sizeof(int) * (m + 1));
}

// 读写工具类
static char buf[1 << 16], *p1 = buf, *p2 = buf;

inline char getChar() {
	return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 16, stdin), p1 == p2) ? EOF : *p1++;
}

inline int read() {
	int s = 0;
	char c = getChar();
	while (c < '0' || c > '9') {
		c = getChar();
	}
	while (c >= '0' && c <= '9') {
		s = s * 10 + c - '0';
		c = getChar();
	}
	return s;
}

#ifndef NO_MAIN

int main() {
	n = read();
	m = read();
	for (int i = 1; i <= n; i++) {
		arr[i] = read();
	}
	for (int i = 1; i <= m; i++) {
		op[i] = read();
		ql[i] = read();
		qr[i] = read();
		qx[i] = read();
	}
	init();
	prepare();
	for (int i = 1, l, r; i <= bnum; i++) {
		l = (i - 1) * blen + 1;
		r = n < i * blen ? n : i * blen;
		compute(l, r);
	}
	for (int i = 1; i <= m; i++) {
		if (op[i] == 2) {
			printf("%d\n", ans[i]);
		}
	}
	return 0;
}

#endif
