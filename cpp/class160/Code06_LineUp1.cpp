// 排队，java版
// 给定一个长度为n的数组arr，下标1~n
// 如果有i < j，并且arr[i] > arr[j]，那么(i,j)就叫做一个逆序对
// 首先打印原始arr中有多少逆序对，然后进行如下类型的操作，一共发生m次
// 操作 a b : 交换arr中a位置的数和b位置的数，打印数组中逆序对的数量
// 1 <= n <= 2 * 10^4
// 1 <= m <= 2 * 10^3
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P1975
//
// C++17 移植说明：
// 1. 树状数组（下标=arr 的位置）套权值线段树（下标=离散化后的数字排名），
//    和题目4/5 同一套骨架，但这次内层是"区间求和"，所以 innerQuery 要带
//    jobl / jobr 两个参数做区间分解。
// 2. left/right 改名 ls/rs，避开 std::left / std::right。
// 3. 离散化时额外塞进去 -INF 和 +INF 两个哨兵，作用有两个：
//    (a) 任何真实数字的排名都 >= 2、<= s - 1，于是 compute 里
//        query(a+1, b-1, 1, arr[a]-1) 的 numl 不会大于 numr（numr = 0 会出问题）；
//    (b) query(..., arr[a]+1, s) 的 numl 也不会超过 s。
//    没有这两个哨兵，空区间的区间查询会退化成非法递归。
// 4. ans 用 int 就够：n <= 2 * 10^4，逆序对最多约 2 * 10^8 < 2^31 - 1。

#include <cstdio>
#include <cstdlib>
#include <algorithm>

const int MAXN = 20001;
const int MAXT = MAXN * 80;
const int INF = 1000000001;
int n, m, s;
int arr[MAXN];
int sorted[MAXN + 2];

// 树状数组套权值线段树
int root[MAXN];
int ls[MAXT];
int rs[MAXT];
int sum[MAXT];
int cnt = 0;
int ans = 0;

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

int lowbit(int i) {
	return i & -i;
}

// 线段树单点修改，jobi这个数字词频增加jobv
int innerAdd(int jobi, int jobv, int l, int r, int i) {
	if (i == 0) {
		i = ++cnt;
	}
	if (l == r) {
		sum[i] += jobv;
	} else {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[i] = innerAdd(jobi, jobv, l, mid, ls[i]);
		} else {
			rs[i] = innerAdd(jobi, jobv, mid + 1, r, rs[i]);
		}
		sum[i] = sum[ls[i]] + sum[rs[i]];
	}
	return i;
}

// 查询的数字范围[jobl...jobr]，线段树的数字范围[l..r]，节点编号i
// 返回有多少词频
int innerQuery(int jobl, int jobr, int l, int r, int i) {
	if (i == 0) {
		return 0;
	}
	if (jobl <= l && r <= jobr) {
		return sum[i];
	}
	int mid = (l + r) / 2;
	int ans = 0;
	if (jobl <= mid) {
		ans += innerQuery(jobl, jobr, l, mid, ls[i]);
	}
	if (jobr > mid) {
		ans += innerQuery(jobl, jobr, mid + 1, r, rs[i]);
	}
	return ans;
}

// arr的i位置的数字，词频增加v
void add(int i, int v) {
	for (int j = i; j <= n; j += lowbit(j)) {
		root[j] = innerAdd(arr[i], v, 1, s, root[j]);
	}
}

// arr[al..ar]范围上，有多少数字在[numl..numr]范围上
int query(int al, int ar, int numl, int numr) {
	int ans = 0;
	for (int i = ar; i > 0; i -= lowbit(i)) {
		ans += innerQuery(numl, numr, 1, s, root[i]);
	}
	for (int i = al - 1; i > 0; i -= lowbit(i)) {
		ans -= innerQuery(numl, numr, 1, s, root[i]);
	}
	return ans;
}

// 交换a和b位置的数字，保证a在前，b在后
// 修正好逆序对的数量ans
void compute(int a, int b) {
	// 交换之前，a位置和b位置之间的数字，和arr[a]、arr[b]组成的逆序对
	ans -= query(a + 1, b - 1, 1, arr[a] - 1);
	ans += query(a + 1, b - 1, arr[a] + 1, s);
	ans -= query(a + 1, b - 1, arr[b] + 1, s);
	ans += query(a + 1, b - 1, 1, arr[b] - 1);
	// arr[a]和arr[b]这一对
	if (arr[a] < arr[b]) {
		ans++;
	} else if (arr[a] > arr[b]) {
		ans--;
	}
	add(a, -1);
	add(b, -1);
	int tmp = arr[a];
	arr[a] = arr[b];
	arr[b] = tmp;
	add(a, 1);
	add(b, 1);
}

void prepare() {
	s = 0;
	for (int i = 1; i <= n; i++) {
		sorted[++s] = arr[i];
	}
	sorted[++s] = -INF;
	sorted[++s] = INF;
	std::sort(sorted + 1, sorted + s + 1);
	int len = 1;
	for (int i = 2; i <= s; i++) {
		if (sorted[len] != sorted[i]) {
			sorted[++len] = sorted[i];
		}
	}
	s = len;
	for (int i = 1; i <= n; i++) {
		arr[i] = kth(arr[i]);
		add(i, 1);
	}
}

// 读写工具类，对应 Java 里的 StreamTokenizer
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

static int nextInt() {
	return atoi(nextToken());
}

#ifndef NO_MAIN
int main() {
	n = nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = nextInt();
	}
	prepare();
	// 原始数组的逆序对数量：i位置的数字，前面有多少个数字比它大
	for (int i = 2; i <= n; i++) {
		ans += query(1, i - 1, arr[i] + 1, s);
	}
	printf("%d\n", ans);
	m = nextInt();
	for (int i = 1, a, b; i <= m; i++) {
		a = nextInt();
		b = nextInt();
		if (a > b) {
			int tmp = a;
			a = b;
			b = tmp;
		}
		compute(a, b);
		printf("%d\n", ans);
	}
	return 0;
}
#endif