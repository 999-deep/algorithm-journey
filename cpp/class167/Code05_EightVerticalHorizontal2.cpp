// 八纵八横，C++版 -> C++17版（二版：std::bitset + cin/cout，逻辑同 java 版）
// 一共有n个点，给定m条边，每条边的边权，用01字符串表达，初始时就保证图连通
// 初始的m条边永不删除，接下来有q条操作，每种操作是如下三种类型中的一种
// 操作 Add x y z  : 加入点x到点y的边，边权是z，z为01字符串，第k条添加操作，边的编号为k
// 操作 Cancel k   : 删除编号为k的边
// 操作 Change k z : 编号为k的边，边权修改成z，z为01字符串
// 从1号点出发，最后回到1号点，边随便走，沿途所有边的边权异或起来
// 打印只有初始m条边的情况下，异或最大值为多少，每一条操作结束后，都打印异或最大值为多少
// 1 <= n、m <= 500    0 <= q <= 1000    1 <= 边权字符串长度 <= 1000
// 测试链接 : https://www.luogu.com.cn/problem/P3733

// 说明：原注释版 C++ 用 cin >> w[k] 直接读 bitset<1000>，
// 而 bitset 的 operator>> 固定读满 1000 个字符，边权串不足 1000 位时会连换行和下一行一起吞掉，
// 这里改成先读 std::string 再构造 bitset（等价于 java 的 BitSet(String) 语义），逻辑不变

#include <iostream>
#include <bitset>
#include <string>

const int MAXN = 501;
const int MAXQ = 1001;
const int MAXT = 10001;
const int BIT = 999;

typedef std::bitset<BIT + 1> bs;

int n, m, q;
int x[MAXQ];
int y[MAXQ];
bs w[MAXQ];
int edgeCnt = 0;
int last[MAXQ];

// 可撤销线性基
bs basis[BIT + 1];
int inspos[BIT + 1];
int basiz = 0;

// 经典带权并查集，只做扁平化，不做小挂大
int father[MAXN];
bs eorArr[MAXN];

// 时间轴线段树上的区间任务列表
int head[MAXQ << 2];
int nxt[MAXT];
int tox[MAXT];
int toy[MAXT];
bs tow[MAXT];
int cnt = 0;

// 每一步的最大异或值
bs ans[MAXQ];

void init() {
	cnt = 0;
	basiz = 0;
	edgeCnt = 0;
	std::fill(head, head + (MAXQ << 2), 0);
	std::fill(last, last + MAXQ, 0);
	for (int i = 0; i <= BIT; i++) {
		basis[i].reset();
		inspos[i] = 0;
	}
	for (int i = 0; i < MAXQ; i++) {
		w[i].reset();
		ans[i].reset();
	}
	for (int i = 0; i < MAXT; i++) {
		tow[i].reset();
	}
	for (int i = 0; i < MAXN; i++) {
		eorArr[i].reset();
	}
}

// num插入线性基
void insert(bs& num) {
	for (int i = BIT; i >= 0; i--) {
		if (num[i] == 1) {
			if (basis[i][i] == 0) {
				basis[i] = num;
				inspos[basiz++] = i;
				return;
			}
			num ^= basis[i];
		}
	}
}

// 0这个数字结合线性基，得到的最大异或值返回
bs maxEor() {
	bs ret;
	for (int i = BIT; i >= 0; i--) {
		if (ret[i] == 0 && basis[i][i] == 1) {
			ret ^= basis[i];
		}
	}
	return ret;
}

// 线性基的撤销
void cancel(int oldsiz) {
	while (basiz > oldsiz) {
		basis[inspos[--basiz]].reset();
	}
}

// 扁平化优化，find的同时修改eor，就是经典的带权并查集
int find(int i) {
	if (i != father[i]) {
		int tmp = father[i];
		father[i] = find(tmp);
		eorArr[i] ^= eorArr[tmp];
	}
	return father[i];
}

bs getEor(int i) {
	find(i);
	return eorArr[i];
}

// 注意：java 里的方法名 union 在 C++ 中是关键字，改名为 unite
void unite(int u, int v, const bs& ww) {
	int fu = find(u);
	int fv = find(v);
	bs weight = getEor(u) ^ getEor(v) ^ ww;
	if (fu == fv) {
		insert(weight);
	} else {
		father[fv] = fu;
		eorArr[fv] = weight;
	}
}

void addEdge(int i, int u, int v, const bs& ww) {
	nxt[++cnt] = head[i];
	tox[cnt] = u;
	toy[cnt] = v;
	tow[cnt] = ww;
	head[i] = cnt;
}

void add(int jobl, int jobr, int jobx, int joby, const bs& jobw, int l, int r, int i) {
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

void print(const bs& ret) {
	bool flag = false;
	for (int i = BIT; i >= 0; i--) {
		if (ret[i] == 1) {
			flag = true;
		}
		if (flag) {
			std::cout << ret[i];
		}
	}
	if (!flag) {
		std::cout << '0';
	}
	std::cout << '\n';
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n >> m >> q;
	for (int i = 1; i <= n; i++) {
		father[i] = i;
	}
	int u, v;
	std::string str;
	for (int i = 1; i <= m; i++) {
		std::cin >> u >> v >> str;
		bs weight(str);
		unite(u, v, weight);
	}
	ans[0] = maxEor();
	std::string op;
	int k;
	for (int i = 1; i <= q; i++) {
		std::cin >> op;
		if (op == "Add") {
			++edgeCnt;
			std::cin >> x[edgeCnt] >> y[edgeCnt] >> str;
			w[edgeCnt] = bs(str);
			last[edgeCnt] = i;
		} else if (op == "Cancel") {
			std::cin >> k;
			add(last[k], i - 1, x[k], y[k], w[k], 1, q, 1);
			last[k] = 0;
		} else {
			std::cin >> k;
			add(last[k], i - 1, x[k], y[k], w[k], 1, q, 1);
			std::cin >> str;
			w[k] = bs(str);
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
