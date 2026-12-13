// 初始化，java版
// 给定一个长度为n的数组arr，接下来有m条操作，操作格式如下
// 操作 1 x y z : 从arr[y]开始，下标每次+x，所有相应位置的数都+z，题目保证 y <= x
// 操作 2 x y   : 打印arr[x..y]的累加和，答案对1000000007取余
// 1 <= n、m <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P5309
// java实现的逻辑一定是正确的，但是本题卡常，无法通过所有测试用例
// 想通过用C++实现，本节课Code04_Initialization2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白
// 2）Java 的 long[][] 换成 C++ 的 long long pre[suf][MAXB][MAXB]，两层都只到 blen
// 3）Math.sqrt / Math.min 换成 std::sqrt / std::min，sqrt 显式转 double 再转 int
// 4）pre[x][x] % MOD * num 的括号别省：先取模再乘，否则 num 一乘就溢出

#include <cstdio>
#include <cmath>
#include <algorithm>

const int MAXN = 200001;

const int MAXB = 501;

const int MOD = 1000000007;

int n, m;

// pre[x][t] : 步长为 x 的小操作里，首项 y <= t 的那些操作给的 z 之和（对 t 的前缀）
// suf[x][t] : 步长为 x 的小操作里，首项 y >= t 的那些操作给的 z 之和（对 t 的后缀）
long long pre[MAXB][MAXB];

long long suf[MAXB][MAXB];

long long arr[MAXN];

long long sum[MAXB];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

void add(int x, int y, long long z) {
	if (x <= blen) {
		for (int i = y; i <= x; i++) {
			pre[x][i] += z;
		}
		for (int i = y; i >= 1; i--) {
			suf[x][i] += z;
		}
	} else {
		for (int i = y; i <= n; i += x) {
			arr[i] += z;
			sum[bi[i]] += z;
		}
	}
}

long long querySum(int l, int r) {
	int lb = bi[l], rb = bi[r];
	long long ans = 0;
	if (lb == rb) {
		for (int i = l; i <= r; i++) {
			ans += arr[i];
		}
	} else {
		for (int i = l; i <= br[lb]; i++) {
			ans += arr[i];
		}
		for (int i = bl[rb]; i <= r; i++) {
			ans += arr[i];
		}
		for (int b = lb + 1; b <= rb - 1; b++) {
			ans += sum[b];
		}
	}
	return ans;
}

long long query(int l, int r) {
	long long ans = querySum(l, r);
	for (int x = 1, lth, rth, num; x <= blen; x++) {
		lth = (l - 1) / x + 1;
		rth = (r - 1) / x + 1;
		num = rth - lth - 1;
		if (lth == rth) {
			ans = ans + pre[x][(r - 1) % x + 1] - pre[x][(l - 1) % x];
		} else {
			ans = ans + suf[x][(l - 1) % x + 1] + pre[x][x] % MOD * num + pre[x][(r - 1) % x + 1];
		}
	}
	return ans % MOD;
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int b = 1; b <= bnum; b++) {
		bl[b] = (b - 1) * blen + 1;
		br[b] = std::min(b * blen, n);
		for (int i = bl[b]; i <= br[b]; i++) {
			sum[b] += arr[i];
		}
	}
}

// 快读，语义和 Java 的 FastReader 一致
struct FastReader {
	static const int BUFSIZE = 1 << 20;

	char buf[BUFSIZE];

	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			len = (int) std::fread(buf, 1, BUFSIZE, stdin);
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

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	prepare();
	for (int i = 1, op, x, y, z; i <= m; i++) {
		op = in.nextInt();
		x = in.nextInt();
		y = in.nextInt();
		if (op == 1) {
			z = in.nextInt();
			add(x, y, z);
		} else {
			std::printf("%lld\n", query(x, y));
		}
	}
	return 0;
}

#endif
