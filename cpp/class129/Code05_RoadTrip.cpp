// ============================================================
// 第 129 集【扩展】动态规划优化专题3-倍增优化  ·  Code05_RoadTrip
// 题目：开车旅行（洛谷 P1081）
//   n 个城市在数轴上，a、b 从 s 出发向右旅行：a 开车时去右侧第二近的城市，
//   b 开车时去右侧第一近的城市（近的定义同 Code04），a 先开、此后每到一个点换人。
//   总距离超过 x 或轮到的人右侧无点可选则停止。
//   问题1：给定 x0，在 1~n-1 中选出发点使 a 行驶距离 / b 行驶距离 最小（并列取 arr 值最大）。
//   问题2：m 次询问 (s, x)，输出 a、b 各自行驶的总距离。
// 题目链接：https://www.luogu.com.cn/problem/P1081
// 原文件  ：src/class129/Code05_RoadTrip.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_RoadTrip.cpp -o Code05
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
//
// 与原版的差异（已在注释中标明原因）：
//   1. 原版 delete 是 C++ 关键字，改名为 del，逻辑不变。
//   2. 原版 time/stdist/sta/stb/a/b 都用 int。倍增表里的“总距离”会累加到 2e14 量级，
//      int 会溢出；这里统一改成 long long（x <= 1e9，逻辑不变，只是不再溢出）。
//   3. 原版 rank/next 与 <algorithm>/<iterator> 名字相近，这里改成 rank_/next_，逻辑不变。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_RoadTrip {

	static const int MAXN = 100002;
	static const int MAXP = 20;

	inline static int arr[MAXN];

	inline static int to1[MAXN];
	inline static int dist1[MAXN];
	inline static int to2[MAXN];
	inline static int dist2[MAXN];

	inline static int rank_[MAXN][2];
	inline static int last[MAXN];
	inline static int next_[MAXN];

	// stto[i][p] : 从i位置出发，a和b轮流开2^p轮之后，车到达了几号点
	inline static int stto[MAXN][MAXP + 1];

	// stdist[i][p] : 从i位置出发，a和b轮流开2^p轮之后，总距离是多少
	inline static long long stdist[MAXN][MAXP + 1];

	// sta[i][p] : 从i位置出发，a和b轮流开2^p轮之后，a行驶了多少距离
	inline static long long sta[MAXN][MAXP + 1];

	// stb[i][p] : 从i位置出发，a和b轮流开2^p轮之后，b行驶了多少距离
	inline static long long stb[MAXN][MAXP + 1];

	inline static int n, m;

	static void near() {
		for (int i = 1; i <= n; i++) {
			rank_[i][0] = i;
			rank_[i][1] = arr[i];
		}
		// 等价于 Arrays.sort(rank, 1, n + 1, (a, b) -> a[1] - b[1])
		vector<int> order(n);
		iota(order.begin(), order.end(), 1);
		sort(order.begin(), order.end(), [](int a, int b) {
			return arr[a] < arr[b];
		});
		for (int i = 1; i <= n; i++) {
			rank_[i][0] = order[i - 1];
			rank_[i][1] = arr[order[i - 1]];
		}
		rank_[0][0] = 0;
		rank_[n + 1][0] = 0;
		for (int i = 1; i <= n; i++) {
			last[rank_[i][0]] = rank_[i - 1][0];
			next_[rank_[i][0]] = rank_[i + 1][0];
		}
		for (int i = 1; i <= n; i++) {
			to1[i] = 0;
			dist1[i] = 0;
			to2[i] = 0;
			dist2[i] = 0;
			update(i, last[i]);
			update(i, last[last[i]]);
			update(i, next_[i]);
			update(i, next_[next_[i]]);
			del(i);
		}
	}

	static void update(int i, int j) {
		if (j == 0) {
			return;
		}
		int dist = (int)llabs((long long)arr[i] - (long long)arr[j]);
		if (to1[i] == 0 || dist < dist1[i] || (dist == dist1[i] && arr[j] < arr[to1[i]])) {
			to2[i] = to1[i];
			dist2[i] = dist1[i];
			to1[i] = j;
			dist1[i] = dist;
		} else if (to2[i] == 0 || dist < dist2[i] || (dist == dist2[i] && arr[j] < arr[to2[i]])) {
			to2[i] = j;
			dist2[i] = dist;
		}
	}

	// 双向链表中删掉i位置（原方法名 delete 是 C++ 关键字，改名 del）
	static void del(int i) {
		int l = last[i];
		int r = next_[i];
		if (l != 0) {
			next_[l] = r;
		}
		if (r != 0) {
			last[r] = l;
		}
	}

	static void st() {
		// 倍增初始化
		for (int i = 1; i <= n; i++) {
			stto[i][0] = to1[to2[i]];
			stdist[i][0] = (long long)dist2[i] + dist1[to2[i]];
			sta[i][0] = dist2[i];
			stb[i][0] = dist1[to2[i]];
		}
		// 生成倍增表
		for (int p = 1; p <= MAXP; p++) {
			for (int i = 1; i <= n; i++) {
				stto[i][p] = stto[stto[i][p - 1]][p - 1];
				if (stto[i][p] != 0) {
					stdist[i][p] = stdist[i][p - 1] + stdist[stto[i][p - 1]][p - 1];
					sta[i][p] = sta[i][p - 1] + sta[stto[i][p - 1]][p - 1];
					stb[i][p] = stb[i][p - 1] + stb[stto[i][p - 1]][p - 1];
				}
			}
		}
	}

	static int best(int x0) {
		int ans = 0;
		double minv = DBL_MAX;
		double cur;
		for (int i = 1; i < n; i++) {
			travel(i, x0);
			// cur这么设置更安全一些
			cur = b == 0 ? DBL_MAX : ((double)a / (double)b);
			if (ans == 0 || cur < minv || (cur == minv && arr[i] > arr[ans])) {
				ans = i;
				minv = cur;
			}
		}
		return ans;
	}

	inline static long long a, b;

	static void travel(int s, long long x) {
		a = 0;
		b = 0;
		for (int p = MAXP; p >= 0; p--) {
			if (stto[s][p] != 0 && x >= stdist[s][p]) {
				x -= stdist[s][p];
				a += sta[s][p];
				b += stb[s][p];
				s = stto[s][p];
			}
		}
		if (dist2[s] <= x) {
			a += dist2[s];
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> Code05_RoadTrip::n;
	for (int i = 1; i <= Code05_RoadTrip::n; i++) {
		cin >> Code05_RoadTrip::arr[i];
	}
	Code05_RoadTrip::near();
	Code05_RoadTrip::st();
	int x0;
	cin >> x0;
	cout << Code05_RoadTrip::best(x0) << "\n";
	cin >> Code05_RoadTrip::m;
	for (int i = 1; i <= Code05_RoadTrip::m; i++) {
		int s, x;
		cin >> s >> x;
		Code05_RoadTrip::travel(s, x);
		cout << Code05_RoadTrip::a << " " << Code05_RoadTrip::b << "\n";
	}
	return 0;
}
#endif