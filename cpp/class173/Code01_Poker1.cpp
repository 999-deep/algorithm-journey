// 由乃打扑克，java版
// 给定一个长度为n的数组arr，接下来有m条操作，操作类型如下
// 操作 1 l r v : 查询arr[l..r]范围上，第v小的数
// 操作 2 l r v : arr[l..r]范围上每个数加v，v可能是负数
// 1 <= n、m <= 10^5
// -2 * 10^4 <= 数组中的值 <= +2 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P5356
//
// C++ 移植说明：
// 1）Arrays.sort(sortv, l, r + 1) → std::sort(sortv + l, sortv + r + 1)，语义一致
// 2）（修正原版 bug：块长可能为 0）
//    原版 blen = (int) sqrt(n / 2)，n = 1 时 sqrt(0) = 0，
//    接下来 (i - 1) / blen 直接除零，Java 抛 ArithmeticException；
//    而 P5356 的数据范围允许 n = 1，样例就是 n = 1，所以这里 max(1, ...)
// 3）Java 的 FastReader（fread 缓冲）→ 同样的 FastIO，nextInt 的语义完全对齐
// 4）lazy 只在 init() 里清，prepare() 里全部重算，方便 tests.cpp 反复调用

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 1001;

int n, m;

int arr[MAXN];

// 每块内部排好序的副本，块内二分用
int sortv[MAXN];

int blen, bnum;

// bi[i] : i 位置属于第几块
int bi[MAXN];

// bl[b] / br[b] : 第 b 块的左右边界
int bl[MAXB];

int br[MAXB];

// 整块加的懒标记
int lazy[MAXB];

void init() {
	// 其余数组在 prepare() 里整体重写，只有 lazy 需要清零
	memset(lazy, 0, sizeof(lazy));
}

// 暴力改[l..r]，然后把整块重新排序
void innerAdd(int l, int r, int v) {
	for (int i = l; i <= r; i++) {
		arr[i] += v;
	}
	for (int i = bl[bi[l]]; i <= br[bi[l]]; i++) {
		sortv[i] = arr[i];
	}
	std::sort(sortv + bl[bi[l]], sortv + br[bi[l]] + 1);
}

void add(int l, int r, int v) {
	if (bi[l] == bi[r]) {
		innerAdd(l, r, v);
	} else {
		innerAdd(l, br[bi[l]], v);
		innerAdd(bl[bi[r]], r, v);
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			lazy[i] += v;
		}
	}
}

int getMin(int l, int r) {
	int lb = bi[l], rb = bi[r], ans = 10000000;
	if (lb == rb) {
		for (int i = l; i <= r; i++) {
			ans = std::min(ans, arr[i] + lazy[lb]);
		}
	} else {
		for (int i = l; i <= br[lb]; i++) {
			ans = std::min(ans, arr[i] + lazy[lb]);
		}
		for (int i = bl[rb]; i <= r; i++) {
			ans = std::min(ans, arr[i] + lazy[rb]);
		}
		for (int i = lb + 1; i <= rb - 1; i++) {
			ans = std::min(ans, sortv[bl[i]] + lazy[i]);
		}
	}
	return ans;
}

int getMax(int l, int r) {
	int lb = bi[l], rb = bi[r], ans = -10000000;
	if (lb == rb) {
		for (int i = l; i <= r; i++) {
			ans = std::max(ans, arr[i] + lazy[lb]);
		}
	} else {
		for (int i = l; i <= br[lb]; i++) {
			ans = std::max(ans, arr[i] + lazy[lb]);
		}
		for (int i = bl[rb]; i <= r; i++) {
			ans = std::max(ans, arr[i] + lazy[rb]);
		}
		for (int i = lb + 1; i <= rb - 1; i++) {
			ans = std::max(ans, sortv[br[i]] + lazy[i]);
		}
	}
	return ans;
}

// 返回第i块内<= v的数字个数
int blockCnt(int i, int v) {
	v -= lazy[i];
	int l = bl[i], r = br[i];
	if (sortv[l] > v) {
		return 0;
	}
	if (sortv[r] <= v) {
		return r - l + 1;
	}
	int m, find = l;
	while (l <= r) {
		m = (l + r) / 2;
		if (sortv[m] <= v) {
			find = m;
			l = m + 1;
		} else {
			r = m - 1;
		}
	}
	return find - bl[i] + 1;
}

// 返回arr[l..r]范围上<= v的数字个数
int getCnt(int l, int r, int v) {
	int lb = bi[l], rb = bi[r], ans = 0;
	if (lb == rb) {
		for (int i = l; i <= r; i++) {
			if (arr[i] + lazy[lb] <= v) {
				ans++;
			}
		}
	} else {
		for (int i = l; i <= br[lb]; i++) {
			if (arr[i] + lazy[lb] <= v) {
				ans++;
			}
		}
		for (int i = bl[rb]; i <= r; i++) {
			if (arr[i] + lazy[rb] <= v) {
				ans++;
			}
		}
		for (int i = lb + 1; i <= rb - 1; i++) {
			ans += blockCnt(i, v);
		}
	}
	return ans;
}

// 值域上二分答案：最小的 v 使得 [l..r] 里 <= v 的个数 >= k
int query(int l, int r, int k) {
	if (k < 1 || k > r - l + 1) {
		return -1;
	}
	int minv = getMin(l, r);
	int maxv = getMax(l, r);
	int midv;
	int ans = -1;
	while (minv <= maxv) {
		midv = minv + (maxv - minv) / 2;
		if (getCnt(l, r, midv) >= k) {
			ans = midv;
			maxv = midv - 1;
		} else {
			minv = midv + 1;
		}
	}
	return ans;
}

// 注意调整块长
void prepare() {
	blen = std::max(1, (int) std::sqrt(n / 2));
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
	}
	for (int i = 1; i <= n; i++) {
		sortv[i] = arr[i];
	}
	for (int i = 1; i <= bnum; i++) {
		std::sort(sortv + bl[i], sortv + br[i] + 1);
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
	n = io.nextInt();
	m = io.nextInt();
	init();
	for (int i = 1; i <= n; i++) {
		arr[i] = io.nextInt();
	}
	prepare();
	for (int i = 1, op, l, r, v; i <= m; i++) {
		op = io.nextInt();
		l = io.nextInt();
		r = io.nextInt();
		v = io.nextInt();
		if (op == 1) {
			io.writeInt(query(l, r, v));
			io.writeByte('\n');
		} else {
			add(l, r, v);
		}
	}
	io.flush();
	return 0;
}

#endif
