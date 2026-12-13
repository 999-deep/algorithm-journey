// 八纵八横，java版 -> C++17版（一版：手写 BitSet 类 + 手写 FastReader）
// 一共有n个点，给定m条边，每条边的边权，用01字符串表达，初始时就保证图连通
// 初始的m条边永不删除，接下来有q条操作，每种操作是如下三种类型中的一种
// 操作 Add x y z  : 加入点x到点y的边，边权是z，z为01字符串，第k条添加操作，边的编号为k
// 操作 Cancel k   : 删除编号为k的边
// 操作 Change k z : 编号为k的边，边权修改成z，z为01字符串
// 从1号点出发，最后回到1号点，边随便走，沿途所有边的边权异或起来
// 打印只有初始m条边的情况下，异或最大值为多少，每一条操作结束后，都打印异或最大值为多少
// 1 <= n、m <= 500    0 <= q <= 1000    1 <= 边权字符串长度 <= 1000
// 测试链接 : https://www.luogu.com.cn/problem/P3733

#include <cstdio>
#include <string>
#include <algorithm>

const int MAXN = 501;
const int MAXQ = 1001;
const int MAXT = 10001;
const int BIT = 999;
const int INT_BIT = 32;
// 位图一共WORDS个int，容纳BIT+1个有效位
const int WORDS = BIT / INT_BIT + 1;

// 位图
struct BitSet {

	int arr[WORDS];

	BitSet() {
		std::fill(arr, arr + WORDS, 0);
	}

	void fromString(const std::string& s) {
		for (int i = 0, j = (int) s.size() - 1; j >= 0; i++, j--) {
			set(i, s[j] - '0');
		}
	}

	// 返回第i位的状态
	int get(int i) const {
		return (arr[i / INT_BIT] >> (i % INT_BIT)) & 1;
	}

	// 设置第i位的状态
	void set(int i, int v) {
		if (v == 0) {
			arr[i / INT_BIT] &= ~(1 << (i % INT_BIT));
		} else {
			arr[i / INT_BIT] |= 1 << (i % INT_BIT);
		}
	}

	// 异或other每一位
	void eor(const BitSet& other) {
		for (int i = 0; i < WORDS; i++) {
			arr[i] ^= other.arr[i];
		}
	}

	// 清空每一位
	void clear() {
		std::fill(arr, arr + WORDS, 0);
	}

};

int n, m, q;
int x[MAXQ];
int y[MAXQ];
BitSet w[MAXQ];
int edgeCnt = 0;
int last[MAXQ];

// 可撤销线性基
BitSet basis[BIT + 1];
int inspos[BIT + 1];
int basiz = 0;

// 经典带权并查集，只做扁平化，不做小挂大
int father[MAXN];
BitSet eorArr[MAXN];

// 时间轴线段树上的区间任务列表
int head[MAXQ << 2];
int nxt[MAXT];
int tox[MAXT];
int toy[MAXT];
BitSet tow[MAXT];
int cnt = 0;

// 每一步的最大异或值
BitSet ans[MAXQ];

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

	std::string nextString() {
		int b = readByte();
		while (b == ' ' || b == '\n' || b == '\r' || b == '\t') {
			b = readByte();
		}
		std::string sb;
		while (!(b == ' ' || b == '\n' || b == '\r' || b == '\t') && b != -1) {
			sb.push_back((char) b);
			b = readByte();
		}
		return sb;
	}
};

FastReader in;

void init() {
	cnt = 0;
	basiz = 0;
	edgeCnt = 0;
	std::fill(head, head + (MAXQ << 2), 0);
	std::fill(inspos, inspos + (BIT + 1), 0);
	std::fill(last, last + MAXQ, 0);
	for (int i = 0; i <= BIT; i++) {
		basis[i].clear();
	}
	for (int i = 0; i < MAXQ; i++) {
		w[i].clear();
		ans[i].clear();
	}
	for (int i = 0; i < MAXT; i++) {
		tow[i].clear();
	}
	for (int i = 0; i < MAXN; i++) {
		eorArr[i].clear();
	}
}

// num插入线性基
void insert(BitSet& num) {
	for (int i = BIT; i >= 0; i--) {
		if (num.get(i) == 1) {
			if (basis[i].get(i) == 0) {
				basis[i] = num;
				inspos[basiz++] = i;
				return;
			}
			num.eor(basis[i]);
		}
	}
}

// 0这个数字结合线性基，得到的最大异或值返回
BitSet maxEor() {
	BitSet ret;
	for (int i = BIT; i >= 0; i--) {
		if (ret.get(i) == 0 && basis[i].get(i) == 1) {
			ret.eor(basis[i]);
		}
	}
	return ret;
}

// 线性基的撤销
void cancel(int oldsiz) {
	while (basiz > oldsiz) {
		basis[inspos[--basiz]].clear();
	}
}

// 扁平化优化，find的同时修改eor，就是经典的带权并查集
int find(int i) {
	if (i != father[i]) {
		int tmp = father[i];
		father[i] = find(tmp);
		eorArr[i].eor(eorArr[tmp]);
	}
	return father[i];
}

BitSet getEor(int i) {
	find(i);
	return eorArr[i];
}

// 注意：java 里的方法名 union 在 C++ 中是关键字，改名为 unite
void unite(int u, int v, const BitSet& w) {
	int fu = find(u);
	int fv = find(v);
	BitSet weight;
	weight.eor(getEor(u));
	weight.eor(getEor(v));
	weight.eor(w);
	if (fu == fv) {
		insert(weight);
	} else {
		father[fv] = fu;
		eorArr[fv] = weight;
	}
}

void addEdge(int i, int u, int v, const BitSet& w) {
	nxt[++cnt] = head[i];
	tox[cnt] = u;
	toy[cnt] = v;
	tow[cnt] = w;
	head[i] = cnt;
}

void add(int jobl, int jobr, int jobx, int joby, const BitSet& jobw, int l, int r, int i) {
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
	for (int e = head[i]; e > 0; e = nxt[e]) {
		unite(tox[e], toy[e], tow[e]);
	}
	if (l == r) {
		ans[l] = maxEor();
	} else {
		int mid = (l + r) >> 1;
		dfs(l, mid, i << 1);
		dfs(mid + 1, r, i << 1 | 1);
	}
	cancel(oldsiz);
}

void print(const BitSet& bs) {
	bool flag = false;
	for (int i = BIT, s; i >= 0; i--) {
		s = bs.get(i);
		if (s == 1) {
			flag = true;
		}
		if (flag) {
			putchar('0' + s);
		}
	}
	if (!flag) {
		putchar('0');
	}
	putchar('\n');
}

#ifndef NO_MAIN
int main() {
	init();
	n = in.nextInt();
	m = in.nextInt();
	q = in.nextInt();
	for (int i = 1; i <= n; i++) {
		father[i] = i;
	}
	for (int i = 1; i <= m; i++) {
		int u = in.nextInt();
		int v = in.nextInt();
		BitSet weight;
		weight.fromString(in.nextString());
		unite(u, v, weight);
	}
	ans[0] = maxEor();
	for (int i = 1; i <= q; i++) {
		std::string op = in.nextString();
		if (op == "Add") {
			edgeCnt++;
			x[edgeCnt] = in.nextInt();
			y[edgeCnt] = in.nextInt();
			w[edgeCnt].fromString(in.nextString());
			last[edgeCnt] = i;
		} else if (op == "Cancel") {
			int k = in.nextInt();
			add(last[k], i - 1, x[k], y[k], w[k], 1, q, 1);
			last[k] = 0;
		} else {
			int k = in.nextInt();
			add(last[k], i - 1, x[k], y[k], w[k], 1, q, 1);
			w[k].fromString(in.nextString());
			last[k] = i;
		}
	}
	for (int i = 1; i <= edgeCnt; i++) {
		if (last[i] != 0) {
			add(last[i], q, x[i], y[i], w[i], 1, q, 1);
		}
	}
	if (q > 0) {
		dfs(1, q, 1);
	}
	for (int i = 0; i <= q; i++) {
		print(ans[i]);
	}
	return 0;
}

#endif
