// 作诗，java版
// 给定一个长度为n的数组arr，接下来有m条操作，每条操作格式如下
// 操作 l r : 打印arr[l..r]范围上，有多少个数出现正偶数次
// 1 <= 所有数值 <= 10^5
// 题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P4135
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读
// 2）不离散化：题目给的数值本身就在 1..c，freq 直接按值开一行
// 3）freq[MAXB][MAXN] 是这道题的空间大头（bnum+1 行 × (c+1) 列），
//    C++ 放 BSS 里，实际只会碰到前 bnum+1 行
// 4）even[i][j] 的预处理复用一份 numCnt，每算完一个 i 就清一次 c 长度

#include <cstdio>
#include <cmath>
#include <algorithm>

const int MAXN = 100001;

const int MAXB = 401;

int n, c, m;

int arr[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

// freq[i][j]表示前i块中j出现的次数
int freq[MAXB][MAXN];

// even[i][j]表示从第i块到第j块，有多少个数出现正偶数次
int even[MAXB][MAXB];

// 数字词频统计
int numCnt[MAXN];

// 返回从l块到r块，数字v的次数
int getCnt(int l, int r, int v) {
	return freq[r][v] - freq[l - 1][v];
}

// 某种数的之前词频是pre，现在如果词频加1
// 返回 出现正偶数次的数字个数 的变化量
int delta(int pre) {
	if (pre == 0) {
		return 0;
	}
	if ((pre & 1) == 0) {
		return -1;
	}
	return 1;
}

void prepare() {
	blen = (int) std::sqrt((double) n);
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
	}
	for (int i = 1; i <= bnum; i++) {
		for (int j = bl[i]; j <= br[i]; j++) {
			freq[i][arr[j]]++;
		}
		for (int j = 1; j <= c; j++) {
			freq[i][j] += freq[i - 1][j];
		}
	}
	for (int i = 1; i <= bnum; i++) {
		for (int j = i; j <= bnum; j++) {
			even[i][j] = even[i][j - 1];
			for (int k = bl[j]; k <= br[j]; k++) {
				even[i][j] += delta(numCnt[arr[k]]);
				numCnt[arr[k]]++;
			}
		}
		for (int j = 1; j <= c; j++) {
			numCnt[j] = 0;
		}
	}
}

int query(int l, int r) {
	int ans = 0;
	if (bi[l] == bi[r]) {
		for (int i = l; i <= r; i++) {
			ans += delta(numCnt[arr[i]]);
			numCnt[arr[i]]++;
		}
		for (int i = l; i <= r; i++) {
			numCnt[arr[i]] = 0;
		}
	} else {
		ans = even[bi[l] + 1][bi[r] - 1];
		// 左边零散部分：整块里的次数 + 已经数过的次数，一起喂给 delta
		for (int i = l; i <= br[bi[l]]; i++) {
			ans += delta(getCnt(bi[l] + 1, bi[r] - 1, arr[i]) + numCnt[arr[i]]);
			numCnt[arr[i]]++;
		}
		// 右边零散部分
		for (int i = bl[bi[r]]; i <= r; i++) {
			ans += delta(getCnt(bi[l] + 1, bi[r] - 1, arr[i]) + numCnt[arr[i]]);
			numCnt[arr[i]]++;
		}
		for (int i = l; i <= br[bi[l]]; i++) {
			numCnt[arr[i]] = 0;
		}
		for (int i = bl[bi[r]]; i <= r; i++) {
			numCnt[arr[i]] = 0;
		}
	}
	return ans;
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
		int c0;
		do {
			c0 = readByte();
		} while (c0 <= ' ' && c0 != -1);
		bool neg = false;
		if (c0 == '-') {
			neg = true;
			c0 = readByte();
		}
		int val = 0;
		while (c0 > ' ' && c0 != -1) {
			val = val * 10 + (c0 - '0');
			c0 = readByte();
		}
		return neg ? -val : val;
	}
};

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	c = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	prepare();
	for (int i = 1, a, b, l, r, lastAns = 0; i <= m; i++) {
		a = (in.nextInt() + lastAns) % n + 1;
		b = (in.nextInt() + lastAns) % n + 1;
		l = std::min(a, b);
		r = std::max(a, b);
		lastAns = query(l, r);
		std::printf("%d\n", lastAns);
	}
	return 0;
}

#endif