// 最小公倍数，java版
// 有n个点组成的无向图，依次给出m条无向边，每条边都有边权，并且边权很特殊
// u v a b : u到v的边，边权 = 2的a次方 * 3的b次方
// 接下来有q条查询，每条查询的格式如下
// u v a b : 从u出发可以随意选择边到达v，打印是否存在一条路径，满足如下条件
//           路径上所有边权的最小公倍数 = 2的a次方 * 3的b次方
// 1 <= n、q <= 5 * 10^4
// 1 <= m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3247
//
// C++ 移植说明：
// 1）原 Java 的 FastReader 换成等价的 fread ReaderWriter，接口 nextInt() 不变
// 2）union 是 C++ 关键字，改名 Union；手写双指针快排 sort 改名 sortIdx
// 3）blen 用和 Java 一样的整数 log2n 计算：log2n = 满足 (1<<log2n) > (n>>1) 的最小值
// 4）ans 是跨块量，用 init() 复位

#include <cstdio>
#include <cstring>
#include <cmath>
#include <algorithm>

const int MAXN = 50001;
const int MAXM = 100001;
const int MAXQ = 50001;

int n, m, q;
int blen, bnum;

int eu[MAXM];
int ev[MAXM];
int ea[MAXM];
int eb[MAXM];

int qu[MAXQ];
int qv[MAXQ];
int qa[MAXQ];
int qb[MAXQ];

int edge[MAXM];
int query[MAXQ];

int cur[MAXQ];
int cursiz = 0;

// 可撤销并查集
// fa、siz：连通性
// maxa、maxb：一个块内边权的最大指数
int fa[MAXN];
int siz[MAXN];
int maxa[MAXN];
int maxb[MAXN];
// rollback 按 MAXM 开：前缀边只进不撤，一条查询里前缀部分的 Union 最多 l-1 次（<= m = 1e5），
// 按 MAXN(50001) 开在 m 接近 1e5 时会越界（原 Java 稿也是 MAXN，属潜在越界，这里加保险）
int rollback[MAXM][5];
int opsize = 0;

bool ans[MAXQ];

// idx[l..r]都是编号，编号根据val[编号]的值从小到大排序，手写双指针快排
void sortIdx(int* idx, int* val, int l, int r) {
	if (l >= r) return;
	int i = l, j = r, pivot = val[idx[(l + r) >> 1]], tmp;
	while (i <= j) {
		while (val[idx[i]] < pivot) i++;
		while (val[idx[j]] > pivot) j--;
		if (i <= j) {
			tmp = idx[i]; idx[i] = idx[j]; idx[j] = tmp;
			i++; j--;
		}
	}
	sortIdx(idx, val, l, j);
	sortIdx(idx, val, i, r);
}

void build() {
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		siz[i] = 1;
		maxa[i] = -1;
		maxb[i] = -1;
	}
}

int find(int x) {
	while (x != fa[x]) {
		x = fa[x];
	}
	return x;
}

void Union(int x, int y, int a, int b) {
	int fx = find(x);
	int fy = find(y);
	if (siz[fx] < siz[fy]) {
		int tmp = fx; fx = fy; fy = tmp;
	}
	rollback[++opsize][0] = fx;
	rollback[opsize][1] = fy;
	rollback[opsize][2] = siz[fx];
	rollback[opsize][3] = maxa[fx];
	rollback[opsize][4] = maxb[fx];
	if (fx != fy) {
		fa[fy] = fx;
		siz[fx] += siz[fy];
	}
	maxa[fx] = std::max(std::max(maxa[fx], maxa[fy]), a);
	maxb[fx] = std::max(std::max(maxb[fx], maxb[fy]), b);
}

void undo() {
	for (int fx, fy; opsize > 0; opsize--) {
		fx = rollback[opsize][0];
		fy = rollback[opsize][1];
		fa[fy] = fy;
		siz[fx] = rollback[opsize][2];
		maxa[fx] = rollback[opsize][3];
		maxb[fx] = rollback[opsize][4];
	}
}

bool check(int x, int y, int a, int b) {
	int fx = find(x);
	int fy = find(y);
	return fx == fy && maxa[fx] == a && maxb[fx] == b;
}

void compute(int l, int r) {
	// 重要剪枝
	// 保证每条查询只在一个边的序列块中处理
	cursiz = 0;
	for (int i = 1; i <= q; i++) {
		if (ea[edge[l]] <= qa[query[i]] && (r + 1 > m || qa[query[i]] < ea[edge[r + 1]])) {
			cur[++cursiz] = query[i];
		}
	}
	if (cursiz > 0) {
		// 重建并查集，目前没有任何连通性
		build();
		// 本题直接排序能通过，就不写归并了
		sortIdx(edge, eb, 1, l - 1);
		for (int i = 1, j = 1; i <= cursiz; i++) {
			while (j < l && eb[edge[j]] <= qb[cur[i]]) {
				Union(eu[edge[j]], ev[edge[j]], ea[edge[j]], eb[edge[j]]);
				j++;
			}
			opsize = 0;
			for (int k = l; k <= r; k++) {
				if (ea[edge[k]] <= qa[cur[i]] && eb[edge[k]] <= qb[cur[i]]) {
					Union(eu[edge[k]], ev[edge[k]], ea[edge[k]], eb[edge[k]]);
				}
			}
			ans[cur[i]] = check(qu[cur[i]], qv[cur[i]], qa[cur[i]], qb[cur[i]]);
			undo();
		}
	}
}

void prepare() {
	int log2n = 0;
	while ((1 << log2n) <= (n >> 1)) {
		log2n++;
	}
	blen = std::max(1, (int) sqrt((double) m * log2n));
	bnum = (m + blen - 1) / blen;
	sortIdx(edge, ea, 1, m);
	sortIdx(query, qb, 1, q);
}

// 复位跨块累加的信息，n、m、q 与各数组要先读入
void init() {
	opsize = 0;
	cursiz = 0;
	memset(ans, 0, sizeof(bool) * (q + 1));
}

// 读写工具类
struct ReaderWriter {

	static const int BUFFER_SIZE = 1 << 16;

	char inBuf[BUFFER_SIZE];
	int bId, bSize;

	ReaderWriter() : bId(0), bSize(0) {
	}

	int read() {
		if (bId == bSize) {
			bSize = (int) std::fread(inBuf, 1, BUFFER_SIZE, stdin);
			bId = 0;
			if (bSize <= 0) {
				return -1;
			}
		}
		return (unsigned char) inBuf[bId++];
	}

	int nextInt() {
		int s = 0;
		int c = read();
		while (c <= ' ') {
			if (c == -1) {
				return -1;
			}
			c = read();
		}
		bool neg = (c == '-');
		if (neg) {
			c = read();
		}
		while (c >= '0' && c <= '9') {
			s = s * 10 + (c - '0');
			c = read();
		}
		return neg ? -s : s;
	}
};

#ifndef NO_MAIN

int main() {
	ReaderWriter io;
	n = io.nextInt();
	m = io.nextInt();
	for (int i = 1; i <= m; i++) {
		eu[i] = io.nextInt();
		ev[i] = io.nextInt();
		ea[i] = io.nextInt();
		eb[i] = io.nextInt();
		edge[i] = i;
	}
	q = io.nextInt();
	for (int i = 1; i <= q; i++) {
		qu[i] = io.nextInt();
		qv[i] = io.nextInt();
		qa[i] = io.nextInt();
		qb[i] = io.nextInt();
		query[i] = i;
	}
	init();
	prepare();
	for (int i = 1, l, r; i <= bnum; i++) {
		l = (i - 1) * blen + 1;
		r = std::min(i * blen, m);
		compute(l, r);
	}
	for (int i = 1; i <= q; i++) {
		printf("%s\n", ans[i] ? "Yes" : "No");
	}
	return 0;
}

#endif
