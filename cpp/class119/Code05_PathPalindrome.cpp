// ============================================================
// 第 119 集【扩展】树上问题专题2-树上倍增和LCA-下  ·  Code05_PathPalindrome
// 题目：检查树上两节点间的路径是否是回文（牛客 78807 G）
//   n 个点的树（1~n），每个点一个小写字母，m 次询问 (a,b)，
//   判断 a 到 b 的路径字符串是否回文，是输出 YES 否则 NO。
// 题目链接：https://ac.nowcoder.com/acm/contest/78807/G
// 原文件  ：src/class119/Code05_PathPalindrome.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_PathPalindrome.cpp -o Code05
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 检查树上两节点间的路径是否是回文
// 一颗树上有n个节点，编号1~n
// 给定长度为n的数组parent, parent[i]表示节点i的父节点编号
// 给定长度为n的数组s, s[i]表示节点i上是什么字符
// 从节点a到节点b经过节点最少的路，叫做a和b的路径
// 一共有m条查询，每条查询(a,b)，a和b的路径字符串是否是回文
// 是回文打印"YES"，不是回文打印"NO"
// 1 <= n <= 10^5
// 1 <= m <= 10^5
// parent[1] = 0，即整棵树的头节点一定是1号节点
// 每个节点上的字符一定是小写字母a~z
// 测试链接 : https://ac.nowcoder.com/acm/contest/78807/G
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code05_PathPalindrome {

	static const int MAXN = 100001;

	static const int LIMIT = 17;

	inline static int power;

	inline static int s[MAXN];

	inline static int head[MAXN];

	inline static int to[MAXN << 1];

	inline static int next[MAXN << 1];

	inline static int cnt;

	inline static int deep[MAXN];

	inline static int jump[MAXN][LIMIT];

	inline static long long K = 499;

	// kpow[i] = k的i次方
	inline static long long kpow[MAXN];

	inline static long long stup[MAXN][LIMIT];

	inline static long long stdown[MAXN][LIMIT];

	static void build(int n) {
		power = log2(n);
		cnt = 1;
		fill(head + 1, head + n + 1, 0);
		kpow[0] = 1;
		for (int i = 1; i <= n; i++) {
			kpow[i] = kpow[i - 1] * K;
		}
	}

	static int log2(int n) {
		int ans = 0;
		while ((1 << ans) <= (n >> 1)) {
			ans++;
		}
		return ans;
	}

	static void addEdge(int u, int v) {
		next[cnt] = head[u];
		to[cnt] = v;
		head[u] = cnt++;
	}

	static void dfs(int u, int f) {
		deep[u] = deep[f] + 1;
		jump[u][0] = f;
		stup[u][0] = stdown[u][0] = s[f];
		for (int p = 1, v; p <= power; p++) {
			v = jump[u][p - 1];
			jump[u][p] = jump[v][p - 1];
			stup[u][p] = stup[u][p - 1] * kpow[1 << (p - 1)] + stup[v][p - 1];
			stdown[u][p] = stdown[v][p - 1] * kpow[1 << (p - 1)] + stdown[u][p - 1];
		}
		for (int e = head[u], v; e != 0; e = next[e]) {
			v = to[e];
			if (v != f) {
				dfs(v, u);
			}
		}
	}

	static bool isPalindrome(int a, int b) {
		int lca = lcaOf(a, b);
		long long hash1 = hash(a, lca, b);
		long long hash2 = hash(b, lca, a);
		return hash1 == hash2;
	}

	// 原 java 里这个方法叫 lca，且 isPalindrome 里写着 int lca = lca(a, b);
	// java 合法，C++ 不合法：局部变量 lca 从声明处就遮蔽了同名函数，
	// `lca(a, b)` 会被当成对变量的调用而编译失败。
	// 故这里把方法改名为 lcaOf（逻辑一行未改），hash 的形参仍按原版叫 lca。
	static int lcaOf(int a, int b) {
		if (deep[a] < deep[b]) {
			int tmp = a;
			a = b;
			b = tmp;
		}
		for (int p = power; p >= 0; p--) {
			if (deep[jump[a][p]] >= deep[b]) {
				a = jump[a][p];
			}
		}
		if (a == b) {
			return a;
		}
		for (int p = power; p >= 0; p--) {
			if (jump[a][p] != jump[b][p]) {
				a = jump[a][p];
				b = jump[b][p];
			}
		}
		return jump[a][0];
	}

	static long long hash(int from, int lca, int to) {
		// up是上坡hash值
		long long up = s[from];
		for (int p = power; p >= 0; p--) {
			if (deep[jump[from][p]] >= deep[lca]) {
				up = up * kpow[1 << p] + stup[from][p];
				from = jump[from][p];
			}
		}
		if (to == lca) {
			return up;
		}
		// down是下坡hash值
		long long down = s[to];
		// height是目前下坡的总高度
		int height = 1;
		for (int p = power; p >= 0; p--) {
			if (deep[jump[to][p]] > deep[lca]) {
				down = stdown[to][p] * kpow[height] + down;
				height += 1 << p;
				to = jump[to][p];
			}
		}
		return up * kpow[height] + down;
	}

};

#ifndef NO_MAIN
int main() {
	// 原 java 用 Kattio 读入（Kattio类IO效率很好，但还是不如StreamTokenizer；
	// 只有StreamTokenizer无法正确处理时，才考虑使用这个类）
	// C++ 里等价做法是解绑 cin，这里直接用解绑后的 cin
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin >> n;
	Code05_PathPalindrome::build(n);
	string str;
	cin >> str;
	for (int i = 0; i < (int) str.size(); i++) {
		Code05_PathPalindrome::s[i + 1] = str[i] - 'a' + 1;
	}
	for (int u = 1, v; u <= n; u++) {
		cin >> v;
		Code05_PathPalindrome::addEdge(u, v);
		Code05_PathPalindrome::addEdge(v, u);
	}
	Code05_PathPalindrome::dfs(1, 0);
	int m;
	cin >> m;
	for (int i = 1, a, b; i <= m; i++) {
		cin >> a >> b;
		cout << (Code05_PathPalindrome::isPalindrome(a, b) ? "YES" : "NO") << '\n';
	}
	return 0;
}
#endif