// 区间逆序对，java版
// 给定一个长度为n的排列，接下来有m条操作，每条操作格式如下
// 操作 l r : 打印arr[l..r]范围上的逆序对数量
// 1 <= n、m <= 10^5
// 题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P5046
// java实现的逻辑一定是正确的，但是无法通过测试
// 因为这道题只考虑C++能通过的时间标准，根本没考虑java的用户
// 想通过用C++实现，本节课Code04_Inversion2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++ 移植说明：
// 1）（把 java 的 int[][2] 换成 struct Node）
//    java 版 sortv 是 int[MAXN][2]，存(数值、位置)，可以直接 Arrays.sort 配 lambda。
//    C++ 的 int[N][2] 不能被 std::sort 交换（数组类型不可赋值），
//    所以这里换成 struct Node { int v, i; }，排序规则和 java 版一字不差
// 2）cnt[MAXB][MAXN] 二维前缀计数照原样保留，结构体版的 C++ 写法见 Code04_Inversion2.cpp
// 3）（修正原版 bug：块长可能为 0）
//    blen = (int) sqrt(n / 4)，n <= 3 时为 0，(i - 1) / blen 除零；这里 max(1, ...)
// 4）Java 的 FastReader / PrintWriter → FastIO（fread / fwrite 缓冲），语义对齐

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 701;

struct Node {
	int v;
	int i;
};

bool NodeCmp(Node &a, Node &b) {
	return a.v != b.v ? a.v < b.v : a.i < b.i;
}

int n, m;

int arr[MAXN];

// (数值、位置)
Node sortv[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

// 树状数组，为了快速生成pre数组和suf数组
int tree[MAXN];

// pre[i] : 从所在块最左位置到i位置，有多少逆序对
int pre[MAXN];

// suf[i] : 从i位置到所在块最右位置，有多少逆序对
int suf[MAXN];

// cnt[i][j] : 前i块里<=j的数字个数
int cnt[MAXB][MAXN];

// dp[i][j] : 从第i块到第j块有多少逆序对
long long dp[MAXB][MAXB];

void init() {
	memset(tree, 0, sizeof(tree));
	memset(pre, 0, sizeof(pre));
	memset(suf, 0, sizeof(suf));
	memset(cnt, 0, sizeof(cnt));
	memset(dp, 0, sizeof(dp));
}

int lowbit(int i) {
	return i & -i;
}

void add(int i, int v) {
	while (i <= n) {
		tree[i] += v;
		i += lowbit(i);
	}
}

int sum(int i) {
	int ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

// 更靠左的第x块，从xl到xr范围上，选第一个数
// 更靠右的第y块，从yl到yr范围上，选第二个数
// x和y可以相等，但是xl..xr需要在yl..yr的左侧
// 返回逆序对数量
int f(int x, int xl, int xr, int y, int yl, int yr) {
	int ans = 0;
	for (int p1 = bl[x], p2 = bl[y] - 1, c = 0; p1 <= br[x]; p1++) {
		if (xl <= sortv[p1].i && sortv[p1].i <= xr) {
			while (p2 + 1 <= br[y] && sortv[p1].v > sortv[p2 + 1].v) {
				p2++;
				if (yl <= sortv[p2].i && sortv[p2].i <= yr) {
					c++;
				}
			}
			ans += c;
		}
	}
	return ans;
}

long long query(int l, int r) {
	long long ans = 0;
	int lb = bi[l];
	int rb = bi[r];
	if (lb == rb) {
		if (l == bl[lb]) {
			ans = pre[r];
		} else {
			ans = pre[r] - pre[l - 1] - f(lb, bl[lb], l - 1, lb, l, r);
		}
	} else {
		// 左散块[l..]内部逆序对 + 右散块[..r]内部逆序对 + 左散块 结合 右散块 的逆序对
		ans = suf[l] + pre[r] + f(lb, l, br[lb], rb, bl[rb], r);
		// 左散块中的arr[i]，作为第一个数
		// 中间整块中的某个数字，作为第二个数
		// 计算这样的逆序对数量
		// 注意因为题目给定的是排列！所以如下这么写没问题
		for (int i = l; i <= br[lb]; i++) {
			ans += cnt[rb - 1][arr[i]] - cnt[lb][arr[i]];
		}
		// 中间整块中的某个数字，作为第一个数
		// 右散块中的arr[i]，作为第二个数
		// 计算这样的逆序对数量
		for (int i = bl[rb]; i <= r; i++) {
			ans += br[rb - 1] - bl[lb + 1] + 1 - (cnt[rb - 1][arr[i]] - cnt[lb][arr[i]]);
		}
		// 中间整块的逆序对
		ans += dp[lb + 1][rb - 1];
	}
	return ans;
}

// 注意调整块长
void prepare() {
	blen = std::max(1, (int) std::sqrt(n / 4));
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
	}
	for (int i = 1; i <= n; i++) {
		sortv[i].v = arr[i];
		sortv[i].i = i;
	}
	for (int i = 1; i <= bnum; i++) {
		std::sort(sortv + bl[i], sortv + br[i] + 1, NodeCmp);
	}
	for (int i = 1; i <= bnum; i++) {
		for (int j = bl[i]; j <= br[i]; j++) {
			cnt[i][arr[j]]++;
			if (j != bl[i]) {
				pre[j] = pre[j - 1] + sum(n) - sum(arr[j]);
			}
			add(arr[j], 1);
		}
		for (int j = bl[i]; j <= br[i]; j++) {
			add(arr[j], -1);
		}
		for (int j = br[i]; j >= bl[i]; j--) {
			if (j != br[i]) {
				suf[j] = suf[j + 1] + sum(arr[j]);
			}
			add(arr[j], 1);
		}
		for (int j = bl[i]; j <= br[i]; j++) {
			add(arr[j], -1);
		}
		int tmp = 0;
		for (int j = 1; j <= n; j++) {
			tmp += cnt[i][j];
			cnt[i][j] = tmp + cnt[i - 1][j];
		}
	}
	for (int l = bnum; l >= 1; l--) {
		dp[l][l] = pre[br[l]];
		for (int r = l + 1; r <= bnum; r++) {
			dp[l][r] = dp[l + 1][r] + dp[l][r - 1] - dp[l + 1][r - 1] + f(l, bl[l], br[l], r, bl[r], br[r]);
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

	void writeLong(long long x) {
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
	FastIO io;
	n = io.nextInt();
	m = io.nextInt();
	init();
	for (int i = 1; i <= n; i++) {
		arr[i] = io.nextInt();
	}
	prepare();
	long long lastAns = 0;
	for (int i = 1, l, r; i <= m; i++) {
		l = io.nextInt();
		r = io.nextInt();
		l = (int) (lastAns ^ l);
		r = (int) (lastAns ^ r);
		lastAns = query(l, r);
		io.writeLong(lastAns);
		io.writeByte('\n');
	}
	io.flush();
	return 0;
}

#endif