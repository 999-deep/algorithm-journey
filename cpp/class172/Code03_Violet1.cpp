// 蒲公英，java版
// 给定一个长度为n的数组arr，接下来有m条操作，每条操作格式如下
// 操作 l r : 打印arr[l..r]范围上的众数，如果有多个众数，打印值最小的
// 1 <= n <= 4 * 10^4
// 1 <= m <= 5 * 10^4
// 1 <= 数组中的值 <= 10^9
// 题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P4168
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读
// 2）先离散化，之后 arr 里存的是排名 1..s，freq / numCnt 都按排名开，省空间
// 3）freq[i][j] 是「前 i 块里排名 j 出现的次数」，二维前缀和，静态数组在 BSS 里
// 4）lower 是「第一个 >= num 的排名」，和 Java 的 lower 完全一致

#include <cstdio>
#include <cmath>
#include <algorithm>

const int MAXN = 40001;

const int MAXB = 201;

int n, m, s;

int arr[MAXN];

// 数字做离散化，sortv[1..s] 是去重后的有序原值
int sortv[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

// freq[i][j]表示前i块中j出现的次数
int freq[MAXB][MAXN];

// mode[i][j]表示从i块到j块中的众数(最小)
int mode[MAXB][MAXB];

// 数字的词频统计
int numCnt[MAXN];

// 第一个 >= num 的排名
int lower(int num) {
	int l = 1, r = s, mid, ans = 0;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (sortv[mid] >= num) {
			ans = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	return ans;
}

// 第 l 块到第 r 块中，排名 v 出现了几次
int getCnt(int l, int r, int v) {
	return freq[r][v] - freq[l - 1][v];
}

void prepare() {
	// 建块
	blen = (int) std::sqrt((double) n);
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
	}
	// 离散化
	for (int i = 1; i <= n; i++) {
		sortv[i] = arr[i];
	}
	std::sort(sortv + 1, sortv + n + 1);
	s = 1;
	for (int i = 2; i <= n; i++) {
		if (sortv[s] != sortv[i]) {
			sortv[++s] = sortv[i];
		}
	}
	for (int i = 1; i <= n; i++) {
		arr[i] = lower(arr[i]);
	}
	// 填好freq
	for (int i = 1; i <= bnum; i++) {
		for (int j = bl[i]; j <= br[i]; j++) {
			freq[i][arr[j]]++;
		}
		for (int j = 1; j <= s; j++) {
			freq[i][j] += freq[i - 1][j];
		}
	}
	// 填好mode
	for (int i = 1; i <= bnum; i++) {
		for (int j = i; j <= bnum; j++) {
			int most = mode[i][j - 1];
			int mostCnt = getCnt(i, j, most);
			for (int k = bl[j]; k <= br[j]; k++) {
				int cur = arr[k];
				int curCnt = getCnt(i, j, cur);
				if (curCnt > mostCnt || (curCnt == mostCnt && cur < most)) {
					most = cur;
					mostCnt = curCnt;
				}
			}
			mode[i][j] = most;
		}
	}
}

int query(int l, int r) {
	int most = 0;
	if (bi[l] == bi[r]) {
		// 同一块，暴力
		for (int i = l; i <= r; i++) {
			numCnt[arr[i]]++;
		}
		for (int i = l; i <= r; i++) {
			if (numCnt[arr[i]] > numCnt[most] || (numCnt[arr[i]] == numCnt[most] && arr[i] < most)) {
				most = arr[i];
			}
		}
		for (int i = l; i <= r; i++) {
			numCnt[arr[i]] = 0;
		}
	} else {
		// 只用两边零散部分的数去挑战中间整块的众数
		for (int i = l; i <= br[bi[l]]; i++) {
			numCnt[arr[i]]++;
		}
		for (int i = bl[bi[r]]; i <= r; i++) {
			numCnt[arr[i]]++;
		}
		most = mode[bi[l] + 1][bi[r] - 1];
		int mostCnt = getCnt(bi[l] + 1, bi[r] - 1, most) + numCnt[most];
		for (int i = l; i <= br[bi[l]]; i++) {
			int cur = arr[i];
			int curCnt = getCnt(bi[l] + 1, bi[r] - 1, cur) + numCnt[cur];
			if (curCnt > mostCnt || (curCnt == mostCnt && cur < most)) {
				most = cur;
				mostCnt = curCnt;
			}
		}
		for (int i = bl[bi[r]]; i <= r; i++) {
			int cur = arr[i];
			int curCnt = getCnt(bi[l] + 1, bi[r] - 1, cur) + numCnt[cur];
			if (curCnt > mostCnt || (curCnt == mostCnt && cur < most)) {
				most = cur;
				mostCnt = curCnt;
			}
		}
		for (int i = l; i <= br[bi[l]]; i++) {
			numCnt[arr[i]] = 0;
		}
		for (int i = bl[bi[r]]; i <= r; i++) {
			numCnt[arr[i]] = 0;
		}
	}
	return sortv[most];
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
	for (int i = 1, a, b, l, r, lastAns = 0; i <= m; i++) {
		a = (in.nextInt() + lastAns - 1) % n + 1;
		b = (in.nextInt() + lastAns - 1) % n + 1;
		l = std::min(a, b);
		r = std::max(a, b);
		lastAns = query(l, r);
		std::printf("%d\n", lastAns);
	}
	return 0;
}

#endif