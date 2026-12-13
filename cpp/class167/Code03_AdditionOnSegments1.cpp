// 打印所有合法数，java版 -> C++17版（一版：手写位图 + 手写 FastReader）
// 一个长度为n的序列，一开始所有值都是0
// 一共有q条操作，每条操作为 l r k : 序列[l..r]范围上，每个数字加k
// 你可以随意选择操作来执行，但是每条操作只能执行一次
// 如果你能让序列中的最大值正好为v，那么v就算一个合法数
// 打印1~n范围内有多少合法数，并且从小到大打印所有的合法数
// 1 <= k <= n、q <= 10^4
// 测试链接 : https://www.luogu.com.cn/problem/CF981E
// 测试链接 : https://codeforces.com/problemset/problem/981/E

#include <cstdio>
#include <algorithm>

const int MAXN = 10001;
const int MAXT = 500001;
const int BIT = 10000;
const int DEEP = 20;
const int INT_BIT = 32;
const int LEN = BIT / INT_BIT + 1;
int n, q;

int head[MAXN << 2];
int nxt[MAXT];
int to[MAXT];
int cnt = 0;

unsigned int tmp[LEN];
unsigned int dp[LEN];
unsigned int backup[DEEP][LEN];
unsigned int ans[LEN];

// 读写工具类
const int BUF_SZ = 1 << 20;

struct FastReader {
	char buf[BUF_SZ];
	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			len = (int) fread(buf, 1, BUF_SZ, stdin);
			ptr = 0;
			if (len <= 0) {
				return -1;
			}
		}
		return buf[ptr++];
	}

	int nextInt() {
		int c;
		do {
			c = readByte();
		} while (c <= ' ' && c != -1);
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
};

FastReader in;

// 清空
void clear(unsigned int* bitset) {
	for (int i = 0; i < LEN; i++) {
		bitset[i] = 0;
	}
}

// 位图set1 拷贝 位图set2
void clone(unsigned int* set1, unsigned int* set2) {
	for (int i = 0; i < LEN; i++) {
		set1[i] = set2[i];
	}
}

// 返回位图第i位的状态
int getBit(unsigned int* bitset, int i) {
	return (int) ((bitset[i / INT_BIT] >> (i % INT_BIT)) & 1u);
}

// 第i位的状态设置成v
void setBit(unsigned int* bitset, int i, int v) {
	if (v == 0) {
		bitset[i / INT_BIT] &= ~(1u << (i % INT_BIT));
	} else {
		bitset[i / INT_BIT] |= 1u << (i % INT_BIT);
	}
}

// 位图set1 或 位图set2
void bitOr(unsigned int* set1, unsigned int* set2) {
	for (int i = 0; i < LEN; i++) {
		set1[i] |= set2[i];
	}
}

// 位图ret 变成 位图bitset左移move位的状态
// 不使用一位一位拷贝的方式，因为太慢了
// 采用整块左移的方式，这样比较快
void bitLeft(unsigned int* ret, unsigned int* bitset, int move) {
	clear(ret);
	if (move > BIT) {
		return;
	}
	if (move <= 0) {
		clone(ret, bitset);
		return;
	}
	int shift = move / INT_BIT;
	int offset = move % INT_BIT;
	if (offset == 0) {
		for (int i = LEN - 1, j = i - shift; j >= 0; i--, j--) {
			ret[i] = bitset[j];
		}
	} else {
		int carry = INT_BIT - offset;
		unsigned int high, low;
		for (int i = LEN - 1; i > shift; i--) {
			high = bitset[i - shift] << offset;
			low = bitset[i - shift - 1] >> carry;
			ret[i] = high | low;
		}
		ret[shift] = bitset[0] << offset;
	}
	// 最高位BIT到最低位0，一共BIT+1个有效位
	// 其他更高位信息需要清空，rest就是有多少无效的更高位
	int rest = LEN * INT_BIT - (BIT + 1);
	if (rest > 0) {
		ret[LEN - 1] &= (1u << (INT_BIT - rest)) - 1u;
	}
}

void init() {
	cnt = 0;
	std::fill(head, head + (MAXN << 2), 0);
	clear(dp);
	clear(ans);
	for (int i = 0; i < DEEP; i++) {
		clear(backup[i]);
	}
}

void addEdge(int i, int v) {
	nxt[++cnt] = head[i];
	to[cnt] = v;
	head[i] = cnt;
}

void add(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		addEdge(i, jobv);
	} else {
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			add(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
	}
}

void dfs(int l, int r, int i, int dep) {
	clone(backup[dep], dp);
	for (int e = head[i]; e > 0; e = nxt[e]) {
		bitLeft(tmp, dp, to[e]);
		bitOr(dp, tmp);
	}
	if (l == r) {
		bitOr(ans, dp);
	} else {
		int mid = (l + r) >> 1;
		dfs(l, mid, i << 1, dep + 1);
		dfs(mid + 1, r, i << 1 | 1, dep + 1);
	}
	clone(dp, backup[dep]);
}

#ifndef NO_MAIN
int main() {
	init();
	n = in.nextInt();
	q = in.nextInt();
	for (int i = 1; i <= q; i++) {
		int l = in.nextInt();
		int r = in.nextInt();
		int k = in.nextInt();
		add(l, r, k, 1, n, 1);
	}
	setBit(dp, 0, 1);
	dfs(1, n, 1, 1);
	int ansCnt = 0;
	for (int i = 1; i <= n; i++) {
		if (getBit(ans, i) == 1) {
			ansCnt++;
		}
	}
	printf("%d\n", ansCnt);
	for (int i = 1; i <= n; i++) {
		if (getBit(ans, i) == 1) {
			printf("%d ", i);
		}
	}
	printf("\n");
	return 0;
}

#endif
