// Give Away，java版
// 给定一个长度为n的数组arr，接下来有m条操作，每条操作是如下两种类型中的一种
// 操作 0 a b c : 打印arr[a..b]范围上>=c的数字个数
// 操作 1 a b   : 把arr[a]的值改成b
// 1 <= n <= 5 * 10^5
// 1 <= m <= 10^5
// 1 <= 数组中的值 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/SP18185
// 测试链接 : https://www.spoj.com/problems/GIVEAWAY
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白、支持负号
// 2）静态数组靠 BSS 零初始化，build() 会把每个位置覆盖，不需要 memset
// 3）块内排序用 std::sort(sortv + l, sortv + r + 1)，等价于 Arrays.sort(sortv, l, r + 1)
// 4）Java 的 Math.sqrt 换成 std::sqrt，显式转 double 再转 int，避免 -Wextra 警告

#include <cstdio>
#include <cmath>
#include <algorithm>

const int MAXN = 500001;

const int MAXB = 1001;

int n, m;

int arr[MAXN];

// 每块的数单独排好序放在自己那一段里，块内查询用二分
int sortv[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

void build() {
	blen = (int) std::sqrt((double) n);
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

// i号块上，>=v的数字个数
int getCnt(int i, int v) {
	int l = bl[i], r = br[i], mid, ans = 0;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (sortv[mid] >= v) {
			ans += r - mid + 1;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	return ans;
}

int query(int l, int r, int v) {
	int ans = 0;
	if (bi[l] == bi[r]) {
		for (int i = l; i <= r; i++) {
			if (arr[i] >= v) {
				ans++;
			}
		}
	} else {
		// 左侧零散部分暴力
		for (int i = l; i <= br[bi[l]]; i++) {
			if (arr[i] >= v) {
				ans++;
			}
		}
		// 右侧零散部分暴力
		for (int i = bl[bi[r]]; i <= r; i++) {
			if (arr[i] >= v) {
				ans++;
			}
		}
		// 中间整块二分
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			ans += getCnt(i, v);
		}
	}
	return ans;
}

void update(int i, int v) {
	int l = bl[bi[i]];
	int r = br[bi[i]];
	arr[i] = v;
	// 整块重抄一遍再排，块大小是 sqrt(n)，可以接受
	for (int j = l; j <= r; j++) {
		sortv[j] = arr[j];
	}
	std::sort(sortv + l, sortv + r + 1);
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
	build();
	m = in.nextInt();
	for (int i = 1, op, a, b, c; i <= m; i++) {
		op = in.nextInt();
		a = in.nextInt();
		b = in.nextInt();
		if (op == 0) {
			c = in.nextInt();
			std::printf("%d\n", query(a, b, c));
		} else {
			update(a, b);
		}
	}
	return 0;
}

#endif