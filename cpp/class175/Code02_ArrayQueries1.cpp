// 数组查询，java版
// 给定一个长度为n的数组arr，接下来有q条查询，查询格式如下
// 查询 p k : p 不断变成 p + arr[p] + k，直到 p > n 停止，打印操作次数
// 1 <= n、q <= 10 ^ 5
// 1 <= arr[i] <= n
// 测试链接 : https://www.luogu.com.cn/problem/CF797E
// 测试链接 : https://codeforces.com/problemset/problem/797/E
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白、支持负号
// 2）Java 的 int[][] dp 换成 C++ 的 int dp[MAXN][MAXB]，160MB 放在 BSS，不要开在栈上
// 3）Math.sqrt 换成 std::sqrt，显式转 double 再转 int，避免 -Wextra 警告
// 4）dp 的递推式和 java 版逐行一致，下标 p + arr[p] + k 由越界判断兜住

#include <cstdio>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 401;

int n, q, blen;

int arr[MAXN];

// dp[p][k] : 从 p 出发、步长为 k 时还要跳几次（只对 k <= blen 预处理）
int dp[MAXN][MAXB];

int query(int p, int k) {
	if (k <= blen) {
		return dp[p][k];
	}
	int ans = 0;
	while (p <= n) {
		ans++;
		p += arr[p] + k;
	}
	return ans;
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	for (int p = n; p >= 1; p--) {
		for (int k = 1; k <= blen; k++) {
			dp[p][k] = 1 + (p + arr[p] + k > n ? 0 : dp[p + arr[p] + k][k]);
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
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	prepare();
	q = in.nextInt();
	for (int i = 1, p, k; i <= q; i++) {
		p = in.nextInt();
		k = in.nextInt();
		std::printf("%d\n", query(p, k));
	}
	return 0;
}

#endif
