// ============================================================
// 第 145 集【扩展】二项式反演的四种形式、证明、相关题目  ·  Code05_Game1
// 题目：游戏（递归版，洛谷 P6478）
//   一共有 n 个节点（n <= 5000，n 为偶数），其中 m = n/2 个点属于小 A，m 个点属于小 B；
//   n-1 条边组成一棵树，1 号节点是根。m 回合，每回合两人各选一个自己拥有、且没选过的点。
//   小 A 当前点的子树里有小 B 当前点，小 A 胜；反之小 B 胜；否则平局。
//   打印 k = 0..m 时「恰好出现 k 次非平局」的游戏方法数，对 998244353 取模。
//   两场游戏不同 ⟺ 存在小 A 的点 x，小 B 在 A 选 x 的那回合选的点不同。
// 题目链接：https://www.luogu.com.cn/problem/P6478
// 原文件  ：src/class145/Code05_Game1.java
// 编译    ：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 Code05_Game1.cpp -o Code05
// 提交时把结构体名改成 Main，注意 dfs 是递归函数
// C++的同学可以全部通过，java的同学有时可以全部通过，有时因为递归展开太深而爆栈
// dfs 从递归版改迭代版的实现，请看 Code05_Game2 文件
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Game1 {

	static const int MAXN = 5001;

	static const int MOD = 998244353;

	inline static int n, m;

	inline static int arr[MAXN];

	inline static long long fac[MAXN];

	inline static long long c[MAXN][MAXN];

	// 链式前向星需要
	inline static int head[MAXN];

	inline static int next[MAXN << 1];

	inline static int to[MAXN << 1];

	inline static int cnt;

	// dfs需要
	inline static int size[MAXN];

	inline static int belong[MAXN][2];

	inline static long long dp[MAXN][MAXN];

	inline static long long backup[MAXN];

	// 反演需要
	inline static long long g[MAXN];

	// 最后答案
	inline static long long f[MAXN];

	static void build() {
		cnt = 1;
		fac[0] = 1;
		for (int i = 1; i <= n; i++) {
			head[i] = 0;
			fac[i] = fac[i - 1] * i % MOD;
		}
		for (int i = 0; i <= n; i++) {
			c[i][0] = 1;
			for (int j = 1; j <= i; j++) {
				c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % MOD;
			}
		}
	}

	static void addEdge(int u, int v) {
		next[cnt] = head[u];
		to[cnt] = v;
		head[u] = cnt++;
	}

	// 递归版
	static void dfs(int u, int fa) {
		size[u] = 1;
		belong[u][arr[u]] = 1;
		dp[u][0] = 1;
		// 首先计算不包含头节点的方法数
		for (int e = head[u], v; e > 0; e = next[e]) {
			v = to[e];
			if (v != fa) {
				dfs(v, u);
				// 之前所有子树结合的计算结果，拷贝进backup
				for (int i = 0; i <= min(size[u] / 2, m); i++) {
					backup[i] = dp[u][i];
					dp[u][i] = 0;
				}
				// 树型dp的枚举行为利用子树的节点数做上限进行复杂度优化
				for (int l = 0; l <= min(size[u] / 2, m); l++) {
					for (int r = 0; r <= min(size[v] / 2, m - l); r++) {
						dp[u][l + r] = (dp[u][l + r] + backup[l] * dp[v][r] % MOD) % MOD;
					}
				}
				size[u] += size[v];
				belong[u][0] += belong[v][0];
				belong[u][1] += belong[v][1];
			}
		}
		// 最后计算包含头节点的方法数
		// 更新dp[u][i]，i可以把上限定为min(对手拥有的节点数，m)
		// u为头的子树中，对手有几个节点
		int num = belong[u][arr[u] ^ 1];
		// 不包含头节点的方法数，拷贝到backup
		for (int i = 1; i <= min(num, m); i++) {
			backup[i] = dp[u][i];
		}
		// 计算包含头节点的方法数，累加上
		for (int i = 1; i <= min(num, m); i++) {
			dp[u][i] = (dp[u][i] + backup[i - 1] * (num - i + 1) % MOD) % MOD;
		}
	}

	static void compute() {
		dfs(1, 0); // dfs是递归版
		for (int i = 0; i <= m; i++) {
			g[i] = dp[1][i] * fac[m - i] % MOD;
		}
		for (int k = 0; k <= m; k++) {
			for (int i = k; i <= m; i++) {
				if (((i - k) & 1) == 0) {
					f[k] = (f[k] + c[i][k] * g[i] % MOD) % MOD;
				} else {
					// -1 和 (MOD-1) 同余
					f[k] = (f[k] + c[i][k] * g[i] % MOD * (MOD - 1) % MOD) % MOD;
				}
			}
		}
	}

	// Kattio类IO效率很好，但还是不如StreamTokenizer
	// 只有StreamTokenizer无法正确处理时，才考虑使用这个类
	// 参考链接 : https://oi-wiki.org/lang/java-pro/
	// C++ 移植：原 java 的 PrintWriter + StringTokenizer 用 cin/cout 等价实现，
	//           接口保持 next / nextInt / nextLong / println 不变
	struct Kattio {
		string next() {
			string s;
			cin >> s;
			return s;
		}
		int nextInt() {
			int x;
			cin >> x;
			return x;
		}
		long long nextLong() {
			long long x;
			cin >> x;
			return x;
		}
		double nextDouble() {
			double x;
			cin >> x;
			return x;
		}
		void println(long long x) {
			cout << x << '\n';
		}
		void flush() {
			cout.flush();
		}
		void close() {
			cout.flush();
		}
	};
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using G = Code05_Game1;
	G::Kattio io;
	G::n = io.nextInt();
	G::m = G::n >> 1;
	G::build();
	string str = io.next();
	for (int i = 1; i <= G::n; i++) {
		G::arr[i] = str[i - 1] - '0';
	}
	for (int i = 1, u, v; i < G::n; i++) {
		u = io.nextInt();
		v = io.nextInt();
		G::addEdge(u, v);
		G::addEdge(v, u);
	}
	G::compute();
	for (int k = 0; k <= G::m; k++) {
		io.println(G::f[k]);
	}
	io.flush();
	io.close();
	return 0;
}
#endif