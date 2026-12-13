// 最少划分，java版
// 给定一个长度为n的数组arr，考虑如下问题的解
// 数组arr划分成若干段子数组，保证每段不同数字的种类 <= k，返回至少划分成几段
// 打印k = 1, 2, 3..n时，所有的答案
// 1 <= arr[i] <= n <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF786C
// 测试链接 : https://codeforces.com/problemset/problem/786/C
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白
// 2）Arrays.fill(ans, 1, n + 1, -1) 换成 std::fill(ans + 1, ans + n + 1, -1)
// 3）blen 用 java 版的口径 sqrt(n * log2n)，log2n 用同一个 while 循环数出来
// 4）query 里的 vis 按「本段用过的位置」清，别 memset 整个数组，否则每次 O(n) 会拖慢

#include <cstdio>
#include <cmath>
#include <algorithm>

const int MAXN = 100001;

int n, blen;

int arr[MAXN];

bool vis[MAXN];

int ans[MAXN];

int query(int limit) {
	int kind = 0, cnt = 0, start = 1;
	for (int i = 1; i <= n; i++) {
		if (!vis[arr[i]]) {
			kind++;
			if (kind > limit) {
				cnt++;
				for (int j = start; j < i; j++) {
					vis[arr[j]] = false;
				}
				start = i;
				kind = 1;
			}
			vis[arr[i]] = true;
		}
	}
	if (kind > 0) {
		cnt++;
		for (int j = start; j <= n; j++) {
			vis[arr[j]] = false;
		}
	}
	return cnt;
}

int jump(int l, int r, int curAns) {
	int find = l;
	while (l <= r) {
		int mid = (l + r) >> 1;
		int check = query(mid);
		if (check < curAns) {
			r = mid - 1;
		} else if (check > curAns) {
			l = mid + 1;
		} else {
			find = mid;
			l = mid + 1;
		}
	}
	return find + 1;
}

void compute() {
	for (int i = 1; i <= blen; i++) {
		ans[i] = query(i);
	}
	for (int i = blen + 1; i <= n; i = jump(i, n, ans[i])) {
		ans[i] = query(i);
	}
}

void prepare() {
	int log2n = 0;
	while ((1 << log2n) <= (n >> 1)) {
		log2n++;
	}
	blen = std::max(1, (int) std::sqrt((double) (n * log2n)));
	std::fill(ans + 1, ans + n + 1, -1);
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
	compute();
	for (int i = 1; i <= n; i++) {
		if (ans[i] == -1) {
			ans[i] = ans[i - 1];
		}
		std::printf("%d ", ans[i]);
	}
	std::printf("\n");
	return 0;
}

#endif
