// 给你一棵树，java版
// 一共有n个节点，给定n-1条边，所有节点连成一棵树
// 树的路径是指，从端点x到端点y的简单路径，k路径是指，路径的节点数正好为k
// 整棵树希望分解成尽量多的k路径，k路径的节点不能复用，所有k路径不要求包含所有点
// 打印k = 1, 2, 3..n时，k路径有最多有几条
// 测试链接 : https://www.luogu.com.cn/problem/CF1039D
// 测试链接 : https://codeforces.com/problemset/problem/1039/D
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白、支持负号
// 2）Arrays.fill(ans, 1, n + 1, -1) 换成 std::fill(ans + 1, ans + n + 1, -1)
// 3）dfs 是递归的，n 到 2 * 10^5 时链状树会压栈，编译要加 "-Wl,--stack,268435456"
// 4）blen 用 java 版的口径 sqrt(n * log2n)，log2n 用同一个 while 循环数出来

#include <cstdio>
#include <cmath>
#include <algorithm>

const int MAXN = 200001;

int n, blen;

int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg = 0;

// fa[i]表示，i节点的父节点编号
// dfnOrder是根据dfn序，依次收集上来的节点编号
int fa[MAXN];

int dfnOrder[MAXN];

int cntd = 0;

// len[i]表示，当前i号节点只能往下走，没分配成路径的最长链的长度
// max1[i]表示，最大值 { len[a], len[b], len[c] ... }，其中a、b、c..是i的子节点
// max2[i]表示，次大值 { len[a], len[b], len[c] ... }，其中a、b、c..是i的子节点
int len[MAXN];

int max1[MAXN];

int max2[MAXN];

int ans[MAXN];

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs(int u, int f) {
	fa[u] = f;
	dfnOrder[++cntd] = u;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		if (to[e] != f) {
			dfs(to[e], u);
		}
	}
}

int query(int k) {
	int cnt = 0;
	for (int i = n, cur, father; i >= 1; i--) {
		cur = dfnOrder[i];
		father = fa[cur];
		if (max1[cur] + max2[cur] + 1 >= k) {
			cnt++;
			len[cur] = 0;
		} else {
			len[cur] = max1[cur] + 1;
		}
		if (len[cur] > max1[father]) {
			max2[father] = max1[father];
			max1[father] = len[cur];
		} else if (len[cur] > max2[father]) {
			max2[father] = len[cur];
		}
	}
	for (int i = 1; i <= n; i++) {
		len[i] = max1[i] = max2[i] = 0;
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
	for (int i = 1, u, v; i < n; i++) {
		u = in.nextInt();
		v = in.nextInt();
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs(1, 0);
	prepare();
	compute();
	for (int i = 1; i <= n; i++) {
		if (ans[i] == -1) {
			ans[i] = ans[i - 1];
		}
		std::printf("%d\n", ans[i]);
	}
	return 0;
}

#endif
