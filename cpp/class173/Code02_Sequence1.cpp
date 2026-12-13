// 序列，java版
// 给定一个长度为n的数组arr，初始时刻认为是第0秒
// 接下来发生m条操作，第i条操作发生在第i秒，操作类型如下
// 操作 1 l r v : arr[l..r]范围上每个数加v，v可能是负数
// 操作 2 x v   : 不包括当前这一秒，查询过去多少秒内，arr[x] >= v
// 2 <= n、m <= 10^5
// -10^9 <= 数组中的值 <= +10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3863
//
// C++ 移植说明：
// 1）关键转化照原样保留：把「区间加、单点查历史」拆成差分事件
//    操作 1 l r v 变成两个事件 (位置 l, 时刻 t, +v) 和 (位置 r + 1, 时刻 t, -v)，
//    事件按 (位置 x, 时刻 t) 排序后扫描，扫描到一个事件就把时刻 [t..m] 加上 v，
//    于是「时刻 s 时 arr[x] 的值」= arr[x] + 时刻 s 上的前缀和
// 2）Java 的 Arrays.sort(event, 1, cnte + 1, cmp) 是稳定排序（TimSort），
//    这里用 std::stable_sort 保持同样的稳定语义（同一 (x, t) 不改顺序）
//    注：其实顺序无关——时刻 t 的修改作用在 [t..m]，而查询只看 [1..t-1]
// 3）（把 java 的 int[][5] 换成 struct Event）
//    java 的 event 是 int[cnte][5] 二维数组，可以直接 Arrays.sort 配 lambda。
//    C++ 的 int[N][5] 不能被 std::sort / std::stable_sort 交换（数组类型不可赋值，
//    编译期报 invalid array assignment），所以换成 struct Event { op, x, t, v, q; }，
//    字段顺序、语义和 java 的 5 个下标一一对应（q 只在查询事件上有意义）
// 4）tim / sortv / lazy 都是 long long，对应 Java 的 long

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cmath>

const int MAXN = 100001;

const int MAXB = 501;

int n, m;

int arr[MAXN];

// op == 1 表示修改事件、位置x、时刻t、修改效果v、空缺
// op == 2 表示查询事件、位置x、时刻t、查询标准v、问题编号q
struct Event {
    int op, x, t, v, q;
};
Event event[MAXN << 2];

int cnte = 0;

int cntq = 0;

// tim[i] = v，表示在i号时间点，所有数字都增加v
long long tim[MAXN];

// 时间块内的所有值要排序，方便查询 >= v的数字个数
long long sortv[MAXN];

// 时间分块
int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

long long lazy[MAXB];

// 每个查询的答案
int ans[MAXN];

void init() {
	cnte = 0;
	cntq = 0;
	memset(lazy, 0, sizeof(lazy));
	memset(tim, 0, sizeof(tim));
	memset(ans, 0, sizeof(ans));
	for (int i = 0; i < (MAXN << 2); i++) {
		event[i].op = 0;
		event[i].q = 0;
	}
}

void innerAdd(int l, int r, long long v) {
	for (int i = l; i <= r; i++) {
		tim[i] += v;
	}
	for (int i = bl[bi[l]]; i <= br[bi[l]]; i++) {
		sortv[i] = tim[i];
	}
	std::sort(sortv + bl[bi[l]], sortv + br[bi[l]] + 1);
}

void add(int l, int r, long long v) {
	if (l > r) {
		return;
	}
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

int innerQuery(int l, int r, long long v) {
	v -= lazy[bi[l]];
	int ans = 0;
	for (int i = l; i <= r; i++) {
		if (tim[i] >= v) {
			ans++;
		}
	}
	return ans;
}

// 第i块内>= v的数字个数
int getCnt(int i, long long v) {
	v -= lazy[i];
	int l = bl[i], r = br[i], m, pos = br[i] + 1;
	while (l <= r) {
		m = (l + r) >> 1;
		if (sortv[m] >= v) {
			pos = m;
			r = m - 1;
		} else {
			l = m + 1;
		}
	}
	return br[i] - pos + 1;
}

int query(int l, int r, long long v) {
	if (l > r) {
		return 0;
	}
	int ans = 0;
	if (bi[l] == bi[r]) {
		ans += innerQuery(l, r, v);
	} else {
		ans += innerQuery(l, br[bi[l]], v);
		ans += innerQuery(bl[bi[r]], r, v);
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			ans += getCnt(i, v);
		}
	}
	return ans;
}

void addChange(int x, int t, int v) {
	event[++cnte].op = 1;
	event[cnte].x = x;
	event[cnte].t = t;
	event[cnte].v = v;
}

void addQuery(int x, int t, int v) {
	event[++cnte].op = 2;
	event[cnte].x = x;
	event[cnte].t = t;
	event[cnte].v = v;
	event[cnte].q = ++cntq;
}

void prepare() {
	blen = std::max(1, (int) std::sqrt(m));
	bnum = (m + blen - 1) / blen;
	for (int i = 1; i <= m; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, m);
	}
	// 所有事件根据位置x排序，位置一样的事件，时刻小的先执行
	std::stable_sort(event + 1, event + cnte + 1, [](const Event& a, const Event& b) {
		return a.x != b.x ? a.x < b.x : a.t < b.t;
	});
}

// 读写工具类，对标 Java 版的 FastReader
struct FastIO {

	static const int BUFSIZE = 1 << 20;

	char inBuf[BUFSIZE];
	int bId = 0, bSize = 0;

	char outBuf[BUFSIZE];
	int oId = 0;

	int readByte() {
		if (bId == bSize) {
			bSize = (int) std::fread(inBuf, 1, BUFSIZE, stdin);
			bId = 0;
			if (bSize <= 0) {
				return -1;
			}
		}
		return (unsigned char) inBuf[bId++];
	}

	int nextInt() {
		int c = readByte();
		while (c <= ' ' && c != -1) {
			c = readByte();
		}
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

	void writeByte(char b) {
		if (oId == BUFSIZE) {
			flush();
		}
		outBuf[oId++] = b;
	}

	void writeInt(int x) {
		if (x == 0) {
			writeByte('0');
			return;
		}
		if (x < 0) {
			writeByte('-');
			x = -x;
		}
		int len = 0;
		char tmp[12];
		while (x > 0) {
			tmp[len++] = (char) ((x % 10) + '0');
			x /= 10;
		}
		while (len-- > 0) {
			writeByte(tmp[len]);
		}
	}

	void flush() {
		if (oId > 0) {
			std::fwrite(outBuf, 1, oId, stdout);
			oId = 0;
		}
	}
};

#ifndef NO_MAIN

int main() {
	FastIO io;
	n = io.nextInt();
	m = io.nextInt();
	init();
	for (int i = 1; i <= n; i++) {
		arr[i] = io.nextInt();
	}
	m++; // 时间轴重新定义，1是初始时刻、2、3 ... m+1
	for (int t = 2, op, l, r, v, x; t <= m; t++) {
		op = io.nextInt();
		if (op == 1) {
			l = io.nextInt();
			r = io.nextInt();
			v = io.nextInt();
			addChange(l, t, v);
			addChange(r + 1, t, -v);
		} else {
			x = io.nextInt();
			v = io.nextInt();
			addQuery(x, t, v);
		}
	}
	prepare();
	for (int i = 1, op, x, t, v, q; i <= cnte; i++) {
		op = event[i].op;
		x = event[i].x;
		t = event[i].t;
		v = event[i].v;
		q = event[i].q;
		if (op == 1) {
			add(t, m, v);
		} else {
			ans[q] = query(1, t - 1, v - arr[x]);
		}
	}
	for (int i = 1; i <= cntq; i++) {
		io.writeInt(ans[i]);
		io.writeByte('\n');
	}
	io.flush();
	return 0;
}

#endif
