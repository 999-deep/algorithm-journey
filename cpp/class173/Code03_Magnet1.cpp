// 磁力块，java版
// 磁块有五个属性值，x、y、m、p、range，磁块在(x, y)位置、质量为m、磁力为p、吸引半径range
// 磁块A可以把磁块B吸到磁块A的位置，需要满足如下的条件
// A与B的距离不大于A的吸引半径，并且B的质量不大于A的磁力
// 你有一个初始磁块，给定初始磁块的4个属性值(不给质量，因为没用)，你永远在初始磁块的位置
// 接下来给定n个磁块各自的5个属性值，你可以用初始磁块，吸过来其中的磁块
// 吸过来的磁块可以被你随意使用，返回你最多能吸过来多少磁块
// 1 <= n <= 3 * 10^5    -10^9 <= x、y <= +10^9    1 <= m、p、range <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P10590
// 测试链接 : https://codeforces.com/problemset/problem/198/E
//
// C++ 移植说明：
// 1）（本文件按 8 字节指针的口径，保留原版的「5 个平行数组 + 手写下标交换」写法）
//    原版注释说明：为了 java 能过，不把数据封装成对象再排序，手写双指针快排压常数。
//    C++ 里这样写同样更快（连续内存 + 无对象包装），而且和 java 版逐行对应，
//    所以这里不做「规范整理成 struct + std::sort」的改写，改写版见 Code03_Magnet2.cpp
// 2）sortByM / sortByDist 是手写双指针快排（x 由 left 指针推进、j 由 right 指针回退，
//    中间元素与枢轴相等时两边都停、交换后双指针各走一步），递归版，最坏 O(n^2) 但随机数据下很快
// 3）BFS 里的重要剪枝：bl[b] 会被 ptr 往前推，指针只进不退，
//    所以一个块被「完整吃掉」过以后，后面的磁块再看这个块就是 O(1)
// 4）range 存平方、dist 存平方距离，long long 防溢出（(2 * 10^9)^2 = 4 * 10^18 已接近 2^63）

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cmath>

const int MAXN = 300001;

const int MAXB = 601;

int n;

int x[MAXN];

int y[MAXN];

int m[MAXN];

int p[MAXN];

long long range[MAXN];

long long dist[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

int maxm[MAXB];

int que[MAXN];

bool vis[MAXN];

void init() {
	memset(vis, 0, sizeof(vis));
}

// 下标为i的磁块和下标为j的磁块交换
void swapBlock(int i, int j) {
	int tmp1;
	tmp1 = x[i]; x[i] = x[j]; x[j] = tmp1;
	tmp1 = y[i]; y[i] = y[j]; y[j] = tmp1;
	tmp1 = m[i]; m[i] = m[j]; m[j] = tmp1;
	tmp1 = p[i]; p[i] = p[j]; p[j] = tmp1;
	long long tmp2;
	tmp2 = range[i]; range[i] = range[j]; range[j] = tmp2;
	tmp2 = dist[i]; dist[i] = dist[j]; dist[j] = tmp2;
}

// 所有磁块根据m值排序，手写双指针快排
void sortByM(int l, int r) {
	if (l >= r) {
		return;
	}
	int i = l, j = r;
	int pivot = m[(l + r) >> 1];
	while (i <= j) {
		while (m[i] < pivot) {
			i++;
		}
		while (m[j] > pivot) {
			j--;
		}
		if (i <= j) {
			swapBlock(i++, j--);
		}
	}
	sortByM(l, j);
	sortByM(i, r);
}

// 所有磁块根据dist值排序，手写双指针快排
void sortByDist(int l, int r) {
	if (l >= r) {
		return;
	}
	int i = l, j = r;
	long long pivot = dist[(l + r) >> 1];
	while (i <= j) {
		while (dist[i] < pivot) {
			i++;
		}
		while (dist[j] > pivot) {
			j--;
		}
		if (i <= j) {
			swapBlock(i++, j--);
		}
	}
	sortByDist(l, j);
	sortByDist(i, r);
}

int bfs() {
	int ans = 0;
	vis[0] = true;
	int l = 1, r = 1;
	que[r++] = 0;
	while (l < r) {
		int cur = que[l++];
		for (int b = 1; b <= bnum; b++) {
			if (maxm[b] <= p[cur]) {
				while (bl[b] <= br[b] && dist[bl[b]] <= range[cur]) {
					int i = bl[b];
					if (!vis[i]) {
						vis[i] = true;
						que[r++] = i;
						ans++;
					}
					bl[b]++; // 重要剪枝逻辑
				}
			} else {
				for (int j = bl[b]; j <= br[b]; j++) {
					if (dist[j] <= range[cur] && m[j] <= p[cur] && !vis[j]) {
						vis[j] = true;
						que[r++] = j;
						ans++;
					}
				}
				break;
			}
		}
	}
	return ans;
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
	}
	sortByM(1, n);
	for (int i = 1; i <= bnum; i++) {
		maxm[i] = m[br[i]];
		sortByDist(bl[i], br[i]);
	}
}

// 读写工具类，对标 Java 版的 FastReader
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
	x[0] = io.nextInt();
	y[0] = io.nextInt();
	p[0] = io.nextInt();
	range[0] = io.nextInt();
	n = io.nextInt();
	init();
	for (int i = 1; i <= n; i++) {
		x[i] = io.nextInt();
		y[i] = io.nextInt();
		m[i] = io.nextInt();
		p[i] = io.nextInt();
		range[i] = io.nextInt();
	}
	for (int i = 0; i <= n; i++) {
		range[i] *= range[i];
		long long dx = x[0] - x[i];
		long long dy = y[0] - y[i];
		dist[i] = dx * dx + dy * dy;
	}
	prepare();
	io.writeInt(bfs());
	io.writeByte('\n');
	io.flush();
	return 0;
}

#endif
