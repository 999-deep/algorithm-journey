// 哈希冲突，java版
// 给定一个长度为n的数组arr，接下来有m条操作，操作格式如下
// 操作 A x y : 下标 % x == y，符合要求的下标，把对应的值累加起来，打印结果
// 操作 C x y : arr[x]的值改成y
// 1 <= n、m <= 1.5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3396
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白
// 2）Java 的 long[][] dp 换成 C++ 的 long long dp[MAXB][MAXB]，静态数组靠 BSS 零初始化
// 3）Math.sqrt 换成 std::sqrt，显式转 double 再转 int，避免 -Wextra 警告
// 4）nextChar 要的是 token 的最后一个字符，和 Java 版逐字符读到空白为止一致

#include <cstdio>
#include <cmath>

const int MAXN = 150001;

const int MAXB = 401;

int n, m, blen;

int arr[MAXN];

// dp[x][r] : 所有下标 % x == r 的 arr 值之和，只对 x <= blen 预处理
long long dp[MAXB][MAXB];

long long query(int x, int y) {
	if (x <= blen) {
		return dp[x][y];
	}
	long long ans = 0;
	for (int i = y; i <= n; i += x) {
		ans += arr[i];
	}
	return ans;
}

void update(int i, int v) {
	int delta = v - arr[i];
	arr[i] = v;
	for (int x = 1; x <= blen; x++) {
		dp[x][i % x] += delta;
	}
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	for (int x = 1; x <= blen; x++) {
		for (int i = 1; i <= n; i++) {
			dp[x][i % x] += arr[i];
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

	// 跳过空白后，返回这个 token 的最后一个字符
	char nextChar() {
		int c;
		do {
			c = readByte();
			if (c == -1) {
				return 0;
			}
		} while (c <= ' ');
		char ans = 0;
		while (c > ' ') {
			ans = (char) c;
			c = readByte();
		}
		return ans;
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
	char op;
	int x, y;
	for (int i = 1; i <= m; i++) {
		op = in.nextChar();
		x = in.nextInt();
		y = in.nextInt();
		if (op == 'A') {
			std::printf("%lld\n", query(x, y));
		} else {
			update(x, y);
		}
	}
	return 0;
}

#endif
