// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code01_CityCapture1
// 题目：城池攻占（洛谷 P3261）
//   一棵城市树，1 号城市是根，belong[i] < i；
//   每个城市有防御值 defend，2..n 号城市还有奖励（type=0 加 gain，type=1 乘 gain）；
//   m 个骑士各有攻击力和第一次攻击的城市，攻击力 >= 防御值就攻占、拿奖励、继续打上级，
//   否则死在当前城市。输出每个城市牺牲的骑士数，以及每个骑士攻占的城市数。
//   1 <= n、m <= 3 * 10^5，攻击值的增减不超过 long 范围。
// 题目链接：https://www.luogu.com.cn/problem/P3261
// 原文件  ：src/class155/Code01_CityCapture1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CityCapture1.cpp -o Code01
// 提交时把结构体名改成 Main（原 java 注释就是这么要求的）
// 思路    ：每个城市一个"小根堆左偏树"装骑士，堆按攻击力组织；
//           乘法/加法做成懒标记，堆顶攻击力 < 防御值就 pop（牺牲），
//           然后把整堆并到父亲城市，沿编号从大到小扫一遍即可。
// ============================================================
#include <iostream>
#include <algorithm>

using namespace std;

// 城池攻占，java版
// 一共有n个城市，1号城市是城市树的头，每个城市都有防御值、上级城市编号、奖励类型、奖励值
// 如果奖励类型为0，任何骑士攻克这个城市后，攻击力会加上奖励值
// 如果奖励类型为1，任何骑士攻克这个城市后，攻击力会乘以奖励值
// 任何城市的上级编号 < 这座城市的编号，1号城市没有上级城市编号、奖励类型、奖励值
// 一共有m个骑士，每个骑士都有攻击力、第一次攻击的城市
// 如果骑士攻击力 >= 城市防御值，当前城市会被攻占，骑士获得奖励，继续攻击上级城市
// 如果骑士攻击力  < 城市防御值，那么骑士会在该城市牺牲，没有后续动作了
// 所有骑士都是独立的，不会影响其他骑士攻击这座城池的结果
// 打印每个城市牺牲的骑士数量，打印每个骑士攻占的城市数量
// 1 <= n、m <= 3 * 10^5，攻击值的增加也不会超过long类型范围
// 测试链接 : https://www.luogu.com.cn/problem/P3261
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

struct Code01_CityCapture1 {

	static const int MAXN = 300001;

	static inline int n = 0, m = 0;

	// 城市防御值
	static inline long long defend[MAXN];

	// 上级城市编号
	static inline int belong[MAXN];

	// 奖励类型
	static inline int type[MAXN];

	// 奖励值
	static inline long long gain[MAXN];

	// 骑士攻击力
	static inline long long attack[MAXN];

	// 骑士第一次攻击的城市
	static inline int first[MAXN];

	// 城市在城市树中的深度
	static inline int deep[MAXN];

	// 城市拥有的骑士列表，用小根堆左偏树组织，最弱的骑士是头
	static inline int top[MAXN];

	// 每个城市牺牲人数统计
	static inline int sacrifice[MAXN];

	// 每个骑士死在了什么城市
	static inline int die[MAXN];

	// 左偏树需要
	static inline int left[MAXN];

	static inline int right[MAXN];

	static inline int dist[MAXN];

	// 懒更新信息，攻击力应该乘多少
	static inline long long mul[MAXN];

	// 懒更新信息，攻击力应该加多少
	static inline long long add[MAXN];

	static void prepare() {
		dist[0] = -1;
		for (int i = 1; i <= m; i++) {
			left[i] = right[i] = dist[i] = 0;
			mul[i] = 1;
			add[i] = 0;
		}
		// 移植修正：原 java 只清 1..n，漏了下标 0。
		// 0 号城市不存在，但 belong[1] == 0，根城市清完幸存者后会把整堆并进 top[0]。
		// 单次运行里这只是个垃圾堆，无所谓；可 tests.cpp 在同一进程里反复跑多轮，
		// 上一轮留在 top[0] 的旧左偏树会被并进下一轮的新堆，指针成环，
		// compute 里"堆顶攻击力 < 防御值就 pop"的 while 永远退不出来（曾卡死在第 207 轮）。
		// 所以这里必须从 0 开始清。
		for (int i = 0; i <= n; i++) {
			sacrifice[i] = top[i] = 0;
		}
	}

	// 初始化入口：清空上一轮的残留结果，main / tests 里显式调用
	// （原版靠"数组全新"保证 die、deep 为 0，这里补清，方便同进程多轮对拍）
	// die 按骑士编号下标（1..m），deep 按城市编号下标（1..n），两者范围不同，别清错
	static void init() {
		prepare();
		fill(die, die + m + 1, 0);
		fill(deep, deep + n + 1, 0);
	}

	static void upgrade(int i, int t, long long v) {
		if (t == 0) {
			attack[i] += v;
			add[i] += v;
		} else {
			attack[i] *= v;
			mul[i] *= v;
			add[i] *= v;
		}
	}

	static void down(int i) {
		if (mul[i] != 1 || add[i] != 0) {
			int l = left[i];
			int r = right[i];
			if (l != 0) {
				attack[l] = attack[l] * mul[i] + add[i];
				mul[l] = mul[l] * mul[i];
				add[l] = add[l] * mul[i] + add[i];
			}
			if (r != 0) {
				attack[r] = attack[r] * mul[i] + add[i];
				mul[r] = mul[r] * mul[i];
				add[r] = add[r] * mul[i] + add[i];
			}
			mul[i] = 1;
			add[i] = 0;
		}
	}

	static int merge(int i, int j) {
		if (i == 0 || j == 0) {
			return i + j;
		}
		int tmp;
		if (attack[i] > attack[j]) {
			tmp = i;
			i = j;
			j = tmp;
		}
		down(i);
		right[i] = merge(right[i], j);
		if (dist[left[i]] < dist[right[i]]) {
			tmp = left[i];
			left[i] = right[i];
			right[i] = tmp;
		}
		dist[i] = dist[right[i]] + 1;
		return i;
	}

	static int pop(int i) {
		down(i);
		int ans = merge(left[i], right[i]);
		left[i] = right[i] = dist[i] = 0;
		return ans;
	}

	static void compute() {
		deep[1] = 1;
		for (int i = 2; i <= n; i++) {
			deep[i] = deep[belong[i]] + 1;
		}
		for (int i = 1; i <= m; i++) {
			if (top[first[i]] == 0) {
				top[first[i]] = i;
			} else {
				top[first[i]] = merge(top[first[i]], i);
			}
		}
		for (int i = n; i >= 1; i--) {
			while (top[i] != 0 && attack[top[i]] < defend[i]) {
				die[top[i]] = i;
				sacrifice[i]++;
				top[i] = pop(top[i]);
			}
			if (top[i] != 0) {
				upgrade(top[i], type[i], gain[i]);
				if (top[belong[i]] == 0) {
					top[belong[i]] = top[i];
				} else {
					top[belong[i]] = merge(top[belong[i]], top[i]);
				}
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	using T = Code01_CityCapture1;
	cin >> T::n >> T::m;
	T::init();
	for (int i = 1; i <= T::n; i++) {
		cin >> T::defend[i];
	}
	for (int i = 2; i <= T::n; i++) {
		cin >> T::belong[i] >> T::type[i] >> T::gain[i];
	}
	for (int i = 1; i <= T::m; i++) {
		cin >> T::attack[i] >> T::first[i];
	}
	T::compute();
	for (int i = 1; i <= T::n; i++) {
		cout << T::sacrifice[i] << "\n";
	}
	for (int i = 1; i <= T::m; i++) {
		cout << T::deep[T::first[i]] - T::deep[T::die[i]] << "\n";
	}
	return 0;
}
#endif