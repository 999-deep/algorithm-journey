// 美味，java版
// 给定一个长度为n的数组arr，一共有m条查询，查询格式如下
// b x l r : 从arr[l..r]中选一个数字，希望b ^ (该数字 + x)的值最大，打印这个值
// 1 <= n <= 2 * 10^5
// 1 <= m <= 10^5
// 0 <= arr[i]、b、x < 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3293
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）left / right 与 std::left / std::right 同名，改名为 ls / rs；size 改名为 siz，含义不变
// 2）Java 的 StreamTokenizer 换成 fread 手写的 FastReader，整型语义一致

#include <cstdio>

const int MAXN = 200001;

const int MAXT = 4000001;

const int BIT = 18;

int n, m, s;

int arr[MAXN];

// 可持久化线段树需要
int root[MAXN];

int ls[MAXT];

int rs[MAXT];

int siz[MAXT];

int cnt;

// 读写工具类，对应 java 的 StreamTokenizer
struct FastReader {
	static const int BUFFER_SIZE = 1 << 16;
	unsigned char buffer[BUFFER_SIZE];
	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			ptr = 0;
			len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
			if (len <= 0) {
				return -1;
			}
		}
		return buffer[ptr++];
	}

	static bool isWhitespace(int b) {
		return b == ' ' || b == '\n' || b == '\r' || b == '\t';
	}

	int nextInt() {
		int b = readByte();
		while (isWhitespace(b)) {
			b = readByte();
		}
		bool minus = false;
		if (b == '-') {
			minus = true;
			b = readByte();
		}
		int num = 0;
		while (!isWhitespace(b) && b != -1) {
			num = num * 10 + (b - '0');
			b = readByte();
		}
		return minus ? -num : num;
	}
};

int build(int l, int r) {
	int rt = ++cnt;
	siz[rt] = 0;
	if (l < r) {
		int mid = (l + r) / 2;
		ls[rt] = build(l, mid);
		rs[rt] = build(mid + 1, r);
	}
	return rt;
}

int insert(int jobi, int l, int r, int i) {
	int rt = ++cnt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	siz[rt] = siz[i] + 1;
	if (l < r) {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[rt] = insert(jobi, l, mid, ls[rt]);
		} else {
			rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
		}
	}
	return rt;
}

// 值域l~r上，i和j两个版本的差，落在jobl~jobr范围内的数字个数
int query(int jobl, int jobr, int l, int r, int u, int v) {
	if (jobr < l || jobl > r) {
		return 0;
	}
	if (jobl <= l && r <= jobr) {
		return siz[v] - siz[u];
	}
	int mid = (l + r) / 2;
	int ans = 0;
	if (jobl <= mid) {
		ans += query(jobl, jobr, l, mid, ls[u], ls[v]);
	}
	if (jobr > mid) {
		ans += query(jobl, jobr, mid + 1, r, rs[u], rs[v]);
	}
	return ans;
}

void prepare() {
	cnt = 0;
	s = 0;
	for (int i = 1; i <= n; i++) {
		s = arr[i] > s ? arr[i] : s;
	}
	root[0] = build(0, s);
	for (int i = 1; i <= n; i++) {
		root[i] = insert(arr[i], 0, s, root[i - 1]);
	}
}

int compute(int b, int x, int l, int r) {
	int best = 0;
	for (int i = BIT; i >= 0; i--) {
		if (((b >> i) & 1) == 1) {
			if (query(best - x, best + (1 << i) - 1 - x, 0, s, root[l - 1], root[r]) == 0) {
				best += 1 << i;
			}
		} else {
			if (query(best + (1 << i) - x, best + (1 << (i + 1)) - 1 - x, 0, s, root[l - 1], root[r]) != 0) {
				best += 1 << i;
			}
		}
	}
	return best ^ b;
}

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	prepare();
	for (int i = 1, b, x, l, r; i <= m; i++) {
		b = in.nextInt();
		x = in.nextInt();
		l = in.nextInt();
		r = in.nextInt();
		printf("%d\n", compute(b, x, l, r));
	}
	return 0;
}

#endif