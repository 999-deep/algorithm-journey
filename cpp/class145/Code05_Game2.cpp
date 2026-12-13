// ============================================================
// 第 145 集【扩展】二项式反演的四种形式、证明、相关题目  ·  Code05_Game2
// 题目：游戏（迭代版，洛谷 P6478）
//   一共有 n 个节点（n <= 5000，n 为偶数），其中 m = n/2 个点属于小 A，m 个点属于小 B；
//   n-1 条边组成一棵树，1 号节点是根。m 回合，每回合两人各选一个自己拥有、且没选过的点。
//   小 A 当前点的子树里有小 B 当前点，小 A 胜；反之小 B 胜；否则平局。
//   打印 k = 0..m 时「恰好出现 k 次非平局」的游戏方法数，对 998244353 取模。
//   两场游戏不同 ⟺ 存在小 A 的点 x，小 B 在 A 选 x 的那回合选的点不同。
// 题目链接：https://www.luogu.com.cn/problem/P6478
// 原文件  ：src/class145/Code05_Game2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Game2.cpp -o Code05
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// 本文件是 Code05_Game1 的迭代版：把递归 dfs 换成手写栈，避免链状树递归太深爆栈
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Game2 {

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

	// 迭代版
	// ufe是为了实现迭代版而准备的栈
	// 不会改，看讲解118，讲了怎么从递归版改成迭代版
	inline static int ufe[MAXN][3];

	inline static int stackSize, u, fa, e;

	static void push(int u, int fa, int e) {
		ufe[stackSize][0] = u;
		ufe[stackSize][1] = fa;
		ufe[stackSize][2] = e;
		stackSize++;
	}

	static void pop() {
		--stackSize;
		u = ufe[stackSize][0];
		fa = ufe[stackSize][1];
		e = ufe[stackSize][2];
	}

	// 迭代版
	static void dfs(int root) {
		stackSize = 0;
		push(root, 0, -1);
		int v, num;
		while (stackSize > 0) {
			pop();
			if (e == -1) { // 第一次来到当前节点，设置初始值
				size[u] = 1;
				belong[u][arr[u]] = 1;
				dp[u][0] = 1;
				e = head[u];
			} else { // 不是第一次来到当前节点
				v = to[e];
				if (v != fa) { // 之前的孩子，dfs过程计算完了，所以用之前孩子的信息，更新当前节点的信息
					for (int i = 0; i <= min(size[u] / 2, m); i++) {
						backup[i] = dp[u][i];
						dp[u][i] = 0;
					}
					for (int l = 0; l <= min(size[u] / 2, m); l++) {
						for (int r = 0; r <= min(size[v] / 2, m - l); r++) {
							dp[u][l + r] = (dp[u][l + r] + backup[l] * dp[v][r] % MOD) % MOD;
						}
					}
					size[u] += size[v];
					belong[u][0] += belong[v][0];
					belong[u][1] += belong[v][1];
				}
				// 来到去往下一个孩子的边
				e = next[e];
			}
			if (e != 0) { // 还有后续子树
				push(u, fa, e);
				if (to[e] != fa) {
					push(to[e], u, -1);
				}
			} else { // 没有后续子树，最后计算包含头节点的方法数
				num = belong[u][arr[u] ^ 1];
				for (int i = 1; i <= min(num, m); i++) {
					backup[i] = dp[u][i];
				}
				for (int i = 1; i <= min(num, m); i++) {
					dp[u][i] = (dp[u][i] + backup[i - 1] * (num - i + 1) % MOD) % MOD;
				}
			}
		}
	}

	static void compute() {
		dfs(1); // dfs是迭代版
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
	using G = Code05_Game2;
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