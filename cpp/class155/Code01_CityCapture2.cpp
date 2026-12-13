// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · Code01_CityCapture2
// 题目：城池攻占（洛谷 P3261）—— 与 Code01_CityCapture1 同一算法的第二个版本
// 原文件：src/class155/Code01_CityCapture2.java（该 java 文件里原本只是一段注释掉的 C++）
// 编译：g++ -std=c++17 -O2 -Wall Code01_CityCapture2.cpp -o Code02
// 提交时把结构体名改成 Main
// 与版本1的差别只在写法：孩子数组沿用原稿的 ls / rs，交换用 std::swap，
// 数组类型与逻辑完全一致。
// ============================================================
#include <iostream>

using namespace std;

// 城池攻占，C++版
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
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

struct Code01_CityCapture2 {

	static const int MAXN = 300001;

	static inline int n = 0, m = 0;

	static inline long long defend[MAXN];

	static inline int belong[MAXN];

	// 类名、字段名都保留原稿叫法，type 在这里只作成员名，与任何标准名不冲突
	static inline int type[MAXN];

	static inline long long gain[MAXN];

	static inline long long attack[MAXN];

	static inline int first[MAXN];

	static inline int deep[MAXN];

	static inline int top[MAXN];

	static inline int sacrifice[MAXN];

	static inline int die[MAXN];

	// 原稿里孩子数组叫 ls / rs，照抄
	static inline int ls[MAXN];

	static inline int rs[MAXN];

	static inline int dist[MAXN];

	static inline long long mul[MAXN];

	static inline long long add[MAXN];

	static void prepare() {
		dist[0] = -1;
		for (int i = 1; i <= m; i++) {
			ls[i] = rs[i] = dist[i] = 0;
			mul[i] = 1;
			add[i] = 0;
		}
		// 移植修正：原 java 只清 1..n，漏了下标 0。belong[1] == 0，
		// 根城市的幸存者最终被并进 top[0]，同进程反复跑时旧堆会污染新堆（成环 -> while 死循环）。
		for (int i = 0; i <= n; i++) {
			sacrifice[i] = top[i] = 0;
		}
	}

	// 初始化入口：main / tests 里显式调用（原版依赖数组全新，重复跑要自己清）
	// die 按骑士编号下标（1..m），deep 按城市编号下标（1..n），范围不同别清错
	static void init() {
		prepare();
		for (int i = 0; i <= m; i++) {
			die[i] = 0;
		}
		for (int i = 0; i <= n; i++) {
			deep[i] = 0;
		}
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
			int l = ls[i];
			int r = rs[i];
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
		if (attack[i] > attack[j]) {
			swap(i, j);
		}
		down(i);
		rs[i] = merge(rs[i], j);
		if (dist[ls[i]] < dist[rs[i]]) {
			swap(ls[i], rs[i]);
		}
		dist[i] = dist[rs[i]] + 1;
		return i;
	}

	static int pop(int i) {
		down(i);
		int ans = merge(ls[i], rs[i]);
		ls[i] = rs[i] = dist[i] = 0;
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
	using T = Code01_CityCapture2;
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