// 五彩斑斓的世界，java版
// 给定一个长度为n的数组arr，一共有m条操作，每条操作类型如下
// 操作 1 l r x : arr[l..r]范围上，所有大于x的数减去x
// 操作 2 l r x : arr[l..r]范围上，查询x出现的次数
// 1 <= n <= 10^6
// 1 <= m <= 5 * 10^5
// 0 <= arr[i]、x <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4117
//
// C++ 移植说明：
// 1）原 Java 的 FastReader 换成等价的 fread ReaderWriter，接口 nextInt() 不变
// 2）Arrays.fill(cntv, 0) 换成 memset，长度按 MAXV
// 3）ans 是跨块累加的量，重复跑要用 init() 复位
// 4）本文件按操作数 m 分块，blen = sqrt(n)，和 Java 一致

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

// maxv代表一个序列块中的最大值
// lazy代表一个序列块中，所有数字需要统计减去多少
// fa代表值域并查集
// pre0代表数组前缀上0的词频统计
// cntv代表一个序列块中每种值的词频统计
int maxv, lazy;
int fa[MAXV];
int pre0[MAXN];
int cntv[MAXV];

// 查询的答案
int ans[MAXM];

// 查询x值变成了什么
int find(int x) {
	if (x != fa[x]) {
		fa[x] = find(fa[x]);
	}
	return fa[x];
}

// 所有x值变成y值
void change(int x, int y) {
	fa[x] = y;
}

// 修改保留在值域并查集，把修改写入arr[l..r]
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
struct ReaderWriter {

	static const int BUFFER_SIZE = 1 << 16;

	char inBuf[BUFFER_SIZE];
	int bId, bSize;

	ReaderWriter() : bId(0), bSize(0) {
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
};

#ifndef NO_MAIN

int main() {
	ReaderWriter io;
	n = io.nextInt();
	m = io.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = io.nextInt();
	}
	for (int i = 1; i <= m; i++) {
		op[i] = io.nextInt();
		ql[i] = io.nextInt();
		qr[i] = io.nextInt();
		qx[i] = io.nextInt();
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
