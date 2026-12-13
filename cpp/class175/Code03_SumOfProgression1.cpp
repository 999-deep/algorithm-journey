// 等差数列求和，java版
// 一共有t组测试，每组测试遵循同样的设定
// 给定一个长度为n的数组arr，接下来有q条查询，查询格式如下
// 查询 s d k : arr[s]作为第1项、arr[s + 1d]作为第2项、arr[s + 2d]作为第3项...
//             每项的值 * 项的编号，一共k项都累加起来，打印累加和
// 1 <= n <= 10^5
// 1 <= q <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1921F
// 测试链接 : https://codeforces.com/problemset/problem/1921/F
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白、支持负号
// 2）Java 的 long[][] 换成 C++ 的 long long f[g][MAXN]，两张表合计约 640MB BSS
// 3）Math.sqrt 换成 std::sqrt，显式转 double 再转 int，避免 -Wextra 警告
// 4）算贡献时 arr 是 int、编号是 int，必须写成 1LL * arr[..] * i，别让 int 先乘

#include <cstdio>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 401;

int t, n, q, blen;

int arr[MAXN];

// f[d][i] : 从 i 出发、步长 d 的一条链上的 arr 之和
// g[d][i] : 同一条链上，第 j 项乘 j 之和（j 从 1 开始）
long long f[MAXB][MAXN];

long long g[MAXB][MAXN];

long long query(int s, int d, int k) {
	long long ans = 0;
	if (d <= blen) {
		ans = g[d][s];
		if (s + d * k <= n) {
			ans = ans - g[d][s + d * k] - f[d][s + d * k] * k;
		}
	} else {
		for (int i = 1; i <= k; i++) {
			ans += 1LL * arr[s + (i - 1) * d] * i;
		}
	}
	return ans;
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	for (int d = 1; d <= blen; d++) {
		for (int i = n; i >= 1; i--) {
			f[d][i] = arr[i] + (i + d > n ? 0 : f[d][i + d]);
		}
	}
	for (int d = 1; d <= blen; d++) {
		for (int i = n; i >= 1; i--) {
			g[d][i] = f[d][i] + (i + d > n ? 0 : g[d][i + d]);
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
	t = in.nextInt();
	for (int c = 1; c <= t; c++) {
		n = in.nextInt();
		q = in.nextInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = in.nextInt();
		}
		prepare();
		for (int i = 1, s, d, k; i <= q; i++) {
			s = in.nextInt();
			d = in.nextInt();
			k = in.nextInt();
			std::printf("%lld\n", query(s, d, k));
		}
	}
	return 0;
}

#endif
