// ============================================================
// class151 测试：暴力对拍 + 最大数据边界检查
//   g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
//   .\tests.exe
// 覆盖：
//   1. Code01_DescartesTree1 / Tree2  小根笛卡尔树，区间最左最小值暴力对拍
//   2. Code02_Treap1 / Treap2 / FollowUp1 / FollowUp2  multiset 暴力对拍六种操作
//   3. FollowUp1 / FollowUp2  强制在线编码回放，与暴力一致
//   4. Code03_TreeOrder  两次 BST 重建，先序 = 字典序最小插入序
//   5. Code04_CountingProblem  枚举 B、比较「最左最大值位置」结构
//   6. Code05_Periodni  枚举放格子，行连通判违规
//   7. Code06_RemovingBlocks  全排列模拟消除
// ============================================================
#define NO_MAIN

#include <bits/stdc++.h>
using namespace std;

#include "Code01_DescartesTree1.cpp"
#include "Code01_DescartesTree2.cpp"
#include "Code02_Treap1.cpp"
#include "Code02_Treap2.cpp"
#include "Code03_TreeOrder.cpp"
#include "Code04_CountingProblem.cpp"
#include "Code05_Periodni.cpp"
#include "Code06_RemovingBlocks.cpp"
#include "FollowUp1.cpp"
#include "FollowUp2.cpp"

static int fails = 0;

#define CHECK(cond) do { if (!(cond)) { fails++; if (fails <= 20) { printf("FAIL line %d: %s\n", __LINE__, #cond); } } } while (0)

static mt19937_64 rng(20261031ULL);

static int rnd(int lo, int hi) {
	return lo + (int) (rng() % (unsigned long long) (hi - lo + 1));
}

// ------------------------------------------------------------
// 1. 小根笛卡尔树：暴力（区间最左最小值当根）
// ------------------------------------------------------------
struct BruteCart {
	vector<int> arr;
	vector<int> L, R;
	int build(int l, int r) {
		if (l > r) {
			return 0;
		}
		int m = l;
		for (int i = l; i <= r; i++) {
			if (arr[i] < arr[m]) {
				m = i;
			}
		}
		L[m] = build(l, m - 1);
		R[m] = build(m + 1, r);
		return m;
	}
};

static void testDescartesSmall() {
	for (int rd = 0; rd < 300; rd++) {
		int n = rnd(1, 12);
		int mx = (rd % 3 == 0) ? 1 : ((rd % 3 == 1) ? 4 : 1000000);
		BruteCart b;
		b.arr.assign(n + 1, 0);
		b.L.assign(n + 1, 0);
		b.R.assign(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			b.arr[i] = rnd(1, mx);
		}
		int root = b.build(1, n);
		CHECK(root >= 1 && root <= n);

		using T1 = Code01_DescartesTree1;
		fill(T1::left + 1, T1::left + n + 1, 0);
		fill(T1::right + 1, T1::right + n + 1, 0);
		T1::n = n;
		for (int i = 1; i <= n; i++) {
			T1::arr[i] = b.arr[i];
		}
		T1::build();
		for (int i = 1; i <= n; i++) {
			CHECK(T1::left[i] == b.L[i]);
			CHECK(T1::right[i] == b.R[i]);
		}

		using T2 = Code01_DescartesTree2;
		fill(T2::left + 1, T2::left + n + 1, 0);
		fill(T2::right + 1, T2::right + n + 1, 0);
		T2::n = n;
		for (int i = 1; i <= n; i++) {
			T2::arr[i] = b.arr[i];
		}
		T2::build();
		for (int i = 1; i <= n; i++) {
			CHECK(T2::left[i] == b.L[i]);
			CHECK(T2::right[i] == b.R[i]);
		}

		long long a1 = 0, a2 = 0, c1 = 0, c2 = 0;
		for (int i = 1; i <= n; i++) {
			a1 ^= (long long) i * (T1::left[i] + 1);
			a2 ^= (long long) i * (T1::right[i] + 1);
			c1 ^= (long long) i * (b.L[i] + 1);
			c2 ^= (long long) i * (b.R[i] + 1);
		}
		CHECK(a1 == c1);
		CHECK(a2 == c2);
	}
	printf("  descartes small: ok\n");
}

// n 很大时检查建出来的确实是「中序 = 1..n」且满足小根堆
template <class T>
static bool checkCartesianBig(int n) {
	// 结构：每个左孩子下标更小、值严格更大；右孩子下标更大、值不小于父
	for (int i = 1; i <= n; i++) {
		if (T::left[i] != 0) {
			if (!(T::left[i] < i)) return false;
			if (!(T::arr[T::left[i]] > T::arr[i])) return false;
		}
		if (T::right[i] != 0) {
			if (!(T::right[i] > i)) return false;
			if (!(T::arr[T::right[i]] >= T::arr[i])) return false;
		}
	}
	// 中序遍历必须是 1,2,...,n（每个点出现一次且有序）
	int root = n > 0 ? T::stack[1] : 0;
	if (root == 0) return n == 0;
	int top = 0, cur = root, next = 1;
	while (cur != 0 || top > 0) {
		while (cur != 0) {
			T::stack[++top] = cur;
			cur = T::left[cur];
		}
		cur = T::stack[top--];
		if (cur != next) return false;
		next++;
		cur = T::right[cur];
	}
	return next == n + 1;
}

static void testDescartesBig() {
	using T1 = Code01_DescartesTree1;
	using T2 = Code01_DescartesTree2;
	// 1e6 规模两个实现互相对拍
	int n = 1000000;
	T1::n = T2::n = n;
	for (int i = 1; i <= n; i++) {
		int v = rnd(1, 100000);
		T1::arr[i] = v;
		T2::arr[i] = v;
	}
	fill(T1::left + 1, T1::left + n + 1, 0);
	fill(T1::right + 1, T1::right + n + 1, 0);
	fill(T2::left + 1, T2::left + n + 1, 0);
	fill(T2::right + 1, T2::right + n + 1, 0);
	T1::build();
	T2::build();
	long long a1 = 0, a2 = 0, b1 = 0, b2 = 0;
	for (int i = 1; i <= n; i++) {
		CHECK(T1::left[i] == T2::left[i]);
		CHECK(T1::right[i] == T2::right[i]);
		a1 ^= (long long) i * (T1::left[i] + 1);
		a2 ^= (long long) i * (T1::right[i] + 1);
		b1 ^= (long long) i * (T2::left[i] + 1);
		b2 ^= (long long) i * (T2::right[i] + 1);
	}
	CHECK(a1 == b1);
	CHECK(a2 == b2);
	CHECK(checkCartesianBig<T1>(n));
	printf("  descartes 1e6 cross-check: ok\n");

	// 1e7 规模（题目上限）跑一遍结构检查
	int big = 10000000;
	T1::n = big;
	fill(T1::left + 1, T1::left + big + 1, 0);
	fill(T1::right + 1, T1::right + big + 1, 0);
	for (int i = 1; i <= big; i++) {
		T1::arr[i] = rnd(1, 1000000000);
	}
	T1::build();
	CHECK(checkCartesianBig<T1>(big));
	printf("  descartes 1e7 build: ok\n");
}

// ------------------------------------------------------------
// 2. Treap 家族：multiset 暴力对拍
// ------------------------------------------------------------
template <class T>
static void testTreap(const char* name) {
	int before = fails;
	multiset<int> ms;
	for (int rd = 0; rd < 30; rd++) {
		T::clear();
		ms.clear();
		int ops = 400;
		for (int o = 0; o < ops; o++) {
			int kind = rnd(1, 6);
			int x = rnd(-30, 30);
			if (kind == 1) {
				T::add(x);
				ms.insert(x);
			} else if (kind == 2) {
				auto it = ms.find(x);
				if (it != ms.end()) {
					ms.erase(it);
				}
				T::remove(x);
			} else if (kind == 3) {
				int e = (int) distance(ms.begin(), ms.lower_bound(x)) + 1;
				CHECK(T::rank(x) == e);
			} else if (kind == 4) {
				if (!ms.empty()) {
					int k = rnd(1, (int) ms.size());
					auto it = ms.begin();
					advance(it, k - 1);
					CHECK(T::index(k) == *it);
				}
			} else if (kind == 5) {
				int e = INT_MIN;
				auto it = ms.lower_bound(x);
				if (it != ms.begin()) {
					e = *prev(it);
				}
				CHECK(T::pre(x) == e);
			} else {
				int e = INT_MAX;
				auto it = ms.upper_bound(x);
				if (it != ms.end()) {
					e = *it;
				}
				CHECK(T::post(x) == e);
			}
			CHECK(T::size[T::head] == (int) ms.size());
		}
	}
	// 大边界：加满 1e5 个，再做一遍查询
	T::clear();
	for (int i = 1; i <= 100000; i++) {
		T::add(rnd(-10000000, 10000000));
	}
	CHECK(T::size[T::head] == 100000);
	CHECK(T::rank(0) >= 1);
	printf("  %s: %s\n", name, fails == before ? "ok" : "FAILED");
}

// ------------------------------------------------------------
// 3. 强制在线版：同一份编码输入，两个实现 + 暴力三方一致
// ------------------------------------------------------------
template <class T>
static int runEncoded(const vector<int>& init, const vector<pair<int, int>>& opsEnc, vector<int>* dump) {
	T::clear();
	for (int v : init) {
		T::add(v);
	}
	int lastAns = 0, ans = 0;
	for (auto& pr : opsEnc) {
		int op = pr.first;
		int x = pr.second ^ lastAns;
		if (op == 1) {
			T::add(x);
		} else if (op == 2) {
			T::remove(x);
		} else if (op == 3) {
			lastAns = T::rank(x);
			ans ^= lastAns;
		} else if (op == 4) {
			lastAns = T::index(x);
			ans ^= lastAns;
		} else if (op == 5) {
			lastAns = T::pre(x);
			ans ^= lastAns;
		} else {
			lastAns = T::post(x);
			ans ^= lastAns;
		}
		if (dump != nullptr) {
			dump->push_back(lastAns);
		}
	}
	return ans;
}

static void testFollowUp() {
	int before = fails;
	for (int rd = 0; rd < 20; rd++) {
		vector<int> init;
		int n = rnd(1, 40);
		for (int i = 0; i < n; i++) {
			init.push_back(rnd(-25, 25));
		}
		// 先用暴力模拟，边模拟边生成「编码后」的输入流
		multiset<int> ms(init.begin(), init.end());
		vector<pair<int, int>> opsEnc;
		int lastAns = 0;
		int bruteAns = 0;
		int m = rnd(1, 200);
		for (int i = 0; i < m; i++) {
			int kind = rnd(1, 6);
			if (kind == 4 && ms.empty()) {
				kind = 3;
			}
			int target;
			int value = 0;
			if (kind == 4) {
				target = rnd(1, (int) ms.size());
			} else {
				target = rnd(-25, 25);
			}
			// 编码：程序里会先做 x ^= lastAns，所以必须用「这次操作之前」的 lastAns
			opsEnc.push_back({kind, target ^ lastAns});
			if (kind == 1) {
				ms.insert(target);
			} else if (kind == 2) {
				auto it = ms.find(target);
				if (it != ms.end()) {
					ms.erase(it);
				}
			} else if (kind == 3) {
				value = (int) distance(ms.begin(), ms.lower_bound(target)) + 1;
			} else if (kind == 4) {
				auto it = ms.begin();
				advance(it, target - 1);
				value = *it;
			} else if (kind == 5) {
				auto it = ms.lower_bound(target);
				value = (it == ms.begin()) ? INT_MIN : *prev(it);
			} else {
				auto it = ms.upper_bound(target);
				value = (it == ms.end()) ? INT_MAX : *it;
			}
			if (kind >= 3) {
				lastAns = value;
				bruteAns ^= value;
			}
		}
		int a1 = runEncoded<FollowUp1>(init, opsEnc, nullptr);
		int a2 = runEncoded<FollowUp2>(init, opsEnc, nullptr);
		CHECK(a1 == bruteAns);
		CHECK(a2 == bruteAns);
		CHECK(a1 == a2);
	}
	printf("  FollowUp online: %s\n", fails == before ? "ok" : "FAILED");
}

// ------------------------------------------------------------
// 4. 树的序：两次 BST 重建 + 先序 = 字典序最小插入序
// ------------------------------------------------------------
static vector<int> bruteTreeOrderPre(const vector<int>& timeOfValue, int n) {
	vector<int> Lc(n + 1, 0), Rc(n + 1, 0);
	vector<int> orderByTime(n + 1, 0);
	for (int v = 1; v <= n; v++) {
		orderByTime[timeOfValue[v]] = v;
	}
	int root = 0;
	for (int t = 1; t <= n; t++) {
		int v = orderByTime[t];
		if (root == 0) {
			root = v;
			continue;
		}
		int cur = root, p = 0;
		while (cur != 0) {
			p = cur;
			if (v < cur) {
				cur = Lc[cur];
			} else {
				cur = Rc[cur];
			}
		}
		if (v < p) {
			Lc[p] = v;
		} else {
			Rc[p] = v;
		}
	}
	vector<int> pre;
	vector<int> st;
	st.push_back(root);
	while (!st.empty()) {
		int u = st.back();
		st.pop_back();
		if (u == 0) {
			continue;
		}
		pre.push_back(u);
		if (Rc[u] != 0) {
			st.push_back(Rc[u]);
		}
		if (Lc[u] != 0) {
			st.push_back(Lc[u]);
		}
	}
	return pre;
}

static void testTreeOrder() {
	using T = Code03_TreeOrder;
	for (int rd = 0; rd < 200; rd++) {
		int n = rnd(1, 10);
		vector<int> perm(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			perm[i] = i;
		}
		for (int i = n; i >= 2; i--) {
			swap(perm[i], perm[rnd(1, i)]);
		}
		vector<int> timeOfValue(n + 1, 0);
		for (int t = 1; t <= n; t++) {
			timeOfValue[perm[t]] = t;
		}
		fill(T::left + 1, T::left + n + 1, 0);
		fill(T::right + 1, T::right + n + 1, 0);
		fill(T::stack + 1, T::stack + n + 1, 0);
		T::n = n;
		for (int v = 1; v <= n; v++) {
			T::arr[v] = timeOfValue[v];
		}
		T::build();
		int rootAfterBuild = T::stack[1];
		T::pre();
		vector<int> want = bruteTreeOrderPre(timeOfValue, n);
		CHECK((int) want.size() == n);
		for (int i = 1; i <= n; i++) {
			CHECK(T::arr[i] == want[i - 1]);
		}
		CHECK(rootAfterBuild == want[0]);
		// 用产出的先序再建一次 BST：形态必须完全一样（先序不变）
		vector<int> tv(n + 1, 0);
		for (int t = 1; t <= n; t++) {
			tv[T::arr[t]] = t;
		}
		vector<int> again = bruteTreeOrderPre(tv, n);
		CHECK((int) again.size() == n);
		for (int i = 1; i <= n; i++) {
			CHECK(again[i - 1] == T::arr[i]);
		}
	}
	// 链状大测试：正序 / 逆序插入（树高 n，构造仍必须 O(n)）
	for (int type = 0; type < 2; type++) {
		int n = 100000;
		fill(T::left + 1, T::left + n + 1, 0);
		fill(T::right + 1, T::right + n + 1, 0);
		T::n = n;
		for (int v = 1; v <= n; v++) {
			T::arr[v] = (type == 0) ? v : (n - v + 1);
		}
		T::build();
		T::pre();
		for (int i = 1; i <= n; i++) {
			CHECK(T::arr[i] == ((type == 0) ? i : (n - i + 1)));
		}
	}
	printf("  treeorder: ok\n");
}

// ------------------------------------------------------------
// 5. 序列计数：枚举 B，比较结构
// ------------------------------------------------------------
static string shapeOf(const vector<int>& v, int l, int r) {
	if (l > r) {
		return "#";
	}
	int m = l;
	for (int i = l; i <= r; i++) {
		if (v[i] > v[m]) {
			m = i;
		}
	}
	return "(" + shapeOf(v, l, m - 1) + shapeOf(v, m + 1, r) + ")";
}

static long long bruteCounting(vector<int>& a, int n, int m) {
	string want = shapeOf(a, 1, n);
	long long cnt = 0;
	vector<int> b(n + 1, 0);
	while (true) {
		bool ok = true;
		for (int i = 1; i <= n && ok; i++) {
			if (b[i] < 1 || b[i] > m) {
				ok = false;
			}
		}
		if (ok && shapeOf(b, 1, n) == want) {
			cnt++;
		}
		int pos = n;
		while (pos >= 1) {
			if (b[pos] < m) {
				b[pos]++;
				break;
			}
			b[pos] = 1;
			pos--;
		}
		if (pos == 0) {
			break;
		}
	}
	return cnt;
}

static void testCounting() {
	using T = Code04_CountingProblem;
	for (int rd = 0; rd < 40; rd++) {
		int n = rnd(1, 5);
		int m = rnd(1, 4);
		vector<int> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(1, m);
		}
		// dp 表在 compute() 内部按 n、m 现开，每轮天然是干净的，不用重置
		fill(T::left + 1, T::left + n + 1, 0);
		fill(T::right + 1, T::right + n + 1, 0);
		fill(T::stack + 1, T::stack + n + 1, 0);
		T::n = n;
		T::m = m;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = a[i];
		}
		long long got = T::compute();
		long long want = bruteCounting(a, n, m);
		CHECK(got == want);
	}
	// 最大边界：n * m <= 1e6
	{
		int n = 200000, m = 5;
		fill(T::left + 1, T::left + n + 1, 0);
		fill(T::right + 1, T::right + n + 1, 0);
		T::n = n;
		T::m = m;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = rnd(1, m);
		}
		long long got = T::compute();
		CHECK(got >= 0);
		printf("  counting 2e5*5 = %lld\n", got);
	}
	printf("  counting: ok\n");
}

// ------------------------------------------------------------
// 6. 表格填数：枚举放格子
// ------------------------------------------------------------
static long long brutePeriodni(vector<int>& h, int n, int k) {
	vector<pair<int, int>> chosen;
	long long cnt = 0;
	function<void(int)> rec = [&](int col) {
		if ((int) chosen.size() > k) {
			return;
		}
		if ((int) chosen.size() + (n - col + 1) < k) {
			return;
		}
		if (col == n + 1) {
			if ((int) chosen.size() == k) {
				cnt++;
			}
			return;
		}
		rec(col + 1);
		for (int r = 1; r <= h[col]; r++) {
			bool ok = true;
			for (auto& pr : chosen) {
				if (pr.second != r) {
					continue;
				}
				int a = min(pr.first, col) + 1;
				int b = max(pr.first, col) - 1;
				int mn = INT_MAX;
				for (int c = a; c <= b; c++) {
					mn = min(mn, h[c]);
				}
				bool connected = (b < a) || (mn >= r);
				if (connected) {
					ok = false;
					break;
				}
			}
			if (ok) {
				chosen.push_back({col, r});
				rec(col + 1);
				chosen.pop_back();
			}
		}
	};
	rec(1);
	return cnt;
}

static void testPeriodni() {
	using T = Code05_Periodni;
	for (int rd = 0; rd < 40; rd++) {
		int n = rnd(1, 5);
		int k = rnd(0, min(n, 3));
		vector<int> h(n + 1, 0);
		int mxH = rnd(1, 3);
		for (int i = 1; i <= n; i++) {
			h[i] = rnd(0, mxH);
		}
		memset(T::arr, 0, sizeof(T::arr));
		memset(T::left, 0, sizeof(T::left));
		memset(T::right, 0, sizeof(T::right));
		memset(T::stack, 0, sizeof(T::stack));
		memset(T::size, 0, sizeof(T::size));
		memset(T::tmp, 0, sizeof(T::tmp));
		memset(T::dp, 0, sizeof(T::dp));
		T::n = n;
		T::k = k;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = h[i];
		}
		long long got = T::compute();
		long long want = brutePeriodni(h, n, k);
		CHECK(got == want);
	}
	// 大边界 n=200 k=200（复杂度 ~ n*k*k）
	{
		int n = 200, k = 200;
		memset(T::arr, 0, sizeof(T::arr));
		memset(T::left, 0, sizeof(T::left));
		memset(T::right, 0, sizeof(T::right));
		memset(T::stack, 0, sizeof(T::stack));
		memset(T::size, 0, sizeof(T::size));
		memset(T::tmp, 0, sizeof(T::tmp));
		memset(T::dp, 0, sizeof(T::dp));
		T::n = n;
		T::k = k;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = rnd(1, 1000000);
		}
		long long got = T::compute();
		CHECK(got >= 0);
		printf("  periodni 200x200 = %lld\n", got);
	}
	printf("  periodni: ok\n");
}

// ------------------------------------------------------------
// 7. 砖块消除：全排列模拟
// ------------------------------------------------------------
static long long bruteRemoving(vector<int>& a, int n) {
	vector<int> perm(n);
	iota(perm.begin(), perm.end(), 0);
	long long total = 0;
	do {
		vector<char> alive(n, 1);
		for (int idx : perm) {
			int l = idx, r = idx;
			while (l > 0 && alive[l - 1]) {
				l--;
			}
			while (r + 1 < n && alive[r + 1]) {
				r++;
			}
			long long s = 0;
			for (int j = l; j <= r; j++) {
				s += a[j];
			}
			total = (total + s % 1000000007LL) % 1000000007LL;
			alive[idx] = 0;
		}
	} while (next_permutation(perm.begin(), perm.end()));
	return total;
}

static void testRemoving() {
	using T = Code06_RemovingBlocks;
	for (int rd = 0; rd < 40; rd++) {
		int n = rnd(1, 6);
		vector<int> a(n + 1, 0);
		int mx = (rd % 2 == 0) ? 6 : 1000000000;
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(1, mx);
		}
		T::n = n;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = a[i];
		}
		vector<int> a0(n);
		for (int i = 0; i < n; i++) {
			a0[i] = a[i + 1];
		}
		long long got = T::compute();
		long long want = bruteRemoving(a0, n);
		CHECK(got == want);
	}
	// 大边界 n = 1e5
	{
		int n = 100000;
		T::n = n;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = rnd(1, 1000000000);
		}
		long long got = T::compute();
		CHECK(got >= 0 && got < 1000000007LL);
		printf("  removing 1e5 = %lld\n", got);
	}
	printf("  removing: ok\n");
}

int main() {
	printf("class151 tests start\n");
	testDescartesSmall();
	testDescartesBig();
	testTreap<Code02_Treap1>("Code02_Treap1");
	testTreap<Code02_Treap2>("Code02_Treap2");
	testTreap<FollowUp1>("FollowUp1");
	testTreap<FollowUp2>("FollowUp2");
	testFollowUp();
	testTreeOrder();
	testCounting();
	testPeriodni();
	testRemoving();
	if (fails != 0) {
		printf("FAILED: %d checks\n", fails);
		return 1;
	}
	printf("all pass\n");
	return 0;
}
