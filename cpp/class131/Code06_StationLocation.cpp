// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  Code06_StationLocation
// 题目：基站选址（洛谷 P2605）
//   n 个村庄排成一排，dist[i] 是 i 号村到 1 号村的距离，fix[i] 是建站安装费，
//   range[i] 是 i 号村的接收范围，warranty[i] 是没被任何基站服务时的赔偿费。
//   最多选 k 个村庄建基站，返回安装费 + 赔偿费的最小总花费。
// 题目链接：https://www.luogu.com.cn/problem/P2605
// 原文件  ：src/class131/Code06_StationLocation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_StationLocation.cpp -o Code06
// 提交洛谷时把结构体名改成 Main，可以通过所有用例
// 数据范围：1 <= n <= 20000，1 <= k <= 100，k <= n，
//           1 <= dist[i] <= 10^9，1 <= fix[i] <= 10^4，
//           1 <= range[i] <= 10^9，1 <= warranty[i] <= 10^4
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_StationLocation {

	inline static int n, k;

	// 因为要补充一个村庄(无穷远处)，所以村庄编号1~20001，那么空间为20002
	static const int MAXN = 20002;

	// 和1号村庄之间的距离
	inline static int dist[MAXN];

	// 安装费用
	inline static int fix[MAXN];

	// 接收范围
	inline static int range[MAXN];

	// 赔偿费用
	inline static int warranty[MAXN];

	// left[i]表示最左在第几号村庄建基站，i号村庄依然能获得服务
	inline static int left[MAXN];

	// right[i]表示最右在第几号村庄建基站，i号村庄依然能获得服务
	inline static int right[MAXN];

	// 链式前向星
	// 保存每个村庄的预警列表，i号村庄的预警列表是指
	// 如果只有一个基站建在i号村庄，现在这个基站要移动到i+1号村庄
	// 哪些村庄会从有服务变成无服务的状态
	inline static int head[MAXN];

	inline static int next[MAXN];

	inline static int to[MAXN];

	inline static int cnt;

	// 线段树维护最小值信息
	// C++ 移植说明：成员数组叫 min，会遮蔽 std::min，函数体里一律写 std::min
	inline static int min[MAXN << 2];

	// 线段树维护加的懒更新
	// C++ 移植说明：原 Java 的懒更新数组叫 add，和同名的 add(...) 区间加方法
	// 在 Java 里可以共存（方法和变量分属不同命名空间），C++ 的类作用域不允许同名，
	// 所以把懒更新数组改名为 addTag，方法名 add 保留。
	inline static int addTag[MAXN << 2];

	// 动态规划表
	// dp[t][i]表示最多建t个基站，并且最右的基站一定要建在i号村庄，1..i号村庄的最少花费
	// 因为dp[t][i]，只依赖dp[t-1][..]，所以能空间压缩变成一维数组
	inline static int dp[MAXN];

	// n是加上补充村庄(无穷远处)之后的村子数量
	// 所以dp[t][n]的值代表
	// 最右有一个单独的基站，去负责补充村庄，这一部分的花费是0
	// 剩余有最多t-1个基站，去负责真实出现的村庄，最少的总费用
	// 所以t一定要从1枚举到k+1，对应真实村子最多分到0个~k个基站的情况
	// 这么做可以减少边界讨论，课上进行了图解
	static int compute() {
		// 最多建t=1个基站的情况
		for (int i = 1, w = 0; i <= n; i++) {
			dp[i] = w + fix[i];
			for (int ei = head[i]; ei != 0; ei = next[ei]) {
				w += warranty[to[ei]];
			}
		}
		// 最多建t>=2个基站的情况
		for (int t = 2; t <= k + 1; t++) {
			build(1, n, 1);
			for (int i = 1; i <= n; i++) {
				if (i >= t) {
					dp[i] = std::min(dp[i], query(1, i - 1, 1, n, 1) + fix[i]);
				}
				for (int ei = head[i], uncover; ei != 0; ei = next[ei]) {
					uncover = to[ei];
					if (left[uncover] > 1) {
						add(1, left[uncover] - 1, warranty[uncover], 1, n, 1);
					}
				}
			}
		}
		return dp[n];
	}

	// 生成left[0..n]
	// 生成right[0..n]
	// 生成预警[0..n]
	static void prepare() {
		cnt = 1;
		for (int i = 1; i <= n; i++) {
			left[i] = search(dist[i] - range[i]);
			right[i] = search(dist[i] + range[i]);
			if (dist[right[i]] > dist[i] + range[i]) {
				// 如果if逻辑命中
				// 说明此时right[i]上建基站，其实i号村庄是收不到信号的
				// 此时right[i]要减1
				right[i]--;
			}
			// 生成预警列表
			// 比如right[3] = 17
			// 那么17号村庄的预警列表里有3
			addEdge(right[i], i);
		}
	}

	// 在dist数组中二分查找>=d的最左位置
	static int search(int d) {
		int l = 1, r = n, m;
		int ans = 0;
		while (l <= r) {
			m = (l + r) / 2;
			if (dist[m] >= d) {
				ans = m;
				r = m - 1;
			} else {
				l = m + 1;
			}
		}
		return ans;
	}

	// 链式前向星加边
	// 其实就是u的预警列表里增加v
	static void addEdge(int u, int v) {
		next[cnt] = head[u];
		to[cnt] = v;
		head[u] = cnt++;
	}

	// 下面所有方法都是线段树维护最小值的模版，没有任何修改
	static void up(int i) {
		min[i] = std::min(min[i << 1], min[i << 1 | 1]);
	}

	static void down(int i) {
		if (addTag[i] != 0) {
			lazy(i << 1, addTag[i]);
			lazy(i << 1 | 1, addTag[i]);
			addTag[i] = 0;
		}
	}

	static void lazy(int i, int v) {
		min[i] += v;
		addTag[i] += v;
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			min[i] = dp[l];
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		addTag[i] = 0;
	}

	static void add(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv);
		} else {
			down(i);
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static int query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return min[i];
		}
		down(i);
		int mid = (l + r) >> 1;
		int ans = INT_MAX;
		if (jobl <= mid) {
			ans = std::min(ans, query(jobl, jobr, l, mid, i << 1));
		}
		if (jobr > mid) {
			ans = std::min(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
		}
		return ans;
	}
};

#ifndef NO_MAIN
// 原 Java 的 main，输入输出格式完全保持一致
// 注意 dist[1] 不读入（隐含为 0），只读 dist[2..n]
int main() {
	using S = Code06_StationLocation;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> S::n >> S::k)) return 0;
	for (int i = 2; i <= S::n; i++) {
		cin >> S::dist[i];
	}
	for (int i = 1; i <= S::n; i++) {
		cin >> S::fix[i];
	}
	for (int i = 1; i <= S::n; i++) {
		cin >> S::range[i];
	}
	for (int i = 1; i <= S::n; i++) {
		cin >> S::warranty[i];
	}
	// 补充了一个村庄，认为在无穷远的位置，其他数据都是0
	S::dist[++S::n] = INT_MAX;
	S::fix[S::n] = 0;
	S::range[S::n] = 0;
	S::warranty[S::n] = 0;
	S::prepare();
	cout << S::compute() << "\n";
	return 0;
}
#endif