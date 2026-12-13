// 异或最短路，java版 -> C++17版（一版：int[][4] 存事件 + qsort 多关键字排序）
// 一共有n个节点，m条边，每条边有边权
// 接下来有q条操作，每种操作是如下三种类型中的一种
// 操作 1 x y d : 原图中加入，点x到点y，权值为d的边
// 操作 2 x y   : 原图中删除，点x到点y的边
// 操作 3 x y   : 点x到点y，所有路随便走，沿途边权都异或起来，打印能取得的异或最小值
// 保证x < y，并且任意操作后，图连通、无重边、无自环，所有操作均合法
// 1 <= n、m、q <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF938G
// 测试链接 : https://codeforces.com/problemset/problem/938/G

#include <cstdio>
#include <cstdlib>
#include <algorithm>

const int MAXN = 200001;
const int MAXT = 5000001;
const int BIT = 29;
int n, m, q;

// 端点x、端点y、时间点t、边权w
int event[MAXN << 1][4];
int eventCnt;

// 操作记录下来
int op[MAXN];
int x[MAXN];
int y[MAXN];
int d[MAXN];

// 可撤销线性基
int basis[BIT + 1];
int inspos[BIT + 1];
int basiz = 0;

// 带权并查集 + 可撤销并查集
int father[MAXN];
int siz[MAXN];
int eor[MAXN];
int rollback[MAXN][2];
int opsize = 0;

// 时间轴线段树上的区间任务列表
int head[MAXN << 2];
int nxt[MAXT];
int tox[MAXT];
int toy[MAXT];
int tow[MAXT];
int cnt = 0;

// 查询操作的答案
int ans[MAXN];

// 读写工具类
const int BUF_SZ = 1 << 16;

struct FastReader {
	char buf[BUF_SZ];
	int ptr = 0, len = 0;

	bool hasNextByte() {
		if (ptr < len) {
			return true;
		}
		ptr = 0;
		len = (int) fread(buf, 1, BUF_SZ, stdin);
		return len > 0;
	}

	int readByte() {
		if (!hasNextByte()) {
			return -1;
		}
		return buf[ptr++];
	}

	int nextInt() {
		int num = 0;
		int b = readByte();
		while (b == ' ' || b == '\n' || b == '\r' || b == '\t') {
			b = readByte();
		}
		bool minus = false;
		if (b == '-') {
			minus = true;
			b = readByte();
		}
		while (!(b == ' ' || b == '\n' || b == '\r' || b == '\t') && b != -1) {
			num = num * 10 + (b - '0');
			b = readByte();
		}
		return minus ? -num : num;
	}
};

FastReader in;

void init() {
	cnt = 0;
	basiz = 0;
	opsize = 0;
	eventCnt = 0;
	std::fill(head, head + (MAXN << 2), 0);
	std::fill(basis, basis + (BIT + 1), 0);
	std::fill(inspos, inspos + (BIT + 1), 0);
	std::fill(ans, ans + MAXN, 0);
	std::fill(father, father + MAXN, 0);
	std::fill(siz, siz + MAXN, 0);
	std::fill(eor, eor + MAXN, 0);
}

// num插入线性基
void insert(int num) {
	for (int i = BIT; i >= 0; i--) {
		if (((num >> i) & 1) == 1) {
			if (basis[i] == 0) {
				basis[i] = num;
				inspos[basiz++] = i;
				return;
			}
			num ^= basis[i];
		}
	}
}

// num结合线性基，能得到的最小异或值返回
int minEor(int num) {
	for (int i = BIT; i >= 0; i--) {
		num = std::min(num, num ^ basis[i]);
	}
	return num;
}

// 线性基的撤销，让空间大小回到之前的规模
void cancel(int oldsiz) {
	while (basiz > oldsiz) {
		basis[inspos[--basiz]] = 0;
	}
}

// 可撤销并查集找集合代表点
int find(int i) {
	while (i != father[i]) {
		i = father[i];
	}
	return i;
}

// 返回i到集合代表点的异或和
int getEor(int i) {
	int ret = 0;
	while (i != father[i]) {
		ret ^= eor[i];
		i = father[i];
	}
	return ret;
}

// 可撤销并查集的合并，增加a和b之间，权值为w的边
// 集合合并的过程中，还要更新eor数组
// 更新eor的方式，参考讲解156，带权并查集
// 注意：java 里的方法名 union 在 C++ 中是关键字，改名为 unite
bool unite(int u, int v, int w) {
	int fu = find(u);
	int fv = find(v);
	w = getEor(u) ^ getEor(v) ^ w;
	if (fu == fv) {
		insert(w);
		return false;
	}
	if (siz[fu] < siz[fv]) {
		int tmp = fu;
		fu = fv;
		fv = tmp;
	}
	father[fv] = fu;
	siz[fu] += siz[fv];
	eor[fv] = w;
	rollback[++opsize][0] = fu;
	rollback[opsize][1] = fv;
	return true;
}

// 并查集的撤销操作
void undo() {
	int fx = rollback[opsize][0];
	int fy = rollback[opsize--][1];
	father[fy] = fy;
	eor[fy] = 0;
	siz[fx] -= siz[fy];
}

// 给某个线段树区间增加任务，点x到点y之间，增加权值为w的边
void addEdge(int i, int from, int to, int w) {
	nxt[++cnt] = head[i];
	tox[cnt] = from;
	toy[cnt] = to;
	tow[cnt] = w;
	head[i] = cnt;
}

void add(int jobl, int jobr, int jobx, int joby, int jobw, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		addEdge(i, jobx, joby, jobw);
	} else {
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			add(jobl, jobr, jobx, joby, jobw, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobx, joby, jobw, mid + 1, r, i << 1 | 1);
		}
	}
}

void dfs(int l, int r, int i) {
	int oldsiz = basiz;
	int unionCnt = 0;
	for (int e = head[i]; e > 0; e = nxt[e]) {
		if (unite(tox[e], toy[e], tow[e])) {
			unionCnt++;
		}
	}
	if (l == r) {
		if (op[l] == 3) {
			ans[l] = minEor(getEor(x[l]) ^ getEor(y[l]));
		}
	} else {
		int mid = (l + r) >> 1;
		dfs(l, mid, i << 1);
		dfs(mid + 1, r, i << 1 | 1);
	}
	cancel(oldsiz);
	for (int k = 1; k <= unionCnt; k++) {
		undo();
	}
}

int cmpEvent(const void* a, const void* b) {
	const int* p = (const int*) a;
	const int* s = (const int*) b;
	if (p[0] != s[0]) {
		return p[0] - s[0];
	}
	if (p[1] != s[1]) {
		return p[1] - s[1];
	}
	return p[2] - s[2];
}

void prepare() {
	for (int i = 1; i <= n; i++) {
		father[i] = i;
		siz[i] = 1;
	}
	qsort(event + 1, eventCnt, sizeof(int) * 4, cmpEvent);
	int from, to, start, end, w;
	for (int l = 1, r = 1; l <= eventCnt; l = ++r) {
		from = event[l][0];
		to = event[l][1];
		while (r + 1 <= eventCnt && event[r + 1][0] == from && event[r + 1][1] == to) {
			r++;
		}
		for (int i = l; i <= r; i += 2) {
			start = event[i][2];
			end = i + 1 <= r ? (event[i + 1][2] - 1) : q;
			w = event[i][3];
			add(start, end, from, to, w, 0, q, 1);
		}
	}
}

#ifndef NO_MAIN
int main() {
	init();
	n = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= m; i++) {
		event[i][0] = in.nextInt();
		event[i][1] = in.nextInt();
		event[i][2] = 0;
		event[i][3] = in.nextInt();
	}
	eventCnt = m;
	q = in.nextInt();
	for (int i = 1; i <= q; i++) {
		op[i] = in.nextInt();
		x[i] = in.nextInt();
		y[i] = in.nextInt();
		if (op[i] == 1) {
			d[i] = in.nextInt();
		}
		if (op[i] != 3) {
			event[++eventCnt][0] = x[i];
			event[eventCnt][1] = y[i];
			event[eventCnt][2] = i;
			event[eventCnt][3] = d[i];
		}
	}
	prepare();
	dfs(0, q, 1);
	for (int i = 1; i <= q; i++) {
		if (op[i] == 3) {
			printf("%d\n", ans[i]);
		}
	}
	return 0;
}

#endif
