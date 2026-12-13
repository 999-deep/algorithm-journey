// 教主的魔法，java版
// 给定一个长度为n的数组arr，接下来有m条操作，每条操作是如下两种类型中的一种
// 操作 A l r v : 打印arr[l..r]范围上>=v的数字个数
// 操作 M l r v : 把arr[l..r]范围上每个值都加上v
// 1 <= n <= 10^6
// 1 <= m <= 3000
// 1 <= 数组中的值 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P2801
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读，另外加一个 nextChar 读 'A' / 'M'
// 2）整块加的偏移记在 lazy 里，块内 sortv 保留「没加过 lazy 的原始值」，
//    所以查询整块时要把阈值先减掉 lazy[i]，写法与 Java 完全一致
// 3）零散块改完以后，重建整块的 sortv（arr 里是真实值，lazy 不参与）

#include <cstdio>
#include <cmath>
#include <algorithm>

const int MAXN = 1000001;

const int MAXB = 1001;

int n, m;

int arr[MAXN];

int sortv[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

// 整块加的偏移量
int lazy[MAXB];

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

// i号块上，>=v的数字个数，v 是真实值，要和 sortv 比就得先减掉整块偏移
int getCnt(int i, int v) {
	v -= lazy[i];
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

// 同一块内的零散查询，暴力
int innerQuery(int l, int r, int v) {
	v -= lazy[bi[l]];
	int ans = 0;
	for (int i = l; i <= r; i++) {
		if (arr[i] >= v) {
			ans++;
		}
	}
	return ans;
}

int query(int l, int r, int v) {
	int ans = 0;
	if (bi[l] == bi[r]) {
		ans = innerQuery(l, r, v);
	} else {
		ans += innerQuery(l, br[bi[l]], v);
		ans += innerQuery(bl[bi[r]], r, v);
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			ans += getCnt(i, v);
		}
	}
	return ans;
}

// 同一块内的零散加法：改了真实值，整块 sortv 重建
void innerAdd(int l, int r, int v) {
	for (int i = l; i <= r; i++) {
		arr[i] += v;
	}
	for (int i = bl[bi[l]]; i <= br[bi[l]]; i++) {
		sortv[i] = arr[i];
	}
	std::sort(sortv + bl[bi[l]], sortv + br[bi[l]] + 1);
}

void add(int l, int r, int v) {
	if (bi[l] == bi[r]) {
		innerAdd(l, r, v);
	} else {
		innerAdd(l, br[bi[l]], v);
		innerAdd(bl[bi[r]], r, v);
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			lazy[i] += v;
		}
	}
}

// 快读，语义和 Java 的 FastReader 一致
struct FastReader {
	static const int BUFSIZE = 1 << 16;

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

	// 读一个非空白字符，'A' 或 'M'
	char nextChar() {
		int c;
		do {
			c = readByte();
			if (c == -1) {
				return 0;
			}
		} while (c <= ' ');
		return (char) c;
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
	build();
	char op;
	int l, r, v;
	for (int i = 1; i <= m; i++) {
		op = in.nextChar();
		l = in.nextInt();
		r = in.nextInt();
		v = in.nextInt();
		if (op == 'A') {
			std::printf("%d\n", query(l, r, v));
		} else {
			add(l, r, v);
		}
	}
	return 0;
}

#endif