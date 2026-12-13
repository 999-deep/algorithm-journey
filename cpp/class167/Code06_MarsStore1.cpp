// 火星商店，java版 -> C++17版（一版：int[][2] 存商品 + qsort）
// 有n个商店，每个商店只有一种初始商品，给出每个商店的初始商品价格
// 有m条操作，每种操作是如下两种类型中的一种
// 操作 0 s v     : 操作0会让天数+1，第s号商店，在这天增加了价格为v的新商品
// 操作 1 l r x d : 只能在商店[l..r]中挑选，只能挑选初始商品或d天内出现的新商品
//                  只能挑选一件商品，打印 商品的价格 ^ x 的最大值
// 注意，只有操作0能让天数+1，操作1不会
// 0 <= 所有数据 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4585

#include <cstdio>
#include <cstdlib>
#include <algorithm>

const int MAXN = 100001;
const int MAXT = 2000001;
const int BIT = 16;
int n, m, t;

int arr[MAXN];
int op[MAXN];
int s[MAXN];
int v[MAXN];
int sl[MAXN];
int sr[MAXN];
int x[MAXN];
int d[MAXN];
int tim[MAXN];

int root[MAXN];
int tree[MAXT][2];
int pass[MAXT];
int cntt = 0;

int headp[MAXN << 2];
int nextp[MAXT];
int pid[MAXT];
int cntp = 0;

int headb[MAXN << 2];
int nextb[MAXT];
int bid[MAXT];
int cntb = 0;

// 每个商品(所属的商店编号，该商品的价格)
int product[MAXN][2];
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
	cntt = 0;
	cntp = 0;
	cntb = 0;
	t = 0;
	std::fill(root, root + MAXN, 0);
	std::fill(pass, pass + MAXT, 0);
	std::fill(ans, ans + MAXN, 0);
	std::fill(headp, headp + (MAXN << 2), 0);
	std::fill(headb, headb + (MAXN << 2), 0);
}

// 可持久化前缀树
// 基于i版本的树，添加num，返回新版本的编号
int insert(int num, int i) {
	int rt = ++cntt;
	tree[rt][0] = tree[i][0];
	tree[rt][1] = tree[i][1];
	pass[rt] = pass[i] + 1;
	for (int b = BIT, path, pre = rt, cur; b >= 0; b--, pre = cur) {
		path = (num >> b) & 1;
		i = tree[i][path];
		cur = ++cntt;
		tree[cur][0] = tree[i][0];
		tree[cur][1] = tree[i][1];
		pass[cur] = pass[i] + 1;
		tree[pre][path] = cur;
	}
	return rt;
}

// 可持久化前缀树
// 根据(v版本 - u版本)的数据状况，看看哪个数字 ^ num能得到最大值并返回
int query(int num, int u, int v) {
	int ret = 0;
	for (int b = BIT, path, best; b >= 0; b--) {
		path = (num >> b) & 1;
		best = path ^ 1;
		if (pass[tree[v][best]] > pass[tree[u][best]]) {
			ret += 1 << b;
			u = tree[u][best];
			v = tree[v][best];
		} else {
			u = tree[u][path];
			v = tree[v][path];
		}
	}
	return ret;
}

void addInfoP(int i, int pi) {
	nextp[++cntp] = headp[i];
	pid[cntp] = pi;
	headp[i] = cntp;
}

void addInfoB(int i, int bi) {
	nextb[++cntb] = headb[i];
	bid[cntb] = bi;
	headb[i] = cntb;
}

// 当前商品编号pi，沿途经过的所有区间，都把该商品加上
void addProduct(int jobi, int pi, int l, int r, int i) {
	addInfoP(i, pi);
	if (l < r) {
		int mid = (l + r) >> 1;
		if (jobi <= mid) {
			addProduct(jobi, pi, l, mid, i << 1);
		} else {
			addProduct(jobi, pi, mid + 1, r, i << 1 | 1);
		}
	}
}

// 当前购买行为编号bi，命中的线段树区间，把该购买行为加上
void addBuy(int jobl, int jobr, int bi, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		addInfoB(i, bi);
	} else {
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			addBuy(jobl, jobr, bi, l, mid, i << 1);
		}
		if (jobr > mid) {
			addBuy(jobl, jobr, bi, mid + 1, r, i << 1 | 1);
		}
	}
}

// 第一个商店编号>=num的位置
int lower(int size, int num) {
	int l = 1, r = size, ret = size + 1;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (product[mid][0] >= num) {
			ret = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	return ret;
}

// 最后一个商店编号<=num的位置
int upper(int size, int num) {
	int l = 1, r = size, ret = 0;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (product[mid][0] <= num) {
			ret = mid;
			l = mid + 1;
		} else {
			r = mid - 1;
		}
	}
	return ret;
}

int cmpProduct(const void* a, const void* b) {
	const int* p = (const int*) a;
	const int* s = (const int*) b;
	return p[0] - s[0];
}

void dfs(int l, int r, int i) {
	int pcnt = 0;
	for (int e = headp[i]; e > 0; e = nextp[e]) {
		product[++pcnt][0] = s[pid[e]];
		product[pcnt][1] = v[pid[e]];
	}
	qsort(product + 1, pcnt, sizeof(int) * 2, cmpProduct);
	cntt = 0;
	for (int k = 1; k <= pcnt; k++) {
		root[k] = insert(product[k][1], root[k - 1]);
	}
	for (int e = headb[i], id, pre, post; e > 0; e = nextb[e]) {
		id = bid[e];
		pre = lower(pcnt, sl[id]) - 1;
		post = upper(pcnt, sr[id]);
		ans[id] = std::max(ans[id], query(x[id], root[pre], root[post]));
	}
	if (l < r) {
		int mid = (l + r) >> 1;
		dfs(l, mid, i << 1);
		dfs(mid + 1, r, i << 1 | 1);
	}
}

void prepare() {
	for (int i = 1; i <= n; i++) {
		root[i] = insert(arr[i], root[i - 1]);
	}
	for (int i = 1; i <= m; i++) {
		if (op[i] == 0) {
			addProduct(tim[i], i, 1, t, 1);
		} else {
			ans[i] = query(x[i], root[sl[i] - 1], root[sr[i]]);
			int start = std::max(tim[i] - d[i] + 1, 1);
			if (start <= tim[i]) {
				addBuy(start, tim[i], i, 1, t, 1);
			}
		}
	}
}

#ifndef NO_MAIN
int main() {
	init();
	n = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	for (int i = 1; i <= m; i++) {
		op[i] = in.nextInt();
		if (op[i] == 0) {
			t++;
			s[i] = in.nextInt();
			v[i] = in.nextInt();
		} else {
			sl[i] = in.nextInt();
			sr[i] = in.nextInt();
			x[i] = in.nextInt();
			d[i] = in.nextInt();
		}
		tim[i] = t;
	}
	prepare();
	dfs(1, t, 1);
	for (int i = 1; i <= m; i++) {
		if (op[i] == 1) {
			printf("%d\n", ans[i]);
		}
	}
	return 0;
}

#endif
