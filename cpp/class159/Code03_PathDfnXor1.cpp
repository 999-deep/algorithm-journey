// 路径和子树的异或，java版
// 一共有n个节点，n-1条边，组成一棵树，1号节点为树头，每个节点给定点权
// 一共有m条查询，每条查询是如下两种类型中的一种
// 1 x y   : 以x为头的子树中任选一个值，希望异或y之后的值最大，打印最大值
// 2 x y z : 节点x到节点y的路径中任选一个值，希望异或z之后的值最大，打印最大值
// 2 <= n、m <= 10^5
// 1 <= 点权、z < 2^30
// 测试链接 : https://www.luogu.com.cn/problem/P4592
// java实现的逻辑一定是正确的，但是通过不了
// 因为这道题根据C++的运行空间，制定通过标准，根本没考虑java的用户
// 想通过用C++实现，本节课Code03_PathDfnXor2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt；size 与 std::size 同名，改名为 siz
// 2）dfs1 / dfs2 是递归版（原注释写了「按理说该改迭代版，java 反正过不了，索性不改」），
//    这里照原样保留；n = 1e5 的深链上跑要加 "-Wl,--stack,268435456"
// 3）MAXT = MAXN * 62 刚好压满：每个点往两棵可持久化 01Trie 各插一次，
//    每次 1 + (BIT + 1) = 31 个节点，2 * 31 = 62

#include <cstdio>

const int MAXN = 100001;

const int MAXT = MAXN * 62;

const int MAXP = 16;

const int BIT = 29;

int n, m;

// 每个节点的点权
int arr[MAXN];

// 链式前向星需要
int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

// 链式前向星的边的计数
int cntg = 0;

// 树上dfs求节点深度
int deep[MAXN];

// 树上dfs求子树大小
int siz[MAXN];

// 树上dfs求st表
int stjump[MAXN][MAXP];

// 树上dfs求每个节点的dfn序号
int dfn[MAXN];

// dfn序号计数
int cntd = 0;

// 1类型的可持久化01Trie，根据dfn序号的次序建树
int root1[MAXN];

// 2类型的可持久化01Trie，根据父节点的版本建新树
int root2[MAXN];

// 1类型和2类型都可以用这个tree结构
int tree[MAXT][2];

// 1类型和2类型都可以用这个pass数组
int pass[MAXT];

// 1类型和2类型一起的节点计数
int cntt = 0;

// 读写工具类，对应 java 的 StreamTokenizer
struct FastReader {
	static const int BUFFER_SIZE = 1 << 16;
	unsigned char buffer[BUFFER_SIZE];
	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			ptr = 0;
			len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
			if (len <= 0) {
				return -1;
			}
		}
		return buffer[ptr++];
	}

	static bool isWhitespace(int b) {
		return b == ' ' || b == '\n' || b == '\r' || b == '\t';
	}

	int nextInt() {
		int b = readByte();
		while (isWhitespace(b)) {
			b = readByte();
		}
		bool minus = false;
		if (b == '-') {
			minus = true;
			b = readByte();
		}
		int num = 0;
		while (!isWhitespace(b) && b != -1) {
			num = num * 10 + (b - '0');
			b = readByte();
		}
		return minus ? -num : num;
	}
};

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

int insert(int num, int i) {
	int rt = ++cntt;
	tree[rt][0] = tree[i][0];
	tree[rt][1] = tree[i][1];
	pass[rt] = pass[i] + 1;
	for (int b = BIT, path = 0, pre = rt, cur = 0; b >= 0; b--, pre = cur) {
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

int query(int num, int u, int v) {
	int ans = 0;
	for (int b = BIT, path = 0, best = 0; b >= 0; b--) {
		path = (num >> b) & 1;
		best = path ^ 1;
		if (pass[tree[v][best]] > pass[tree[u][best]]) {
			ans += 1 << b;
			u = tree[u][best];
			v = tree[v][best];
		} else {
			u = tree[u][path];
			v = tree[v][path];
		}
	}
	return ans;
}

// 按道理说dfs1应该改成迭代版，防止递归爆栈
// 不过本题给定的空间很小，java版怎么也无法通过，索性不改了
// 有兴趣的同学可以看一下，讲解118，详解了树上dfs从递归版改迭代版
void dfs1(int u, int fa) {
	deep[u] = deep[fa] + 1;
	siz[u] = 1;
	stjump[u][0] = fa;
	dfn[u] = ++cntd;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int ei = head[u], v; ei > 0; ei = nxt[ei]) {
		v = to[ei];
		if (v != fa) {
			dfs1(v, u);
			siz[u] += siz[v];
		}
	}
}

// 按道理说dfs2应该改成迭代版，防止递归爆栈
// 不过本题给定的空间很小，java版怎么也无法通过，索性不改了
// 有兴趣的同学可以看一下，讲解118，详解了树上dfs从递归版改迭代版
void dfs2(int u, int fa) {
	root1[dfn[u]] = insert(arr[u], root1[dfn[u] - 1]);
	root2[u] = insert(arr[u], root2[fa]);
	for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
		if (to[ei] != fa) {
			dfs2(to[ei], u);
		}
	}
}

int lca(int a, int b) {
	if (deep[a] < deep[b]) {
		int tmp = a;
		a = b;
		b = tmp;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (deep[stjump[a][p]] >= deep[b]) {
			a = stjump[a][p];
		}
	}
	if (a == b) {
		return a;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (stjump[a][p] != stjump[b][p]) {
			a = stjump[a][p];
			b = stjump[b][p];
		}
	}
	return stjump[a][0];
}

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	for (int i = 1, u, v; i < n; i++) {
		u = in.nextInt();
		v = in.nextInt();
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs1(1, 0);
	dfs2(1, 0);
	for (int i = 1, op, x, y, z; i <= m; i++) {
		op = in.nextInt();
		x = in.nextInt();
		y = in.nextInt();
		if (op == 1) {
			printf("%d\n", query(y, root1[dfn[x] - 1], root1[dfn[x] + siz[x] - 1]));
		} else {
			z = in.nextInt();
			int lcafa = stjump[lca(x, y)][0];
			int q1 = query(z, root2[lcafa], root2[x]);
			int q2 = query(z, root2[lcafa], root2[y]);
			printf("%d\n", q1 > q2 ? q1 : q2);
		}
	}
	return 0;
}

#endif