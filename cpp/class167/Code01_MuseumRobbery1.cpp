// 博物馆劫案，java版 -> C++17版（一版：手写 FastReader + printf 输出）
// 给定n件商品，商品有价值v和重量w，1~n号商品加入集合s
// 接下来有q个操作，每种操作是如下三种类型中的一种
// 操作 1 x y : 集合s中增加价值x、重量y的商品，商品编号自增得到
// 操作 2 x   : 集合s中删除编号为x的商品，删除时保证x号商品存在
// 操作 3     : 查询当前的f(s)
// 定义a(s, m) = 集合s中，挑选商品总重量<=m，能获得的最大价值
// 给定正数k、BAS、MOD，定义f(s) = ∑(m = 1...k) (a(s, m) * BAS的m-1次方 % MOD)
// 1 <= n <= 5 * 10^3    1 <= q <= 3 * 10^4
// 1 <= k、每件商品重量 <= 10^3    1 <= 每件商品价值 <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/CF601E
// 测试链接 : https://codeforces.com/problemset/problem/601/E

#include <cstdio>
#include <cstring>
#include <algorithm>

const int MAXN = 40001;
const int MAXQ = 30001;
const int MAXK = 1001;
const int MAXT = 1000001;
const int DEEP = 20;
const long long BAS = 10000019LL;
const long long MOD = 1000000007LL;
int n, k, q;

int v[MAXN];
int w[MAXN];

int op[MAXQ];
int x[MAXQ];
int y[MAXQ];

// 第i号商品的生效时间段，从from[i]持续到to[i]
int from[MAXN];
int to[MAXN];

// 时间轴线段树的区间上挂上生效的商品，价值v，重量w
int head[MAXQ << 2];
int nxt[MAXT];
int tov[MAXT];
int tow[MAXT];
int cnt = 0;

// 动态规划表
long long dp[MAXK];
// 动态规划表的备份
long long backup[DEEP][MAXK];

// 答案
long long ans[MAXQ];

// 读写工具类
const int BUF_SZ = 1 << 20;

struct FastReader {
	char buf[BUF_SZ];
	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			len = (int) fread(buf, 1, BUF_SZ, stdin);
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

FastReader in;

void init() {
	cnt = 0;
	std::fill(head, head + (MAXQ << 2), 0);
	std::fill(dp, dp + MAXK, 0);
	std::fill(ans, ans + MAXQ, 0);
	for (int i = 0; i < DEEP; i++) {
		std::fill(backup[i], backup[i] + MAXK, 0);
	}
}

void clone(long long* a, long long* b) {
	memcpy(a, b, sizeof(long long) * (k + 1));
}

void addEdge(int i, int value, int weight) {
	nxt[++cnt] = head[i];
	tov[cnt] = value;
	tow[cnt] = weight;
	head[i] = cnt;
}

void add(int jobl, int jobr, int jobv, int jobw, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		addEdge(i, jobv, jobw);
	} else {
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			add(jobl, jobr, jobv, jobw, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobv, jobw, mid + 1, r, i << 1 | 1);
		}
	}
}

void dfs(int l, int r, int i, int dep) {
	clone(backup[dep], dp);
	for (int e = head[i]; e > 0; e = nxt[e]) {
		int value = tov[e];
		int weight = tow[e];
		for (int j = k; j >= weight; j--) {
			dp[j] = std::max(dp[j], dp[j - weight] + value);
		}
	}
	if (l == r) {
		if (op[l] == 3) {
			long long ret = 0;
			long long base = 1;
			for (int j = 1; j <= k; j++) {
				ret = (ret + dp[j] * base) % MOD;
				base = (base * BAS) % MOD;
			}
			ans[l] = ret;
		}
	} else {
		int mid = (l + r) >> 1;
		dfs(l, mid, i << 1, dep + 1);
		dfs(mid + 1, r, i << 1 | 1, dep + 1);
	}
	clone(dp, backup[dep]);
}

void prepare() {
	for (int i = 1; i <= n; i++) {
		from[i] = 1;
		to[i] = q;
	}
	for (int i = 1; i <= q; i++) {
		if (op[i] == 1) {
			n++;
			v[n] = x[i];
			w[n] = y[i];
			from[n] = i;
			to[n] = q;
		} else if (op[i] == 2) {
			to[x[i]] = i - 1;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (from[i] <= to[i]) {
			add(from[i], to[i], v[i], w[i], 1, q, 1);
		}
	}
}

#ifndef NO_MAIN
int main() {
	init();
	n = in.nextInt();
	k = in.nextInt();
	for (int i = 1; i <= n; i++) {
		v[i] = in.nextInt();
		w[i] = in.nextInt();
	}
	q = in.nextInt();
	for (int i = 1; i <= q; i++) {
		op[i] = in.nextInt();
		if (op[i] == 1) {
			x[i] = in.nextInt();
			y[i] = in.nextInt();
		} else if (op[i] == 2) {
			x[i] = in.nextInt();
		}
	}
	prepare();
	dfs(1, q, 1, 1);
	for (int i = 1; i <= q; i++) {
		if (op[i] == 3) {
			printf("%lld\n", ans[i]);
		}
	}
	return 0;
}

#endif
