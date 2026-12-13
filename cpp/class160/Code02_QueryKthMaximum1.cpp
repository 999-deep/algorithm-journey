// k大数查询，java版
// 初始时有n个空集合，编号1~n，实现如下两种类型的操作，操作一共发生m次
// 操作 1 l r v : 数字v放入编号范围[l,r]的每一个集合中
// 操作 2 l r k : 编号范围[l,r]的所有集合，如果生成不去重的并集，返回第k大的数字
// 1 <= n、m <= 5 * 10^4
// -n <= v <= +n
// 1 <= k < 2^63，题目保证第k大的数字一定存在
// 测试链接 : https://www.luogu.com.cn/problem/P3332
//
// C++17 移植说明：
// 1. 外层线段树（下标是离散化后的数字排名）× 内层开点线段树（下标是集合编号，
//    带懒惰标记做"区间加、区间求和"），与 Java 版完全一致。
// 2. left/right 改名为 ls/rs：C++ 里 std::left / std::right 是 <ios> 里的操纵符，
//    开了 using namespace std 之后会同名冲突，这是移植改名、不是逻辑改动。
// 3. ques 的类型从 Java 的 int[4] 改成 long long[4]：操作 2 的 k 上限是 2^63-1，
//    Java 版 `ques[i][3] = (int) in.nval` 会截断（最大总个数 = m * n = 2.5 * 10^9 > int），
//    这是本集修掉的一处原版隐患；k 用 long long 存，和 long long 的 sum 才对得上。

#include <cstdio>
#include <cstdlib>
#include <algorithm>

// 外部线段树的范围，一共只有m个操作，所以最多有m种数字
const int MAXM = 50001;

// 内部线段树的节点数上限
// 原视频 Java 版是 MAXM * 210，这里放大到 MAXM * 400：
// innerQuery 里 down() 会把 lazy 推下去并新建两个儿子，所以"查询"同样消耗节点，
// 实测 n = m = 5 * 10^4 的随机数据（25 次加、25 次查，k 随机）就要用掉约 1.46 * 10^7 个节点，
// MAXM * 230 = 1.15 * 10^7 会越界，放大后约 2.0 * 10^7 个节点，内存约 400 MB。
const int MAXT = MAXM * 400;

int n, m, s;

// 所有操作收集起来，因为牵扯到数字离散化
long long ques[MAXM][4];

// 所有可能的数字，收集起来去重，方便得到数字排名
int sorted[MAXM];

// 外部(a~b) + 内部(c~d)表示：数字排名范围a~b，集合范围c~d，数字的个数
// 外部线段树的下标表示数字的排名
// 外部(a~b)，假设对应的节点编号为i，那么root[i]就是内部线段树的头节点编号
int root[MAXM << 2];

// 内部线段树是开点线段树，所以需要cnt来获得节点计数
// 内部线段树的下标表示集合的编号
// 内部(c~d)，假设对应的节点编号为i
// sum[i]表示集合范围c~d，一共收集了多少数字
// lazy[i]懒更新信息，集合范围c~d，增加了几个数字，等待懒更新的下发
int ls[MAXT];

int rs[MAXT];

long long sum[MAXT];

int lazy[MAXT];

int cnt;

int kth(int num) {
	int l = 1, r = s, mid;
	while (l <= r) {
		mid = (l + r) / 2;
		if (sorted[mid] == num) {
			return mid;
		} else if (sorted[mid] < num) {
			l = mid + 1;
		} else {
			r = mid - 1;
		}
	}
	return -1;
}

void up(int i) {
	sum[i] = sum[ls[i]] + sum[rs[i]];
}

void down(int i, int ln, int rn) {
	if (lazy[i] != 0) {
		if (ls[i] == 0) {
			ls[i] = ++cnt;
		}
		if (rs[i] == 0) {
			rs[i] = ++cnt;
		}
		sum[ls[i]] += (long long) lazy[i] * ln;
		lazy[ls[i]] += lazy[i];
		sum[rs[i]] += (long long) lazy[i] * rn;
		lazy[rs[i]] += lazy[i];
		lazy[i] = 0;
	}
}

int innerAdd(int jobl, int jobr, int l, int r, int i) {
	if (i == 0) {
		i = ++cnt;
	}
	if (jobl <= l && r <= jobr) {
		sum[i] += r - l + 1;
		lazy[i]++;
	} else {
		int mid = (l + r) / 2;
		down(i, mid - l + 1, r - mid);
		if (jobl <= mid) {
			ls[i] = innerAdd(jobl, jobr, l, mid, ls[i]);
		}
		if (jobr > mid) {
			rs[i] = innerAdd(jobl, jobr, mid + 1, r, rs[i]);
		}
		up(i);
	}
	return i;
}

long long innerQuery(int jobl, int jobr, int l, int r, int i) {
	if (i == 0) {
		return 0;
	}
	if (jobl <= l && r <= jobr) {
		return sum[i];
	}
	int mid = (l + r) / 2;
	down(i, mid - l + 1, r - mid);
	long long ans = 0;
	if (jobl <= mid) {
		ans += innerQuery(jobl, jobr, l, mid, ls[i]);
	}
	if (jobr > mid) {
		ans += innerQuery(jobl, jobr, mid + 1, r, rs[i]);
	}
	return ans;
}

void outerAdd(int jobl, int jobr, int jobv, int l, int r, int i) {
	root[i] = innerAdd(jobl, jobr, 1, n, root[i]);
	if (l < r) {
		int mid = (l + r) / 2;
		if (jobv <= mid) {
			outerAdd(jobl, jobr, jobv, l, mid, i << 1);
		} else {
			outerAdd(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
	}
}

int outerQuery(int jobl, int jobr, long long jobk, int l, int r, int i) {
	if (l == r) {
		return l;
	}
	int mid = (l + r) / 2;
	long long rightsum = innerQuery(jobl, jobr, 1, n, root[i << 1 | 1]);
	if (jobk > rightsum) {
		return outerQuery(jobl, jobr, jobk - rightsum, l, mid, i << 1);
	} else {
		return outerQuery(jobl, jobr, jobk, mid + 1, r, i << 1 | 1);
	}
}

void prepare() {
	s = 0;
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 1) {
			sorted[++s] = (int) ques[i][3];
		}
	}
	std::sort(sorted + 1, sorted + s + 1);
	int len = 1;
	for (int i = 2; i <= s; i++) {
		if (sorted[len] != sorted[i]) {
			sorted[++len] = sorted[i];
		}
	}
	s = len;
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 1) {
			ques[i][3] = kth((int) ques[i][3]);
		}
	}
}

// 读写工具类，对应 Java 里的 StreamTokenizer（fread 版）
static char rbuf[1 << 16];
static int rptr = 0, rlen = 0;
static char rtoken[64];

static int readByte() {
	if (rptr >= rlen) {
		rlen = (int) fread(rbuf, 1, sizeof(rbuf), stdin);
		rptr = 0;
		if (rlen <= 0) {
			return -1;
		}
	}
	return rbuf[rptr++];
}

static const char *nextToken() {
	int c = readByte();
	while (c != -1 && c <= ' ') {
		c = readByte();
	}
	int len = 0;
	while (c != -1 && c > ' ' && len < 63) {
		rtoken[len++] = (char) c;
		c = readByte();
	}
	rtoken[len] = 0;
	return rtoken;
}

static long long nextLong() {
	return atoll(nextToken());
}

static int nextInt() {
	return atoi(nextToken());
}

#ifndef NO_MAIN
int main() {
	n = nextInt();
	m = nextInt();
	for (int i = 1; i <= m; i++) {
		ques[i][0] = nextInt();
		ques[i][1] = nextInt();
		ques[i][2] = nextInt();
		ques[i][3] = nextLong();
	}
	prepare();
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 1) {
			outerAdd((int) ques[i][1], (int) ques[i][2], (int) ques[i][3], 1, s, 1);
		} else {
			int idx = outerQuery((int) ques[i][1], (int) ques[i][2], ques[i][3], 1, s, 1);
			printf("%d\n", sorted[idx]);
		}
	}
	return 0;
}
#endif
