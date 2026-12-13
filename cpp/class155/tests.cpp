// ============================================================
// 第 155 集【挺难】左偏树和懒更新、可持久化左偏树、k短路问题 · tests.cpp
// 把本集 5 个题目、10 个实现文件全部 #define NO_MAIN 后 include 进来做真跑验证：
//   Code01 城池攻占（洛谷 P3261）      —— 随机对拍 + 边界 + 最大规模冒烟
//   Code02 棘手的操作（洛谷 P3273）    —— 随机对拍（含负值/同集合合并）+ 最大规模冒烟
//   Code03 可持久化左偏树对数器         —— 独立暴力对拍（std::multiset 全量拷贝）+ 原对数器
//   Code04 Y的积木（洛谷 P2409）        —— 暴力枚举全组合对拍 + 最大规模冒烟
//   Code05 k短路（洛谷 P2483）          —— 暴力枚举全部走法对拍 + 手算样例 + 最大规模冒烟
// 编译（PowerShell 里 -Wl,--stack 必须整体加引号）：
//   g++ -std=c++17 -O2 -Wall tests.cpp "-Wl,--stack,268435456" -o tests
// 运行：.\tests
// 任何一处不符就打印 "FAIL: ..." 并 exit(1)；全部通过打印 "all pass"。
// ============================================================
#define NO_MAIN

#include "Code01_CityCapture1.cpp"
#include "Code01_CityCapture2.cpp"
#include "Code02_TrickyOperation1.cpp"
#include "Code02_TrickyOperation2.cpp"
#include "Code03_PersistentLeftistTree1.cpp"
#include "Code03_PersistentLeftistTree2.cpp"
#include "Code04_Blocks1.cpp"
#include "Code04_Blocks2.cpp"
#include "Code05_KShortestPath1.cpp"
#include "Code05_KShortestPath2.cpp"

#include <cstdio>
#include <cstdlib>
#include <climits>
#include <random>
#include <vector>
#include <string>
#include <sstream>
#include <set>
#include <array>
#include <algorithm>

using namespace std;

// 固定种子，保证每次跑同样的用例
static mt19937 rng(1552026u);

static int rnd(int lo, int hi) {
	return lo + (int) (rng() % (unsigned) (hi - lo + 1));
}

static string num2str(long long v) {
	ostringstream os;
	os << v;
	return os.str();
}

static void failMsg(const string& tag, const string& msg) {
	cout << "FAIL: [" << tag << "] " << msg << "\n";
	cout.flush();
	exit(1);
}

// ============================================================
// 一、Code01 城池攻占（洛谷 P3261）
// 暴力：按城市编号从 n 到 1 处理，把该城市所有骑士里攻击力 < defend 的直接牺牲，
//       剩下的整体按 type/gain 变换后交给父亲城市（升级是整堆统一变换，与顺序无关）
// ============================================================
struct Case01 {
	int n = 0, m = 0;
	vector<long long> defend;   // 1..n
	vector<int> belong;         // 2..n，父亲城市
	vector<int> type;           // 2..n
	vector<long long> gain;     // 2..n
	vector<long long> attack;   // 1..m
	vector<int> first;          // 1..m，骑士初始所在城市
};

static void brute01(const Case01& cs, vector<long long>& sac, vector<long long>& kdep) {
	int n = cs.n, m = cs.m;
	vector<int> deep(n + 1, 0);
	deep[1] = 1;
	for (int i = 2; i <= n; i++) {
		deep[i] = deep[cs.belong[i]] + 1;
	}
	vector<vector<pair<long long, int>>> vs(n + 1);
	for (int k = 1; k <= m; k++) {
		vs[cs.first[k]].push_back({cs.attack[k], k});
	}
	sac.assign(n + 1, 0);
	// kdep[k] 就是原题输出的"骑士k走过的城市数" = deep[初始城市] - deep[牺牲城市]（活着时牺牲城市记为 0）
	kdep.assign(m + 1, 0);
	for (int k = 1; k <= m; k++) {
		kdep[k] = deep[cs.first[k]];
	}
	for (int i = n; i >= 1; i--) {
		vector<pair<long long, int>> keep;
		for (auto& p : vs[i]) {
			if (p.first < cs.defend[i]) {
				sac[i]++;
				kdep[p.second] -= deep[i];
			} else {
				keep.push_back(p);
			}
		}
		vs[i].clear();
		if (i > 1) {
			for (auto& p : keep) {
				p.first = cs.type[i] == 0 ? p.first + cs.gain[i] : p.first * cs.gain[i];
				vs[cs.belong[i]].push_back(p);
			}
		}
	}
}

// 两个版本的接口完全一样：n / m / defend / belong / type / gain / attack / first / init() / compute()
// sacrifice[] 与 die[] / deep[] 是 public 字段，直接读
template <class T>
static void runOne01(const Case01& cs, const vector<long long>& sacB, const vector<long long>& depB,
		const string& tag) {
	T::n = cs.n;
	T::m = cs.m;
	for (int i = 1; i <= cs.n; i++) {
		T::defend[i] = cs.defend[i];
	}
	for (int i = 2; i <= cs.n; i++) {
		T::belong[i] = cs.belong[i];
		T::type[i] = cs.type[i];
		T::gain[i] = cs.gain[i];
	}
	for (int i = 1; i <= cs.m; i++) {
		T::attack[i] = cs.attack[i];
		T::first[i] = cs.first[i];
	}
	T::init();
	T::compute();
	for (int i = 1; i <= cs.n; i++) {
		if (T::sacrifice[i] != sacB[i]) {
			failMsg(tag, "城市 " + num2str(i) + " 牺牲人数 期望 " + num2str(sacB[i]) + " 实际 "
					+ num2str(T::sacrifice[i]) + "（n=" + num2str(cs.n) + " m=" + num2str(cs.m) + "）");
		}
	}
	for (int i = 1; i <= cs.m; i++) {
		long long got = T::deep[T::first[i]] - T::deep[T::die[i]];
		if (got != depB[i]) {
			failMsg(tag, "骑士 " + num2str(i) + " 走过的城市数 期望 " + num2str(depB[i]) + " 实际 "
					+ num2str(got) + "（n=" + num2str(cs.n) + " m=" + num2str(cs.m) + "）");
		}
	}
}

static void test01() {
	// 1) 固定手算用例
	cout << "  [01-1] 手算" << endl;
	{
		// 城市：1(防5) - 2(防1, *2) - 3(防10, +1)，骑士 3 个
		// 骑士1: 攻击4 在城1；骑士2: 攻击1 在城3；骑士3: 攻击6 在城2
		Case01 cs;
		cs.n = 3;
		cs.m = 3;
		cs.defend = {0, 5, 1, 10};
		cs.belong = {0, 0, 1, 2};
		cs.type = {0, 0, 1, 0};
		cs.gain = {0, 0, 2, 1};
		cs.attack = {0, 4, 1, 6};
		cs.first = {0, 1, 3, 2};
		vector<long long> sac, kdep;
		brute01(cs, sac, kdep);
		// 城3: 骑士2 攻击1 >= 10? 否 -> 牺牲于城3，deep=3；无剩余
		// 城2: 骑士3 攻击6 >= 1，升级 *2 -> 12，交给城1
		// 城1: 骑士1 攻击4, 骑士3 12，防5 -> 骑士1牺牲于城1(deep=1)；骑士3留守
		if (sac[1] != 1 || sac[2] != 0 || sac[3] != 1) {
			failMsg("01 手算", "暴力自己的结果就不对");
		}
		// 骑士1 死在城1（0 步）、骑士2 死在城3（0 步）、骑士3 从城2 一路活到城1（2 个城市）
		if (kdep[1] != 0 || kdep[2] != 0 || kdep[3] != 2) {
			failMsg("01 手算", "暴力自己的结果就不对(2)");
		}
		runOne01<Code01_CityCapture1>(cs, sac, kdep, "01 手算 v1");
		runOne01<Code01_CityCapture2>(cs, sac, kdep, "01 手算 v2");
	}
	// 2) 随机对拍
	cout << "  [01-2] 随机 400" << endl;
	for (int round = 0; round < 400; round++) {
		if (round % 100 == 0) {
			cout << "    随机轮次 " << round << endl;
		}
		Case01 cs;
		cs.n = rnd(1, 8);
		cs.m = rnd(1, 12);
		cs.defend.assign(cs.n + 1, 0);
		cs.belong.assign(cs.n + 1, 0);
		cs.type.assign(cs.n + 1, 0);
		cs.gain.assign(cs.n + 1, 0);
		cs.attack.assign(cs.m + 1, 0);
		cs.first.assign(cs.m + 1, 0);
		for (int i = 1; i <= cs.n; i++) {
			cs.defend[i] = rnd(1, 40);
		}
		for (int i = 2; i <= cs.n; i++) {
			cs.belong[i] = rnd(1, i - 1);
			cs.type[i] = rnd(0, 1);
			cs.gain[i] = cs.type[i] == 0 ? rnd(1, 6) : rnd(1, 2);
		}
		for (int i = 1; i <= cs.m; i++) {
			cs.attack[i] = rnd(1, 50);
			cs.first[i] = rnd(1, cs.n);
		}
		vector<long long> sac, kdep;
		brute01(cs, sac, kdep);
		runOne01<Code01_CityCapture1>(cs, sac, kdep, "01 随机 v1");
		runOne01<Code01_CityCapture2>(cs, sac, kdep, "01 随机 v2");
	}
	// 3) 边界：单城市单骑士；全等攻击力；骑士全在根；防御力极小（全灭）
	cout << "  [01-3] 边界" << endl;
	{
		Case01 cs;
		cs.n = 1;
		cs.m = 1;
		cs.defend = {0, 1};
		cs.belong = {0, 0};
		cs.type = {0, 0};
		cs.gain = {0, 0};
		cs.attack = {0, 100};
		cs.first = {0, 1};
		vector<long long> sac, kdep;
		brute01(cs, sac, kdep);
		runOne01<Code01_CityCapture1>(cs, sac, kdep, "01 边界-单点 v1");
		runOne01<Code01_CityCapture2>(cs, sac, kdep, "01 边界-单点 v2");

		// 全等攻击力 + 全在根 + 防御力极小
		cs.n = 6;
		cs.m = 10;
		cs.defend.assign(cs.n + 1, 1);
		cs.belong.assign(cs.n + 1, 0);
		cs.type.assign(cs.n + 1, 0);
		cs.gain.assign(cs.n + 1, 1);
		for (int i = 2; i <= cs.n; i++) {
			cs.belong[i] = i - 1;
		}
		cs.attack.assign(cs.m + 1, 7);
		cs.first.assign(cs.m + 1, 1);
		brute01(cs, sac, kdep);
		runOne01<Code01_CityCapture1>(cs, sac, kdep, "01 边界-全等 v1");
		runOne01<Code01_CityCapture2>(cs, sac, kdep, "01 边界-全等 v2");

		// 防御力极大且 type=1 gain=1（升级无效果），骑士一个都不死
		cs.n = 5;
		cs.m = 9;
		cs.defend.assign(cs.n + 1, 1000000000LL);
		cs.belong.assign(cs.n + 1, 0);
		cs.type.assign(cs.n + 1, 1);
		cs.gain.assign(cs.n + 1, 1);
		for (int i = 2; i <= cs.n; i++) {
			cs.belong[i] = rnd(1, i - 1);
		}
		cs.attack.assign(cs.m + 1, 0);
		cs.first.assign(cs.m + 1, 0);
		for (int i = 1; i <= cs.m; i++) {
			cs.attack[i] = rnd(1, 1000);
			cs.first[i] = rnd(1, cs.n);
		}
		brute01(cs, sac, kdep);
		runOne01<Code01_CityCapture1>(cs, sac, kdep, "01 边界-全活 v1");
		runOne01<Code01_CityCapture2>(cs, sac, kdep, "01 边界-全活 v2");
	}
	// 4) 最大规模冒烟：n = m = 300000（不再对拍，只要求不崩、时间可接受）
	cout << "  [01-4] 规模生成" << endl;
	{
		int n = 300000, m = 300000;
		Case01 cs;
		cs.n = n;
		cs.m = m;
		cs.defend.assign(n + 1, 0);
		cs.belong.assign(n + 1, 0);
		cs.type.assign(n + 1, 0);
		cs.gain.assign(n + 1, 0);
		cs.attack.assign(m + 1, 0);
		cs.first.assign(m + 1, 0);
		for (int i = 1; i <= n; i++) {
			cs.defend[i] = rnd(1, 1000000000);
		}
		for (int i = 2; i <= n; i++) {
			cs.belong[i] = rnd(1, i - 1);
			cs.type[i] = rnd(0, 1);
			// 乘法一律乘 1，避免随机数据里 long long 溢出（题目也保证结果不超 1e18）
			cs.gain[i] = cs.type[i] == 0 ? rnd(1, 1000) : 1;
		}
		for (int i = 1; i <= m; i++) {
			cs.attack[i] = rnd(1, 1000000000);
			cs.first[i] = rnd(1, n);
		}
		vector<long long> sac, kdep;
		brute01(cs, sac, kdep);
		runOne01<Code01_CityCapture1>(cs, sac, kdep, "01 规模 v1");
		runOne01<Code01_CityCapture2>(cs, sac, kdep, "01 规模 v2");
	}
	cout << "01 CityCapture      pass（手算 1 + 随机 400 + 边界 3 + 规模 300000）" << endl;
}

// ============================================================
// 二、Code02 棘手的操作（洛谷 P3273）
// 暴力：集合就用"标签"表示，每次整体加值直接扫一遍，n 很小
// 操作码：0=U(x,y) 1=A1(x,v) 2=A2(x,v) 3=A3(v) 4=F1(x) 5=F2(x) 6=F3()
// ============================================================
template <class T>
static void runOne02(int n, const vector<int>& ini, const vector<array<int, 3>>& ops, const string& tag) {
	vector<long long> val(n + 1);
	vector<int> comp(n + 1);
	for (int i = 1; i <= n; i++) {
		val[i] = ini[i];
		comp[i] = i;
	}
	T::n = n;
	for (int i = 1; i <= n; i++) {
		T::num[i] = ini[i];
	}
	T::init();
	for (size_t k = 0; k < ops.size(); k++) {
		int c = ops[k][0], a = ops[k][1], b = ops[k][2];
		long long expv = 0;
		bool isQuery = false;
		if (c == 0) {
			int ca = comp[a], cb = comp[b];
			if (ca != cb) {
				for (int j = 1; j <= n; j++) {
					if (comp[j] == cb) {
						comp[j] = ca;
					}
				}
			}
		} else if (c == 1) {
			// 修正（对拍器 bug，非实现 bug）：A1 是只给 x 这一个元素加 v
			val[a] += b;
		} else if (c == 2) {
			for (int j = 1; j <= n; j++) {
				if (comp[j] == comp[a]) {
					val[j] += b;
				}
			}
		} else if (c == 3) {
			for (int j = 1; j <= n; j++) {
				val[j] += a;
			}
		} else if (c == 4) {
			// 修正（对拍器 bug）：操作码 4 是 F1(x)，打印单点值
			expv = val[a];
			isQuery = true;
		} else if (c == 5) {
			// 修正（对拍器 bug）：操作码 5 是 F2(x)，打印集合最大值
			expv = LLONG_MIN;
			for (int j = 1; j <= n; j++) {
				if (comp[j] == comp[a]) {
					expv = max(expv, val[j]);
				}
			}
			isQuery = true;
		} else {
			expv = *max_element(val.begin() + 1, val.end());
			isQuery = true;
		}
		long long got = 0;
		if (c == 0) {
			T::u(a, b);
		} else if (c == 1) {
			T::a1(a, b);
		} else if (c == 2) {
			T::a2(a, b);
		} else if (c == 3) {
			T::a3(a);
		} else if (c == 4) {
			got = T::f1(a);
		} else if (c == 5) {
			got = T::f2(a);
		} else {
			got = T::f3();
		}
		if (isQuery && got != expv) {
			failMsg(tag, "第 " + num2str((long long) k) + " 个操作(码 " + num2str(c) + " x=" + num2str(a)
					+ " y=" + num2str(b) + ") 期望 " + num2str(expv) + " 实际 " + num2str(got)
					+ "（n=" + num2str(n) + "）");
		}
	}
}

// 规模冒烟：只跑实现本身，不跟 O(n) 暴力比对（n=300000 时暴力要 9e10 次，跑不动），
// 末了用廉价不变量兜底：单点值 <= 所在集合最大值 <= 全局最大值
template <class T>
static void smokeOne02(int n, const vector<int>& ini, const vector<array<int, 3>>& ops, const string& tag) {
	T::n = n;
	for (int i = 1; i <= n; i++) {
		T::num[i] = ini[i];
	}
	T::init();
	long long queried = 0;
	for (size_t k = 0; k < ops.size(); k++) {
		int c = ops[k][0], a = ops[k][1], b = ops[k][2];
		if (c == 0) {
			T::u(a, b);
		} else if (c == 1) {
			T::a1(a, b);
		} else if (c == 2) {
			T::a2(a, b);
		} else if (c == 3) {
			T::a3(a);
		} else if (c == 4) {
			T::f1(a);
			queried++;
		} else if (c == 5) {
			T::f2(a);
			queried++;
		} else {
			T::f3();
			queried++;
		}
	}
	long long glob = T::f3();
	for (int i = 1; i <= n; i++) {
		long long one = T::f1(i);
		long long mx = T::f2(i);
		if (one > mx) {
			failMsg(tag, "不变量违反 i=" + num2str(i) + " 单点值 " + num2str(one) + " > 集合最大值 " + num2str(mx));
		}
		if (mx > glob) {
			failMsg(tag, "不变量违反 i=" + num2str(i) + " 集合最大值 " + num2str(mx) + " > 全局最大值 " + num2str(glob));
		}
	}
	if (queried == 0) {
		failMsg(tag, "这轮没产生查询，等于没测");
	}
}

static void test02() {
	// 1) 手算：n=2 初始 {5,1}；A1 1 2 -> {7,1}；U 1 2 -> 同一集合 {7,1}；
	//    F1 2 打印元素 2 -> 1；F3 -> 7；A2 2 -3 整集合 -3 -> {4,-2}；F2 1 -> 4；F3 -> 4
	{
		vector<int> ini = {0, 5, 1};
		vector<array<int, 3>> ops = {
			{1, 1, 2},  // A1 1 2 : 只给元素1 +2 -> 7
			{0, 1, 2},  // U 1 2   : 合并
			{4, 2, 0},  // F1 2    : 元素 2 的值 = 1
			{6, 0, 0},  // F3      : 全局最大 7
			{2, 2, -3}, // A2 2 -3 : 集合整体 -3 -> {4,-2}
			{5, 1, 0},  // F2 1    : 集合最大值 4
			{6, 0, 0}   // F3      : 4
		};
		runOne02<Code02_TrickyOperation1>(2, ini, ops, "02 手算 v1");
		runOne02<Code02_TrickyOperation2>(2, ini, ops, "02 手算 v2");
	}
	// 2) 随机对拍：n<=8，60 个操作，值域含负数，U 可能重复合并同一集合
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 8);
		vector<int> ini(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			ini[i] = rnd(-10, 10);
		}
		int cnt = rnd(1, 60);
		vector<array<int, 3>> ops;
		for (int k = 0; k < cnt; k++) {
			int c = rnd(0, 6);
			int x = rnd(1, n), y = rnd(1, n), v = rnd(-5, 5);
			if (c == 0) {
				ops.push_back({0, x, y});
			} else if (c == 1 || c == 2) {
				ops.push_back({c, x, v});
			} else if (c == 3) {
				ops.push_back({3, v, 0});
			} else if (c == 4 || c == 5) {
				ops.push_back({c, x, 0});
			} else {
				ops.push_back({6, 0, 0});
			}
		}
		runOne02<Code02_TrickyOperation1>(n, ini, ops, "02 随机 v1");
		runOne02<Code02_TrickyOperation2>(n, ini, ops, "02 随机 v2");
	}
	// 3) 边界：n=1 只有 F1/F2/F3；A1 把唯一元素取出再合并（结果还是自己）
	{
		vector<int> ini = {0, -7};
		vector<array<int, 3>> ops = {
			{4, 1, 0}, {5, 1, 0}, {6, 0, 0}, {1, 1, 100}, {6, 0, 0}, {3, -50}, {6, 0, 0}, {2, 1, 7}, {6, 0, 0}
		};
		runOne02<Code02_TrickyOperation1>(1, ini, ops, "02 边界-单元素 v1");
		runOne02<Code02_TrickyOperation2>(1, ini, ops, "02 边界-单元素 v2");

		// 全等值 + 反复合并同一集合（U 自己人）
		int n = 6;
		vector<int> ini2(n + 1, 3);
		vector<array<int, 3>> ops2;
		for (int k = 0; k < 40; k++) {
			ops2.push_back({0, rnd(1, n), rnd(1, n)});
			ops2.push_back({1, rnd(1, n), 1});
			ops2.push_back({6, 0, 0});
		}
		runOne02<Code02_TrickyOperation1>(n, ini2, ops2, "02 边界-全等 v1");
		runOne02<Code02_TrickyOperation2>(n, ini2, ops2, "02 边界-全等 v2");
	}
	// 4) 最大规模冒烟：n = 300000，300000 个操作（只跑实现 + 不变量，不比对）
	{
		int n = 300000;
		vector<int> ini(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			ini[i] = rnd(-1000, 1000);
		}
		vector<array<int, 3>> ops;
		ops.reserve(n);
		for (int k = 0; k < n; k++) {
			int c = rnd(0, 6);
			int x = rnd(1, n), y = rnd(1, n), v = rnd(-1000, 1000);
			if (c == 0) {
				ops.push_back({0, x, y});
			} else if (c == 1 || c == 2) {
				ops.push_back({c, x, v});
			} else if (c == 3) {
				ops.push_back({3, v, 0});
			} else if (c == 4 || c == 5) {
				ops.push_back({c, x, 0});
			} else {
				ops.push_back({6, 0, 0});
			}
		}
		smokeOne02<Code02_TrickyOperation1>(n, ini, ops, "02 规模 v1");
		smokeOne02<Code02_TrickyOperation2>(n, ini, ops, "02 规模 v2");
	}
	cout << "02 TrickyOperation  pass（手算 1 + 随机 300 + 边界 2 + 规模 300000 冒烟）" << endl;
}

// ============================================================
// 三、Code03 可持久化左偏树对数器
// 独立暴力：每个版本存一份 std::multiset 全量拷贝（版本数少，代价可接受）
// ============================================================
template <class T>
static void runOne03(int steps, int maxv, const string& tag) {
	T::reset();
	vector<multiset<int>> ver;
	ver.emplace_back();  // 版本 0 是空堆
	for (int i = 1; i <= steps; i++) {
		int op = i == 1 ? 1 : rnd(1, 3);
		int x = rnd(0, i - 1);
		multiset<int> next;
		if (op == 1) {
			int y = rnd(0, maxv);
			T::treeAdd(x, y, i);
			next = ver[x];
			next.insert(y);
		} else if (op == 2) {
			int y = rnd(0, i - 1);
			while (y == x) {
				y = rnd(0, i - 1);
			}
			T::treeMerge(x, y, i);
			next = ver[x];
			for (int v : ver[y]) {
				next.insert(v);
			}
		} else {
			T::treePop(x, i);
			next = ver[x];
			if (!next.empty()) {
				next.erase(next.begin());
			}
		}
		ver.push_back(next);
		// 把 i 号版本的左偏树整个弹出来，和暴力比对
		vector<int> got;
		int h = T::rt[i];
		while (h != 0) {
			got.push_back(T::num[h]);
			h = T::pop(h);
		}
		if ((int) got.size() != (int) ver[i].size()) {
			failMsg(tag, "版本 " + num2str(i) + " 大小 期望 " + num2str((long long) ver[i].size()) + " 实际 "
					+ num2str((long long) got.size()));
		}
		multiset<int> gotSet(got.begin(), got.end());
		if (gotSet != ver[i]) {
			failMsg(tag, "版本 " + num2str(i) + " 内容不一致（op=" + num2str(op) + " x=" + num2str(x) + "）");
		}
	}
	// 再把历史版本全部复查一遍（可持久化最怕旧版本被改坏）
	for (int i = 1; i <= steps; i++) {
		vector<int> got;
		int h = T::rt[i];
		while (h != 0) {
			got.push_back(T::num[h]);
			h = T::pop(h);
		}
		multiset<int> gotSet(got.begin(), got.end());
		if (gotSet != ver[i]) {
			failMsg(tag, "复查历史版本 " + num2str(i) + " 内容不一致");
		}
	}
}

static void test03() {
	// 1) 小规模多轮对拍（值域小 -> 大量重复值；包含空版本弹出、和空版本合并）
	for (int round = 0; round < 60; round++) {
		runOne03<Code03_PersistentLeftistTree1>(40, 5, "03 随机 v1");
		runOne03<Code03_PersistentLeftistTree2>(40, 5, "03 随机 v2");
	}
	// 2) 边界：单步加数、单步对空版本弹出、两个空版本合并
	{
		Code03_PersistentLeftistTree1::reset();
		Code03_PersistentLeftistTree1::treeAdd(0, 7, 1);
		if (Code03_PersistentLeftistTree1::num[Code03_PersistentLeftistTree1::rt[1]] != 7) {
			failMsg("03 边界 v1", "单点加数失败");
		}
		Code03_PersistentLeftistTree1::treePop(0, 2);
		if (Code03_PersistentLeftistTree1::rt[2] != 0) {
			failMsg("03 边界 v1", "空版本弹出后应为空堆");
		}
		Code03_PersistentLeftistTree1::treeMerge(0, 0, 3);
		if (Code03_PersistentLeftistTree1::rt[3] != 0) {
			failMsg("03 边界 v1", "两个空版本合并后应为空堆");
		}
		Code03_PersistentLeftistTree2::reset();
		Code03_PersistentLeftistTree2::treeAdd(0, -7, 1);
		if (Code03_PersistentLeftistTree2::num[Code03_PersistentLeftistTree2::rt[1]] != -7) {
			failMsg("03 边界 v2", "单点加数失败（含负数）");
		}
		Code03_PersistentLeftistTree2::treePop(0, 2);
		if (Code03_PersistentLeftistTree2::rt[2] != 0) {
			failMsg("03 边界 v2", "空版本弹出后应为空堆");
		}
		Code03_PersistentLeftistTree2::treeMerge(0, 0, 3);
		if (Code03_PersistentLeftistTree2::rt[3] != 0) {
			failMsg("03 边界 v2", "两个空版本合并后应为空堆");
		}
	}
	// 3) 原版对数器原样跑一遍（10000 个版本，内部自带 优先队列 暴力校验）
	if (!Code03_PersistentLeftistTree1::run(20261211u)) {
		failMsg("03 原对数器 v1", "run() 返回 false");
	}
	if (!Code03_PersistentLeftistTree2::run(20261212u)) {
		failMsg("03 原对数器 v2", "run() 返回 false");
	}
	cout << "03 PersistentLeftistTree  pass（独立对拍 60x40 + 边界 + 原对数器 10000 版本）" << endl;
}

// ============================================================
// 四、Code04 Y的积木（洛谷 P2409）
// 暴力：每个数组取一个数，枚举全部组合的累加和，排序后取前 k 个
// ============================================================
template <class T>
static void runOne04(int n, const vector<vector<int>>& a, int k, const string& tag) {
	T::n = n;
	T::k = k;
	T::reset();
	int ai = 0;
	for (int i = 1; i <= n; i++) {
		T::start[i] = ai + 1;
		for (int v : a[i]) {
			T::arr[++ai] = v;
		}
		T::boundary[i] = T::start[i] + (int) a[i].size();
	}
	T::compute();
	vector<int> sums;
	sums.push_back(0);
	for (int i = 1; i <= n; i++) {
		vector<int> nx;
		for (int s : sums) {
			for (int v : a[i]) {
				nx.push_back(s + v);
			}
		}
		sums.swap(nx);
	}
	sort(sums.begin(), sums.end());
	if ((int) sums.size() < k) {
		failMsg(tag, "暴力用例本身非法：k 大于方案总数");
	}
	for (int i = 1; i <= k; i++) {
		if (T::ans[i] != sums[i - 1]) {
			failMsg(tag, "第 " + num2str(i) + " 小 期望 " + num2str(sums[i - 1]) + " 实际 "
					+ num2str(T::ans[i]) + "（n=" + num2str(n) + "）");
		}
	}
}

static void test04() {
	// 1) 手算：a1={1,2}, a2={3,4} -> 4 4 5 5 6 排序后 4,5,5,6
	{
		vector<vector<int>> a(3);
		a[1] = {1, 2};
		a[2] = {3, 4};
		runOne04<Code04_Blocks1>(2, a, 4, "04 手算 v1");
		runOne04<Code04_Blocks2>(2, a, 4, "04 手算 v2");
		runOne04<Code04_Blocks1>(2, a, 1, "04 手算-k=1 v1");
		runOne04<Code04_Blocks2>(2, a, 1, "04 手算-k=1 v2");
	}
	// 2) 随机对拍
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 4);
		vector<vector<int>> a(n + 1);
		long long total = 1;
		for (int i = 1; i <= n; i++) {
			int mi = rnd(1, 4);
			total *= mi;
			for (int j = 0; j < mi; j++) {
				a[i].push_back(rnd(1, 5));
			}
		}
		int k = rnd(1, (int) min<long long>(total, 60));
		runOne04<Code04_Blocks1>(n, a, k, "04 随机 v1");
		runOne04<Code04_Blocks2>(n, a, k, "04 随机 v2");
	}
	// 3) 边界：单数组；k 等于方案总数（全等值 -> 大量并列）
	{
		vector<vector<int>> a(2);
		a[1] = {1, 1, 1, 3};
		runOne04<Code04_Blocks1>(1, a, 4, "04 边界-单数组 v1");
		runOne04<Code04_Blocks2>(1, a, 4, "04 边界-单数组 v2");

		vector<vector<int>> b(3);
		b[1] = {2, 2};
		b[2] = {3, 3};
		runOne04<Code04_Blocks1>(2, b, 4, "04 边界-全等 v1");
		runOne04<Code04_Blocks2>(2, b, 4, "04 边界-全等 v2");
	}
	// 4) 最大规模冒烟：n=100，每数组 100 个数，k=10000
	{
		int n = 100;
		vector<vector<int>> a(n + 1);
		for (int i = 1; i <= n; i++) {
			for (int j = 0; j < 100; j++) {
				a[i].push_back(rnd(1, 100));
			}
		}
		// 注意：这里不能调 runOne04。它的暴力是「每个数组选一个数」的全部组合，
		// 100 个数组 × 每个 100 个数 = 100^100 种方案，直接把内存撑爆（旧版就是这么崩的）。
		// 规模用例只跑实现，用「第 1 小 == 各数组最小值之和」+「答案单调不减」兜底。
		Code04_Blocks1::reset();
		int ai = 0;
		Code04_Blocks1::n = n;
		Code04_Blocks1::k = 10000;
		int firstSum = 0;
		for (int i = 1; i <= n; i++) {
			Code04_Blocks1::start[i] = ai + 1;
			for (int j = 0; j < 100; j++) {
				Code04_Blocks1::arr[++ai] = a[i][j];
			}
			Code04_Blocks1::boundary[i] = Code04_Blocks1::start[i] + 100;
			firstSum += *min_element(a[i].begin(), a[i].end());
		}
		Code04_Blocks1::compute();
		if (Code04_Blocks1::ans[1] != firstSum) {
			failMsg("04 规模 v1", "第 1 小应为各数组最小值之和");
		}
		for (int i = 2; i <= 10000; i++) {
			if (Code04_Blocks1::ans[i] < Code04_Blocks1::ans[i - 1]) {
				failMsg("04 规模 v1", "答案不单调：" + num2str(i));
			}
		}
		Code04_Blocks2::reset();
		ai = 0;
		Code04_Blocks2::n = n;
		Code04_Blocks2::k = 10000;
		for (int i = 1; i <= n; i++) {
			Code04_Blocks2::start[i] = ai + 1;
			for (int j = 0; j < 100; j++) {
				Code04_Blocks2::arr[++ai] = a[i][j];
			}
			Code04_Blocks2::boundary[i] = Code04_Blocks2::start[i] + 100;
		}
		Code04_Blocks2::compute();
		if (Code04_Blocks2::ans[1] != firstSum) {
			failMsg("04 规模 v2", "第 1 小应为各数组最小值之和");
		}
		for (int i = 2; i <= 10000; i++) {
			if (Code04_Blocks2::ans[i] < Code04_Blocks2::ans[i - 1]) {
				failMsg("04 规模 v2", "答案不单调：" + num2str(i));
			}
		}
	}
	cout << "04 Blocks           pass（手算 1 + 随机 300 + 边界 2 + 规模 n=100/k=10000）" << endl;
}

// ============================================================
// 五、Code05 k短路（洛谷 P2483）
// 暴力：DFS 枚举从 1 号点出发、边权累加和 <= money 的全部走法（到 n 立刻停），
//       把每种走法的路费收集起来升序，再按贪心扣钱数出次数
// ============================================================
struct Edge05 {
	int u, v;
	double w;
};

static void dfs05(int u, double cost, int n, double money, const vector<vector<pair<int, double>>>& adj,
		vector<double>& out) {
	for (auto& p : adj[u]) {
		double nc = cost + p.second;
		if (nc > money) {
			continue;
		}
		if (p.first == n) {
			out.push_back(nc);
		} else {
			dfs05(p.first, nc, n, money, adj, out);
		}
	}
}

// 只跑实现、不做暴力：大规模冒烟用
template <class T>
static int impl05(int n, const vector<Edge05>& edges, double money) {
	T::n = n;
	T::m = (int) edges.size();
	T::money = money;
	T::reset();
	for (auto& e : edges) {
		if (e.u != n) {
			T::addEdgeG(e.u, e.v, e.w);
			T::addEdgeR(e.v, e.u, e.w);
		}
	}
	T::dijkstra();
	T::mergeRoad();
	return T::expand();
}

template <class T>
static void runOne05(int n, const vector<Edge05>& edges, double money, const string& tag) {
	// 实现
	int got = impl05<T>(n, edges, money);
	// 暴力
	vector<vector<pair<int, double>>> adj(n + 1);
	for (auto& e : edges) {
		if (e.u != n) {
			adj[e.u].push_back({e.v, e.w});
		}
	}
	vector<double> costs;
	dfs05(1, 0.0, n, money, adj, costs);
	sort(costs.begin(), costs.end());
	double rem = money;
	int exp = 0;
	for (double c : costs) {
		if (rem - c >= 0) {
			rem -= c;
			exp++;
		} else {
			break;
		}
	}
	if (got != exp) {
		ostringstream os;
		os << "答案 期望 " << exp << " 实际 " << got << "（n=" << n << " m=" << edges.size()
			<< " money=" << money << "，暴力走法数 " << costs.size() << "）";
		failMsg(tag, os.str());
	}
}

static void test05() {
	// 1) 手算：n=2，只有 1->2 边权 1；money=4 -> 只能旅行 1 次
	{
		vector<Edge05> e = {{1, 2, 1}};
		runOne05<Code05_KShortestPath1>(2, e, 4, "05 手算-单边 v1");
		runOne05<Code05_KShortestPath2>(2, e, 4, "05 手算-单边 v2");
		// money 恰好等于最短路
		runOne05<Code05_KShortestPath1>(2, e, 1, "05 手算-钱刚好 v1");
		runOne05<Code05_KShortestPath2>(2, e, 1, "05 手算-钱刚好 v2");
		// money 少一分
		runOne05<Code05_KShortestPath1>(2, e, 0.5, "05 手算-钱不够 v1");
		runOne05<Code05_KShortestPath2>(2, e, 0.5, "05 手算-钱不够 v2");
	}
	// 2) 手算：1->2 (1)、1->1 (1) 自环；money=4 -> 路费 1,2,3,4，扣完 1+2=3 剩 1，第 3 次 3>1 停 -> 2 次
	{
		vector<Edge05> e = {{1, 2, 1}, {1, 1, 1}};
		runOne05<Code05_KShortestPath1>(2, e, 4, "05 手算-自环 v1");
		runOne05<Code05_KShortestPath2>(2, e, 4, "05 手算-自环 v2");
	}
	// 3) 手算：不可达（1 走不到 2）
	{
		vector<Edge05> e = {{2, 1, 1}};
		runOne05<Code05_KShortestPath1>(2, e, 100, "05 手算-不可达 v1");
		runOne05<Code05_KShortestPath2>(2, e, 100, "05 手算-不可达 v2");
	}
	// 4) 随机对拍：小图 + 小钱，走法可枚举（边权都是正整数，钱 <= 6 保证有限）
	for (int round = 0; round < 300; round++) {
		int n = rnd(2, 5);
		int m = rnd(1, 6);
		vector<Edge05> edges;
		for (int i = 1; i <= m; i++) {
			int u = rnd(1, n), v = rnd(1, n);
			double w = (double) rnd(1, 3);
			edges.push_back({u, v, w});
		}
		double money = (double) rnd(1, 6);
		runOne05<Code05_KShortestPath1>(n, edges, money, "05 随机 v1");
		runOne05<Code05_KShortestPath2>(n, edges, money, "05 随机 v2");
	}
	// 5) 最大规模冒烟：n=5000、m=200000（链保证连通 + 随机边）。
		//    这里不能用 dfs05 枚举：链上 4999 条权 1 的边 + 大量随机边，走法数是天文数字，
		//    枚举会把机器挂死（旧版 tests 就是这么卡住的）。所以只跑两个实现版本，要求
		//    两版答案一致、且 >= 1（链 1->2->...->n 路费正好 4999 <= 5000，至少能走一趟）。
	{
		int n = 5000;
		vector<Edge05> edges;
		edges.reserve(200000);
		for (int u = 1; u < n; u++) {
			edges.push_back({u, u + 1, 1.0});
		}
		while ((int) edges.size() < 200000) {
			int u = rnd(1, n);
			int v = rnd(1, n);
			double w = (double) rnd(1, 1000);
			edges.push_back({u, v, w});
		}
		int a1 = impl05<Code05_KShortestPath1>(n, edges, 5000.0);
		int a2 = impl05<Code05_KShortestPath2>(n, edges, 5000.0);
		if (a1 != a2) {
			failMsg("05 规模", "两版答案不一致 v1=" + num2str(a1) + " v2=" + num2str(a2));
		}
		if (a1 < 1) {
			failMsg("05 规模", "链上最短路 4999 <= 5000，至少能走一趟，实际答案 " + num2str(a1));
		}
	}
	cout << "05 KShortestPath    pass（手算 4 组 + 随机 300 + 规模 n=5000/m=200000 冒烟）" << endl;
}

int main() {
	ios::sync_with_stdio(false);
	cout << "==== class155 tests begin ====" << endl;
	test01();
	test02();
	test03();
	test04();
	test05();
	cout << "all pass" << endl;
	return 0;
}