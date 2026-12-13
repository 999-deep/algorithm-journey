// ============================================================
// class153 测试：Splay 树全家桶的真跑对拍
//   g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o tests.exe
//   .\tests.exe
// 覆盖：
//   1. Code01_Splay1 / Splay2   六种操作 vs std::multiset，随机 200 轮
//   2. Code02_FrustratedCashier1 / 2  出纳员 vs 暴力 vector 模拟
//   3. Code03_LiteraryTree1 / 2  区间翻转 vs std::reverse，中序还原对比
//   4. Code04_Bookcase1 / 2      书架五种操作 vs 暴力排列
//   5. Code05_MaintainSequence1 / 2  维护数列 vs 暴力 vector + Kadane
//   6. FollowUp1 / FollowUp2     强制在线（异或编码）vs multiset
//   7. ShowDetail               长链提根前后高度实验
//   另含：三份样例手算、1e5 规模边界
// ============================================================
#define NO_MAIN

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <set>
#include <functional>
#include <iterator>
#include <climits>
#include <cstdlib>

#include "Code01_Splay1.cpp"
#include "Code01_Splay2.cpp"
#include "Code02_FrustratedCashier1.cpp"
#include "Code02_FrustratedCashier2.cpp"
#include "Code03_LiteraryTree1.cpp"
#include "Code03_LiteraryTree2.cpp"
#include "Code04_Bookcase1.cpp"
#include "Code04_Bookcase2.cpp"
#include "Code05_MaintainSequence1.cpp"
#include "Code05_MaintainSequence2.cpp"
#include "FollowUp1.cpp"
#include "FollowUp2.cpp"
#include "ShowDetail.cpp"

// ------------------------------------------------------------
// 通用
// ------------------------------------------------------------
static void bad(const std::string& msg) {
	std::cout << "FAIL: " << msg << "\n";
	std::cout.flush();
	std::exit(1);
}

static std::mt19937 rng(20261211u);

static int rnd(int lo, int hi) {
	std::uniform_int_distribution<int> d(lo, hi);
	return d(rng);
}

static void section(const char* name) {
	std::cout << name << " ok\n";
}

// 非空子数组最大累加和（暴力 Kadane）
static int bruteMaxSum(const std::vector<int>& a) {
	int best = INT_MIN, cur = 0;
	for (int v : a) {
		cur = (cur > 0 ? cur : 0) + v;
		if (cur > best) {
			best = cur;
		}
	}
	return best;
}

static int bruteRangeSum(const std::vector<int>& a, int pos, int len) {
	int s = 0;
	for (int i = pos; i < pos + len; i++) {
		s += a[i];
	}
	return s;
}

// ------------------------------------------------------------
// 1. 普通平衡树：Splay1 / Splay2 vs multiset
// ------------------------------------------------------------
static void checkSplayOneRound(int round) {
	using T1 = Code01_Splay1;
	using T2 = Code01_Splay2;
	T1::init();
	T2::init();
	std::multiset<int> ref;
	int ops = rnd(1, 200);
	bool bigValue = (round % 3 == 0);
	for (int k = 0; k < ops; k++) {
		int op = rnd(1, 6);
		if (ref.empty()) {
			op = 1;
		}
		int x = 0;
		if (op == 1) {
			x = bigValue ? rnd(-10000000, 10000000) : rnd(-20, 20);
		} else if (op == 2) {
			auto it = ref.begin();
			std::advance(it, rnd(0, (int) ref.size() - 1));
			x = *it;
		} else if (op == 4) {
			x = rnd(1, (int) ref.size());
		} else {
			x = bigValue ? rnd(-10000000, 10000000) : rnd(-20, 20);
		}
		if (op == 1) {
			T1::add(x);
			T2::add(x);
			ref.insert(x);
		} else if (op == 2) {
			T1::remove(x);
			T2::remove(x);
			auto it = ref.find(x);
			if (it == ref.end()) {
				bad("splay remove: 元素不存在");
			}
			ref.erase(it);
		} else if (op == 3) {
			int want = (int) std::distance(ref.begin(), ref.lower_bound(x)) + 1;
			int g1 = T1::rank(x);
			int g2 = T2::getRank(x);
			if (g1 != want || g2 != want) {
				bad("splay rank round=" + std::to_string(round) + " x=" + std::to_string(x)
					+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
					+ " want=" + std::to_string(want));
			}
		} else if (op == 4) {
			auto it = ref.begin();
			std::advance(it, x - 1);
			int want = *it;
			int g1 = T1::index(x);
			int g2 = T2::index(x);
			if (g1 != want || g2 != want) {
				bad("splay index round=" + std::to_string(round) + " k=" + std::to_string(x)
					+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
					+ " want=" + std::to_string(want));
			}
		} else if (op == 5) {
			auto it = ref.lower_bound(x);
			int want = (it == ref.begin()) ? INT_MIN : *(--it);
			int g1 = T1::pre(x);
			int g2 = T2::pre(x);
			if (g1 != want || g2 != want) {
				bad("splay pre round=" + std::to_string(round) + " x=" + std::to_string(x)
					+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
					+ " want=" + std::to_string(want));
			}
		} else {
			auto it = ref.upper_bound(x);
			int want = (it == ref.end()) ? INT_MAX : *it;
			int g1 = T1::post(x);
			int g2 = T2::post(x);
			if (g1 != want || g2 != want) {
				bad("splay post round=" + std::to_string(round) + " x=" + std::to_string(x)
					+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
					+ " want=" + std::to_string(want));
			}
		}
		if ((int) ref.size() != T1::size[T1::head] || (int) ref.size() != T2::siz[T2::head]) {
			bad("splay size round=" + std::to_string(round));
		}
	}
}

static void testSplay() {
	// 样例手算：依次插入 5 4 3 2 1
	{
		Code01_Splay1::init();
		Code01_Splay2::init();
		int a[5] = {5, 4, 3, 2, 1};
		for (int i = 0; i < 5; i++) {
			Code01_Splay1::add(a[i]);
			Code01_Splay2::add(a[i]);
		}
		if (Code01_Splay1::rank(3) != 3 || Code01_Splay2::getRank(3) != 3) {
			bad("样例手算 rank(3) != 3");
		}
		if (Code01_Splay1::index(3) != 3 || Code01_Splay2::index(3) != 3) {
			bad("样例手算 index(3) != 3");
		}
		if (Code01_Splay1::pre(3) != 2 || Code01_Splay2::pre(3) != 2) {
			bad("样例手算 pre(3) != 2");
		}
		if (Code01_Splay1::post(4) != 5 || Code01_Splay2::post(4) != 5) {
			bad("样例手算 post(4) != 5");
		}
		if (Code01_Splay1::pre(1) != INT_MIN || Code01_Splay2::post(5) != INT_MAX) {
			bad("样例手算 前驱/后继不存在时应为 ±INT 边界");
		}
		Code01_Splay1::remove(3);
		Code01_Splay2::remove(3);
		if (Code01_Splay1::rank(3) != 3 || Code01_Splay2::getRank(3) != 3) {
			bad("样例手算 删除 3 之后 rank(3) 应为 3（集合 1,2,4,5）");
		}
	}
	for (int rd = 0; rd < 200; rd++) {
		checkSplayOneRound(rd);
	}
	// 边界：全部相等的 1e5 个数
	{
		const int n = 100000;
		Code01_Splay1::init();
		Code01_Splay2::init();
		for (int i = 0; i < n; i++) {
			Code01_Splay1::add(7);
			Code01_Splay2::add(7);
		}
		if (Code01_Splay1::rank(7) != 1 || Code01_Splay2::getRank(7) != 1) {
			bad("全等数据 rank(7) 应为 1");
		}
		if (Code01_Splay1::index(n) != 7 || Code01_Splay2::index(n) != 7) {
			bad("全等数据 index(n) 应为 7");
		}
		if (Code01_Splay1::post(6) != 7 || Code01_Splay2::post(6) != 7) {
			bad("全等数据 post(6) 应为 7");
		}
		if (Code01_Splay1::pre(8) != 7 || Code01_Splay2::pre(8) != 7) {
			bad("全等数据 pre(8) 应为 7");
		}
		if (Code01_Splay1::size[Code01_Splay1::head] != n) {
			bad("全等数据 size 应为 n");
		}
		// 逐个删空
		for (int i = 0; i < n; i++) {
			Code01_Splay1::remove(7);
		}
		if (Code01_Splay1::head != 0 || Code01_Splay1::size[0] != 0) {
			bad("删空后 head 应为 0（修正过 father[head] 写哨兵的原版 bug）");
		}
	}
	// 边界：单元素 + 极值
	{
		Code01_Splay1::init();
		Code01_Splay1::add(INT_MAX);
		if (Code01_Splay1::rank(INT_MAX) != 1 || Code01_Splay1::index(1) != INT_MAX) {
			bad("单元素 INT_MAX");
		}
		if (Code01_Splay1::pre(INT_MAX) != INT_MIN || Code01_Splay1::post(INT_MAX) != INT_MAX) {
			bad("单元素前驱/后继");
		}
		Code01_Splay2::init();
		Code01_Splay2::add(INT_MIN);
		if (Code01_Splay2::getRank(INT_MIN) != 1 || Code01_Splay2::pre(INT_MIN) != INT_MIN) {
			bad("单元素 INT_MIN");
		}
	}
	section("[1] Code01_Splay1/2 六种操作 vs multiset（200 轮随机 + 样例 + 1e5 全等边界）");
}

// ------------------------------------------------------------
// 2. 郁闷的出纳员
// ------------------------------------------------------------
struct BruteCashier {
	int limit = 0;
	int entered = 0;
	std::vector<int> s;

	void I(int x) {
		if (x >= limit) {
			entered++;
			s.push_back(x);
		}
	}

	void A(int x) {
		for (int& v : s) {
			v += x;
		}
	}

	void S(int x) {
		for (int& v : s) {
			v -= x;
		}
		std::vector<int> t;
		for (int v : s) {
			if (v >= limit) {
				t.push_back(v);
			}
		}
		s.swap(t);
	}

	int F(int x) {
		if (x > (int) s.size()) {
			return -1;
		}
		std::vector<int> t = s;
		std::sort(t.begin(), t.end(), std::greater<int>());
		return t[x - 1];
	}
};

static void testCashier() {
	for (int rd = 0; rd < 120; rd++) {
		using T1 = Code02_FrustratedCashier1;
		using T2 = Code02_FrustratedCashier2;
		T1::init();
		T2::init();
		BruteCashier b;
		int limit = rnd(-30, 30);
		b.limit = limit;
		T1::limit = limit;
		T2::limit = limit;
		int ops = rnd(1, 60);
		for (int k = 0; k < ops; k++) {
			int op = rnd(1, 4);
			int x;
			if (op == 1) {
				x = rnd(-60, 60);
				b.I(x);
				if (x >= limit) {
					T1::enter++;
					T1::add(x - T1::change);
					T2::enter++;
					T2::add(x - T2::change);
				}
			} else if (op == 2) {
				x = rnd(1, 10);
				b.A(x);
				T1::change += x;
				T2::change += x;
			} else if (op == 3) {
				x = rnd(1, 10);
				b.S(x);
				T1::change -= x;
				T1::departure();
				T2::change -= x;
				T2::departure();
			} else {
				x = rnd(1, (int) b.s.size() + 2);
				int want = b.F(x);
				int g1 = (x > T1::size[T1::head]) ? -1 : T1::index(T1::size[T1::head] - x + 1) + T1::change;
				int g2 = (x > T2::siz[T2::head]) ? -1 : T2::index(T2::siz[T2::head] - x + 1) + T2::change;
				if (g1 != want || g2 != want) {
					bad("cashier F round=" + std::to_string(rd) + " k=" + std::to_string(x)
						+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
						+ " want=" + std::to_string(want));
				}
			}
			if ((int) b.s.size() != T1::size[T1::head] || (int) b.s.size() != T2::siz[T2::head]) {
				bad("cashier size round=" + std::to_string(rd) + " op=" + std::to_string(k));
			}
		}
		int want = b.entered - (int) b.s.size();
		int g1 = T1::enter - T1::size[T1::head];
		int g2 = T2::enter - T2::siz[T2::head];
		if (g1 != want || g2 != want) {
			bad("cashier 离职人数 round=" + std::to_string(rd)
				+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
				+ " want=" + std::to_string(want));
		}
	}
	// 边界：全部员工一开始就不合格 / 一次性全部离职
	{
		Code02_FrustratedCashier1::init();
		Code02_FrustratedCashier1::limit = 100;
		for (int i = 0; i < 5; i++) {
			if (0 >= Code02_FrustratedCashier1::limit) {
				Code02_FrustratedCashier1::enter++;
				Code02_FrustratedCashier1::add(0 - Code02_FrustratedCashier1::change);
			}
		}
		if (Code02_FrustratedCashier1::head != 0 || Code02_FrustratedCashier1::enter != 0) {
			bad("cashier 全员不合格时不应有节点");
		}
		Code02_FrustratedCashier1::add(200);
		Code02_FrustratedCashier1::enter = 1;
		Code02_FrustratedCashier1::change -= 500;
		Code02_FrustratedCashier1::departure();
		if (Code02_FrustratedCashier1::head != 0) {
			bad("cashier 降薪后应全员离职");
		}
		if (Code02_FrustratedCashier1::enter - Code02_FrustratedCashier1::size[Code02_FrustratedCashier1::head] != 1) {
			bad("cashier 全员离职时离职数为 1");
		}
	}
	section("[2] Code02_FrustratedCashier1/2 出纳员 vs 暴力（120 轮随机 + 全员离职边界）");
}

// ------------------------------------------------------------
// 3. 文艺平衡树
// ------------------------------------------------------------
static void checkLiterary(int n, int ops, bool big) {
	{
		using T = Code03_LiteraryTree1;
		T::init();
		std::vector<int> v(n);
		for (int i = 0; i < n; i++) {
			v[i] = i + 1;
		}
		T::add(0);
		for (int i = 1; i <= n; i++) {
			T::add(i);
		}
		T::add(0);
		for (int k = 0; k < ops; k++) {
			int l = rnd(1, n);
			int r = rnd(l, n);
			if (big) {
				// 大规模只做「短区间」翻转，保证暴力也能跟得上
				r = std::min(n, l + rnd(0, 20));
			}
			T::reverse(l + 1, r + 1);
			std::reverse(v.begin() + (l - 1), v.begin() + r);
		}
		if (T::size[T::head] != n + 2) {
			bad("literary size");
		}
		T::ai = 0;
		T::inorder();
		if (T::ai != n + 2) {
			bad("literary 中序数量");
		}
		for (int i = 2; i < T::ai; i++) {
			if (T::ans[i] != v[i - 2]) {
				bad("literary 中序第 " + std::to_string(i - 1) + " 位应为 "
					+ std::to_string(v[i - 2]) + "，实际 " + std::to_string(T::ans[i]));
			}
		}
	}
	{
		using T = Code03_LiteraryTree2;
		T::init();
		std::vector<int> v(n);
		for (int i = 0; i < n; i++) {
			v[i] = i + 1;
		}
		T::add(0);
		for (int i = 1; i <= n; i++) {
			T::add(i);
		}
		T::add(0);
		for (int k = 0; k < ops; k++) {
			int l = rnd(1, n);
			int r = rnd(l, n);
			if (big) {
				r = std::min(n, l + rnd(0, 20));
			}
			T::reverse(l + 1, r + 1);
			std::reverse(v.begin() + (l - 1), v.begin() + r);
		}
		T::ai = 0;
		T::inorder();
		for (int i = 2; i < T::ai; i++) {
			if (T::ans[i] != v[i - 2]) {
				bad("literary(2) 中序第 " + std::to_string(i - 1) + " 位应为 "
					+ std::to_string(v[i - 2]) + "，实际 " + std::to_string(T::ans[i]));
			}
		}
	}
}

static void testLiterary() {
	// 样例手算：n=4，翻转 (1,2) (2,4) (1,3) -> 3 4 2 1
	{
		using T = Code03_LiteraryTree1;
		T::init();
		T::add(0);
		for (int i = 1; i <= 4; i++) {
			T::add(i);
		}
		T::add(0);
		T::reverse(2, 3);
		T::reverse(3, 5);
		T::reverse(2, 4);
		T::ai = 0;
		T::inorder();
		int want[4] = {3, 4, 2, 1};
		for (int i = 0; i < 4; i++) {
			if (T::ans[i + 2] != want[i]) {
				bad("样例手算 文艺平衡树 第 " + std::to_string(i + 1) + " 位应为 "
					+ std::to_string(want[i]) + "，实际 " + std::to_string(T::ans[i + 2]));
			}
		}
	}
	// 单元素：翻转自己等于没翻
	{
		using T = Code03_LiteraryTree1;
		T::init();
		T::add(0);
		T::add(1);
		T::add(0);
		T::reverse(2, 2);
		T::ai = 0;
		T::inorder();
		if (T::ans[2] != 1) {
			bad("literary 单元素翻转");
		}
	}
	for (int rd = 0; rd < 150; rd++) {
		checkLiterary(rnd(1, 12), rnd(1, 20), false);
	}
	checkLiterary(2000, 2000, false);
	checkLiterary(100000, 100000, true);
	section("[3] Code03_LiteraryTree1/2 区间翻转 vs std::reverse（150 轮 + 样例 + 2e3 + 1e5 边界）");
}

// ------------------------------------------------------------
// 4. 书架
// ------------------------------------------------------------
static void checkBookcase(int round) {
	using T1 = Code04_Bookcase1;
	using T2 = Code04_Bookcase2;
	T1::init();
	T2::init();
	int n = rnd(1, 8);
	std::vector<int> v(n);
	for (int i = 0; i < n; i++) {
		v[i] = i + 1;
	}
	std::shuffle(v.begin(), v.end(), rng);
	T1::add(0);
	T2::add(0);
	for (int x : v) {
		T1::add(x);
		T2::add(x);
	}
	T1::add(n + 1);
	T2::add(n + 1);
	int nodes = n + 2;
	int ops = rnd(1, 40);
	for (int k = 0; k < ops; k++) {
		int op = rnd(1, 5);
		// 题目保证所有操作合法：n == 1 时 s 左右都没有书，Insert 不成立
		if (n == 1 && op == 3) {
			op = 4;
		}
		int idx = rnd(0, n - 1);
		int s = v[idx];
		if (op == 1) { // Top
			int rank = T1::ask(s) + 1;
			T1::move(rank, 2);
			int rank2 = T2::ask(s) + 1;
			T2::move(rank2, 2);
			int val = v[idx];
			v.erase(v.begin() + idx);
			v.insert(v.begin(), val);
		} else if (op == 2) { // Bottom
			int rank = T1::ask(s) + 1;
			T1::move(rank, nodes - 1);
			int rank2 = T2::ask(s) + 1;
			T2::move(rank2, nodes - 1);
			int val = v[idx];
			v.erase(v.begin() + idx);
			v.push_back(val);
		} else if (op == 3) { // Insert +-1
			int t = (idx == 0) ? 1 : ((idx == n - 1) ? -1 : (rnd(0, 1) == 0 ? -1 : 1));
			int rank = T1::ask(s) + 1;
			T1::move(rank, rank + t);
			int rank2 = T2::ask(s) + 1;
			T2::move(rank2, rank2 + t);
			std::swap(v[idx], v[idx + t]);
		} else if (op == 4) { // Ask
			int g1 = T1::ask(s);
			int g2 = T2::ask(s);
			if (g1 != idx + 1 || g2 != idx + 1) {
				bad("bookcase Ask round=" + std::to_string(round) + " s=" + std::to_string(s)
					+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
					+ " want=" + std::to_string(idx + 1));
			}
		} else { // Query
			int pos = rnd(1, n);
			int g1 = T1::query(pos + 1);
			int g2 = T2::query(pos + 1);
			if (g1 != v[pos - 1] || g2 != v[pos - 1]) {
				bad("bookcase Query round=" + std::to_string(round) + " pos=" + std::to_string(pos)
					+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
					+ " want=" + std::to_string(v[pos - 1]));
			}
		}
		// 每一步都核对整个排列
		for (int i = 0; i < n; i++) {
			int g1 = T1::query(i + 2);
			if (g1 != v[i]) {
				bad("bookcase 排列 round=" + std::to_string(round) + " 第 " + std::to_string(i + 1)
					+ " 位应为 " + std::to_string(v[i]) + "，实际 " + std::to_string(g1));
			}
		}
		if (T1::size[T1::head] != nodes || T2::siz[T2::head] != nodes) {
			bad("bookcase size round=" + std::to_string(round));
		}
	}
}

static void testBookcase() {
	// 样例手算：5 个数字 1..5，Top 3 / Ask 3 / Query 1 / Bottom 2
	{
		using T = Code04_Bookcase1;
		T::init();
		T::add(0);
		for (int i = 1; i <= 5; i++) {
			T::add(i);
		}
		T::add(6);
		int rank = T::ask(3) + 1;
		T::move(rank, 2);
		if (T::query(2) != 3) {
			bad("样例手算 书架 Top 3 之后第 1 位应为 3");
		}
		if (T::ask(1) != 2) {
			bad("样例手算 书架 1 左边应剩 1 个数字（3）");
		}
	}
	for (int rd = 0; rd < 150; rd++) {
		checkBookcase(rd);
	}
	section("[4] Code04_Bookcase1/2 书架五种操作 vs 暴力排列（150 轮随机 + 样例手算）");
}

// ------------------------------------------------------------
// 5. 维护数列
// ------------------------------------------------------------
static void checkMaintainSmall(int round) {
	using T1 = Code05_MaintainSequence1;
	using T2 = Code05_MaintainSequence2;
	T1::initAll();
	T2::initAll();
	int n = rnd(1, 8);
	std::vector<int> v(n);
	for (int i = 0; i < n; i++) {
		v[i] = rnd(-10, 10);
	}
	// 两边都按原 main 的方式建树：arr[1] 与 arr[n+2] 是 -INF 预备值
	T1::arr[1] = T1::arr[n + 2] = -T1::INF;
	T2::arr[1] = T2::arr[n + 2] = -T2::INF;
	for (int i = 0; i < n; i++) {
		T1::arr[i + 2] = v[i];
		T2::arr[i + 2] = v[i];
	}
	T1::insert(0, n + 2);
	T2::insert(0, n + 2);
	int ops = rnd(1, 60);
	for (int k = 0; k < ops; k++) {
		int op = rnd(1, 6);
		int sz = (int) v.size();
		int pos = rnd(1, sz);
		int len = rnd(1, sz - pos + 1);
		if (op == 6) { // MAX-SUM
			int want = bruteMaxSum(v);
			if (T1::queryMax() != want || T2::queryMax() != want) {
				bad("maintain MAX-SUM round=" + std::to_string(round)
					+ " got=" + std::to_string(T1::queryMax()) + "/" + std::to_string(T2::queryMax())
					+ " want=" + std::to_string(want));
			}
			continue;
		}
		if (op == 1) { // INSERT
			int tot = rnd(1, 4);
			std::vector<int> add(tot);
			for (int j = 0; j < tot; j++) {
				add[j] = rnd(-10, 10);
				T1::arr[j + 1] = add[j];
				T2::arr[j + 1] = add[j];
			}
			T1::insert(pos + 1, tot);
			T2::insert(pos + 1, tot);
			v.insert(v.begin() + pos, add.begin(), add.end());
		} else if (op == 2) { // DELETE（保留至少 1 个数字）
			if (sz == 1) {
				continue;
			}
			if (pos + len - 1 > sz) {
				len = sz - pos + 1;
			}
			if (len == sz) {
				len = sz - 1;
			}
			T1::remove(pos + 1, len);
			T2::remove(pos + 1, len);
			v.erase(v.begin() + (pos - 1), v.begin() + (pos - 1 + len));
		} else if (op == 3) { // MAKE-SAME
			int c = rnd(-10, 10);
			T1::reset(pos + 1, len, c);
			T2::reset(pos + 1, len, c);
			for (int j = pos - 1; j < pos - 1 + len; j++) {
				v[j] = c;
			}
		} else if (op == 4) { // REVERSE
			T1::reverse(pos + 1, len);
			T2::reverse(pos + 1, len);
			std::reverse(v.begin() + (pos - 1), v.begin() + (pos - 1 + len));
		} else { // GET-SUM
			int want = bruteRangeSum(v, pos - 1, len);
			int g1 = T1::querySum(pos + 1, len);
			int g2 = T2::querySum(pos + 1, len);
			if (g1 != want || g2 != want) {
				bad("maintain GET-SUM round=" + std::to_string(round)
					+ " got=" + std::to_string(g1) + "/" + std::to_string(g2)
					+ " want=" + std::to_string(want));
			}
		}
		// 整棵树和暴力数组对齐
		if (T1::size[T1::head] != (int) v.size() + 2) {
			bad("maintain size(1) round=" + std::to_string(round));
		}
		if (T2::siz[T2::head] != (int) v.size() + 2) {
			bad("maintain size(2) round=" + std::to_string(round));
		}
		int wantSum = bruteRangeSum(v, 0, (int) v.size());
		if (T1::querySum(2, (int) v.size()) != wantSum || T2::querySum(2, (int) v.size()) != wantSum) {
			bad("maintain 全区间和 round=" + std::to_string(round));
		}
	}
}

static void testMaintain() {
	// 样例手算：P2042 官方样例
	{
		using T = Code05_MaintainSequence1;
		T::initAll();
		int a[9] = {2, -6, 3, 5, 1, -5, -3, 6, 3};
		T::arr[1] = T::arr[11] = -T::INF;
		for (int i = 0; i < 9; i++) {
			T::arr[i + 2] = a[i];
		}
		T::insert(0, 11);
		if (T::querySum(6, 4) != -1) {
			bad("样例手算 GET-SUM 5 4 应为 -1");
		}
		if (T::queryMax() != 10) {
			bad("样例手算 MAX-SUM 应为 10");
		}
		// INSERT 8 3 -5 7 2
		T::arr[1] = -5;
		T::arr[2] = 7;
		T::arr[3] = 2;
		T::insert(9, 3);
		// DELETE 12 1
		T::remove(13, 1);
		// MAKE-SAME 3 3 2
		T::reset(4, 3, 2);
		// REVERSE 3 6
		T::reverse(4, 6);
		if (T::querySum(6, 4) != 1) {
			bad("样例手算 GET-SUM 5 4（第二轮）应为 1");
		}
		if (T::queryMax() != 10) {
			bad("样例手算 MAX-SUM（第二轮）应为 10");
		}
		if (T::size[T::head] != 11 + 2) {
			bad("样例手算 最终长度应为 11");
		}
	}
	// 边界：单元素 + 全负数（MAX-SUM 必须非空）
	{
		using T = Code05_MaintainSequence1;
		T::initAll();
		T::arr[1] = T::arr[3] = -T::INF;
		T::arr[2] = -5;
		T::insert(0, 3);
		if (T::queryMax() != -5) {
			bad("单元素 -5 的 MAX-SUM 应为 -5（不能取空）");
		}
		if (T::querySum(2, 1) != -5) {
			bad("单元素 -5 的 GET-SUM 应为 -5");
		}
		T::reset(2, 1, -1000);
		if (T::queryMax() != -1000) {
			bad("MAKE-SAME -1000 之后 MAX-SUM 应为 -1000");
		}
	}
	for (int rd = 0; rd < 120; rd++) {
		checkMaintainSmall(rd);
	}
	// 大规模：5*10^4 个数、100 次操作，靠暴力数组逐步核对
	{
		using T = Code05_MaintainSequence1;
		const int n = 50000;
		T::initAll();
		std::vector<int> v(n);
		T::arr[1] = T::arr[n + 2] = -T::INF;
		for (int i = 0; i < n; i++) {
			v[i] = rnd(-1000, 1000);
			T::arr[i + 2] = v[i];
		}
		T::insert(0, n + 2);
		for (int k = 0; k < 100; k++) {
			int op = rnd(1, 4);
			int sz = (int) v.size();
			int pos = rnd(1, sz);
			int len = rnd(1, sz - pos + 1);
			if (op == 1) { // 区间翻转
				T::reverse(pos + 1, len);
				std::reverse(v.begin() + (pos - 1), v.begin() + (pos - 1 + len));
			} else if (op == 2) { // 区间赋值
				int c = rnd(-1000, 1000);
				T::reset(pos + 1, len, c);
				for (int j = pos - 1; j < pos - 1 + len; j++) {
					v[j] = c;
				}
			} else if (op == 3) { // 区间求和
				if (T::querySum(pos + 1, len) != bruteRangeSum(v, pos - 1, len)) {
					bad("maintain 大规模 GET-SUM 第 " + std::to_string(k) + " 次");
				}
			} else {
				if (T::queryMax() != bruteMaxSum(v)) {
					bad("maintain 大规模 MAX-SUM 第 " + std::to_string(k) + " 次");
				}
			}
		}
	}
	section("[5] Code05_MaintainSequence1/2 维护数列 vs 暴力（120 轮 + 官方样例 + 5e4 规模）");
}

// ------------------------------------------------------------
// 6. 强制在线的加强版
// ------------------------------------------------------------
static void checkFollowUpOneRound(int round) {
	using T1 = FollowUp1;
	using T2 = FollowUp2;
	T1::init();
	T2::init();
	std::multiset<int> ref;
	int ops = rnd(1, 150);
	int lastAns1 = 0, lastAns2 = 0;
	int ans1 = 0, ans2 = 0;
	for (int k = 0; k < ops; k++) {
		int op = rnd(1, 6);
		if (ref.empty()) {
			op = 1;
		}
		int x = 0;
		if (op == 1) {
			x = rnd(-20, 20);
		} else if (op == 2) {
			auto it = ref.begin();
			std::advance(it, rnd(0, (int) ref.size() - 1));
			x = *it;
		} else if (op == 4) {
			x = rnd(1, (int) ref.size());
		} else {
			x = rnd(-20, 20);
		}
		// 模拟原 main：读入值 = 真实值 ^ lastAns，所以这里直接调真实值
		int got1 = 0, got2 = 0;
		bool isQuery = false;
		if (op == 1) {
			T1::add(x);
			T2::add(x);
			ref.insert(x);
		} else if (op == 2) {
			T1::remove(x);
			T2::remove(x);
			auto it = ref.find(x);
			if (it == ref.end()) {
				bad("followup remove 元素不存在");
			}
			ref.erase(it);
		} else if (op == 3) {
			int want = (int) std::distance(ref.begin(), ref.lower_bound(x)) + 1;
			got1 = T1::rank(x);
			got2 = T2::getRank(x);
			if (got1 != want || got2 != want) {
				bad("followup rank round=" + std::to_string(round));
			}
			isQuery = true;
		} else if (op == 4) {
			auto it = ref.begin();
			std::advance(it, x - 1);
			got1 = T1::index(x);
			got2 = T2::index(x);
			if (got1 != *it || got2 != *it) {
				bad("followup index round=" + std::to_string(round));
			}
			isQuery = true;
		} else if (op == 5) {
			auto it = ref.lower_bound(x);
			int want = (it == ref.begin()) ? INT_MIN : *(--it);
			got1 = T1::pre(x);
			got2 = T2::pre(x);
			if (got1 != want || got2 != want) {
				bad("followup pre round=" + std::to_string(round));
			}
			isQuery = true;
		} else {
			auto it = ref.upper_bound(x);
			int want = (it == ref.end()) ? INT_MAX : *it;
			got1 = T1::post(x);
			got2 = T2::post(x);
			if (got1 != want || got2 != want) {
				bad("followup post round=" + std::to_string(round));
			}
			isQuery = true;
		}
		if (isQuery) {
			lastAns1 = got1;
			lastAns2 = got2;
			ans1 ^= lastAns1;
			ans2 ^= lastAns2;
		}
		if ((int) ref.size() != T1::size[T1::head] || (int) ref.size() != T2::siz[T2::head]) {
			bad("followup size round=" + std::to_string(round));
		}
	}
	if (ans1 != ans2) {
		bad("followup 两个版本的答案异或和不一致 round=" + std::to_string(round));
	}
}

static void testFollowUp() {
	for (int rd = 0; rd < 60; rd++) {
		checkFollowUpOneRound(rd);
	}
	// 边界：1e5 次插入 + 全等 + 每个位置的 rank
	{
		using T1 = FollowUp1;
		using T2 = FollowUp2;
		T1::init();
		T2::init();
		const int n = 100000;
		for (int i = 0; i < n; i++) {
			T1::add(5);
			T2::add(5);
		}
		if (T1::rank(5) != 1 || T2::getRank(5) != 1) {
			bad("followup 全等 rank 应为 1");
		}
		if (T1::index(n) != 5 || T2::index(n) != 5) {
			bad("followup 全等 index(n) 应为 5");
		}
		for (int i = 0; i < n; i++) {
			T1::remove(5);
			T2::remove(5);
		}
		if (T1::head != 0 || T2::head != 0) {
			bad("followup 删空后 head 应为 0");
		}
	}
	section("[6] FollowUp1/2 强制在线六操作 vs multiset（60 轮 + 1e5 全等边界）");
}

// ------------------------------------------------------------
// 7. 提根实验
// ------------------------------------------------------------
static void testShowDetail() {
	using T = ShowDetail;
	T::init();
	T::head = T::build1(1, 1000);
	if (T::height(T::head) != 1000) {
		bad("一字型长链初始高度应为 1000");
	}
	if (T::size[T::head] != 1000) {
		bad("一字型长链 size 应为 1000");
	}
	T::splay(T::cnt, 0);
	int h = T::height(T::head);
	if (h < 2 || h >= 600) {
		bad("一字型长链提根后高度应显著变小，实际 " + std::to_string(h));
	}
	// 之字形长链
	int before = T::cnt;
	T::head = T::build2(1, 1000, 0);
	if (T::cnt - before != 1000) {
		bad("之字形长链节点数应为 1000");
	}
	if (T::height(T::head) != 1000) {
		bad("之字形长链初始高度应为 1000");
	}
	T::splay(T::cnt, 0);
	h = T::height(T::head);
	if (h < 2 || h >= 600) {
		bad("之字形长链提根后高度应显著变小，实际 " + std::to_string(h));
	}
	section("[7] ShowDetail 一字型 / 之字型长链提根高度实验");
}

// ------------------------------------------------------------
int main() {
	// 每行立刻刷出去：万一后面崩了，也能看出崩在哪一节
	std::cout << std::unitbuf;
	std::cout << "class153 Splay 树全家桶：开始对拍\n";
	testSplay();
	testCashier();
	testLiterary();
	testBookcase();
	testMaintain();
	testFollowUp();
	testShowDetail();
	std::cout << "all pass\n";
	return 0;
}