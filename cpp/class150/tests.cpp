// ============================================================
// 第 150 集【扩展】有序表专题3-替罪羊树 —— tests.cpp
// 暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_ShowDetails.cpp"
#include "Code02_ScapeGoat1.cpp"
#include "Code02_ScapeGoat2.cpp"
#include "Better1.cpp"
#include "Better2.cpp"

#include <random>

static int g_case = 0;

#define CHECK(cond, what)                                                      \
	do {                                                                       \
		if (!(cond)) {                                                         \
			cerr << "FAIL [" << what << "] case " << g_case << "\n";           \
			exit(1);                                                           \
		}                                                                      \
	} while (0)

static mt19937 rng(20261211u);

static int rnd(int l, int r) { // [l, r]
	return (int) (rng() % (unsigned) (r - l + 1)) + l;
}

// ------------------------------------------------------------
// 暴力：pbds 红黑树，带 order_of_key / find_by_order
// ------------------------------------------------------------
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

struct Brute {
	using Ord = tree<pair<int, int>, null_type, less<pair<int, int>>, rb_tree_tag,
			tree_order_statistics_node_update>;

	Ord t;
	int ver = 0;

	void add(int x) {
		t.insert({x, ver++});
	}

	void remove(int x) {
		auto it = t.lower_bound({x, INT_MIN});
		if (it != t.end() && it->first == x) {
			t.erase(it);
		}
	}

	int cntLess(int x) {
		return (int) t.order_of_key({x, INT_MIN});
	}

	int rank(int x) {
		return cntLess(x) + 1;
	}

	int kth(int k) {
		return t.find_by_order(k - 1)->first;
	}

	int pre(int x) {
		int c = cntLess(x);
		return c == 0 ? INT_MIN : t.find_by_order(c - 1)->first;
	}

	int post(int x) {
		int c = cntLess(x + 1);
		return c == (int) t.size() ? INT_MAX : t.find_by_order(c)->first;
	}

	int size() {
		return (int) t.size();
	}

	void clear() {
		t.clear();
		ver = 0;
	}
};

// ------------------------------------------------------------
// 四个被测实现统一成同一套接口
// ------------------------------------------------------------
struct Sg1 {
	static void add(int x) { Code02_ScapeGoat1::add(x); }
	static void rem(int x) { Code02_ScapeGoat1::remove(x); }
	static int rk(int x) { return Code02_ScapeGoat1::rank(x); }
	static int kth(int k) { return Code02_ScapeGoat1::index(k); }
	static int pre(int x) { return Code02_ScapeGoat1::pre(x); }
	static int post(int x) { return Code02_ScapeGoat1::post(x); }
	static void clr() { Code02_ScapeGoat1::clear(); }
};

struct Sg2 {
	static void add(int x) { Code02_ScapeGoat2::add(x); }
	static void rem(int x) { Code02_ScapeGoat2::remove(x); }
	static int rk(int x) { return Code02_ScapeGoat2::getRank(x); }
	static int kth(int k) { return Code02_ScapeGoat2::index(k); }
	static int pre(int x) { return Code02_ScapeGoat2::pre(x); }
	static int post(int x) { return Code02_ScapeGoat2::post(x); }
	static void clr() { Code02_ScapeGoat2::clear(); }
};

struct B1 {
	static void add(int x) { Better1::add(x); }
	static void rem(int x) { Better1::remove(x); }
	static int rk(int x) { return Better1::rank(x); }
	static int kth(int k) { return Better1::index(k); }
	static int pre(int x) { return Better1::pre(x); }
	static int post(int x) { return Better1::post(x); }
	// Better1 本来就不需要 clear（原 java 也没有），对拍前把根和计数归零即可
	static void clr() { Better1::root = 0; Better1::cntn = 0; }
};

struct B2 {
	static void add(int x) { Better2::add(x); }
	static void rem(int x) { Better2::remove(x); }
	static int rk(int x) { return Better2::getRank(x); }
	static int kth(int k) { return Better2::index(k); }
	static int pre(int x) { return Better2::pre(x); }
	static int post(int x) { return Better2::post(x); }
	static void clr() { Better2::root = 0; Better2::cntn = 0; }
};

// ------------------------------------------------------------
// 不变量检查
// ------------------------------------------------------------
// 1) Code02_ScapeGoat1 / 2：size = 左 size + 右 size + count，diff 同理
// 2) 中序遍历 key 严格递增（词频压缩后同一 key 只有一个节点）
// 3) 平衡条件 ALPHA * diff >= max(左 diff, 右 diff)
// 4) Better1 / 2：aliveSiz = 存活标记 + 两个儿子的 aliveSiz，中序 key 非降
static int sg1Chk(int i) {
	using S = Code02_ScapeGoat1;
	if (i == 0) {
		return 0;
	}
	int l = sg1Chk(S::left[i]);
	int r = sg1Chk(S::right[i]);
	CHECK(S::size[i] == l + r + S::count[i], "sg1 size");
	CHECK(S::diff[i] == S::diff[S::left[i]] + S::diff[S::right[i]] + (S::count[i] > 0 ? 1 : 0), "sg1 diff");
	if (S::left[i]) {
		CHECK(S::key[S::left[i]] < S::key[i], "sg1 key left");
	}
	if (S::right[i]) {
		CHECK(S::key[S::right[i]] > S::key[i], "sg1 key right");
	}
	CHECK(S::ALPHA * S::diff[i] + 1e-9 >= (double) std::max(S::diff[S::left[i]], S::diff[S::right[i]]), "sg1 balance");
	return S::size[i];
}

static int sg2Chk(int i) {
	using S = Code02_ScapeGoat2;
	if (i == 0) {
		return 0;
	}
	int l = sg2Chk(S::ls[i]);
	int r = sg2Chk(S::rs[i]);
	CHECK(S::siz[i] == l + r + S::key_count[i], "sg2 siz");
	CHECK(S::diff[i] == S::diff[S::ls[i]] + S::diff[S::rs[i]] + (S::key_count[i] > 0 ? 1 : 0), "sg2 diff");
	if (S::ls[i]) {
		CHECK(S::key[S::ls[i]] < S::key[i], "sg2 key left");
	}
	if (S::rs[i]) {
		CHECK(S::key[S::rs[i]] > S::key[i], "sg2 key right");
	}
	CHECK(S::ALPHA * S::diff[i] + 1e-9 >= (double) std::max(S::diff[S::ls[i]], S::diff[S::rs[i]]), "sg2 balance");
	return S::siz[i];
}

static int b1Chk(int i) {
	using S = Better1;
	if (i == 0) {
		return 0;
	}
	int l = b1Chk(S::ls[i]);
	int r = b1Chk(S::rs[i]);
	CHECK(S::aliveSiz[i] == l + r + (S::alive[i] ? 1 : 0), "b1 aliveSiz");
	if (S::ls[i]) {
		CHECK(S::key[S::ls[i]] <= S::key[i], "b1 key left");
	}
	if (S::rs[i]) {
		// 重构时同一个 key 可能被分到两边，右树只保证 key 不减
		CHECK(S::key[S::rs[i]] >= S::key[i], "b1 key right");
	}
	CHECK(S::ALPHA * S::aliveSiz[i] + 1e-9 >= (double) std::max(S::aliveSiz[S::ls[i]], S::aliveSiz[S::rs[i]]), "b1 balance");
	return S::aliveSiz[i];
}

static int b2Chk(int i) {
	using S = Better2;
	if (i == 0) {
		return 0;
	}
	int l = b2Chk(S::ls[i]);
	int r = b2Chk(S::rs[i]);
	CHECK(S::aliveSiz[i] == l + r + (S::alive[i] ? 1 : 0), "b2 aliveSiz");
	if (S::ls[i]) {
		CHECK(S::key[S::ls[i]] <= S::key[i], "b2 key left");
	}
	if (S::rs[i]) {
		CHECK(S::key[S::rs[i]] >= S::key[i], "b2 key right");
	}
	CHECK(S::ALPHA * S::aliveSiz[i] + 1e-9 >= (double) std::max(S::aliveSiz[S::ls[i]], S::aliveSiz[S::rs[i]]), "b2 balance");
	return S::aliveSiz[i];
}

static int b1Depth(int i) {
	if (i == 0) {
		return 0;
	}
	return std::max(b1Depth(Better1::ls[i]), b1Depth(Better1::rs[i])) + 1;
}

// ------------------------------------------------------------
// 随机对拍：六个操作全测，每一步都和 Brute 比
// kind：0=Code02_ScapeGoat1，1=Code02_ScapeGoat2，2=Better1，3=Better2
// ------------------------------------------------------------
template <class T>
static void randomTest(int ops, int lo, int hi, int seed, const char *name, int kind) {
	g_case++;
	T::clr();
	Brute b;
	mt19937 r(seed);
	for (int step = 0; step < ops; step++) {
		int op = (int) (r() % 6);
		int x = lo + (int) (r() % (unsigned) (hi - lo + 1));
		if (op == 0 || op == 1) {
			T::add(x);
			b.add(x);
		} else if (op == 2) {
			T::rem(x);
			b.remove(x);
		} else if (op == 3) {
			CHECK(T::rk(x) == b.rank(x), name);
		} else if (op == 4) {
			if (b.size() > 0) {
				int k = 1 + (int) (r() % (unsigned) b.size());
				CHECK(T::kth(k) == b.kth(k), name);
			}
		} else if (op == 5) {
			CHECK(T::pre(x) == b.pre(x), name);
			CHECK(T::post(x) == b.post(x), name);
		}
	}
	if (kind == 0) {
		CHECK(sg1Chk(Code02_ScapeGoat1::head) == b.size(), "sg1 total");
		CHECK(Code02_ScapeGoat1::size[Code02_ScapeGoat1::head] == b.size(), "sg1 matches brute");
	} else if (kind == 1) {
		CHECK(sg2Chk(Code02_ScapeGoat2::head) == b.size(), "sg2 total");
		CHECK(Code02_ScapeGoat2::siz[Code02_ScapeGoat2::head] == b.size(), "sg2 matches brute");
	} else if (kind == 2) {
		CHECK(b1Chk(Better1::root) == b.size(), "b1 total");
		CHECK(Better1::aliveSiz[Better1::root] == b.size(), "b1 matches brute");
	} else {
		CHECK(b2Chk(Better2::root) == b.size(), "b2 total");
		CHECK(Better2::aliveSiz[Better2::root] == b.size(), "b2 matches brute");
	}
}

// 只跑某一个实现的小数据对拍（checker 只查该实现自己）
template <class T>
static void randomTestOne(int ops, int lo, int hi, int seed, const char *name, int kind) {
	g_case++;
	T::clr();
	Brute b;
	mt19937 r(seed);
	for (int step = 0; step < ops; step++) {
		int op = (int) (r() % 6);
		int x = lo + (int) (r() % (unsigned) (hi - lo + 1));
		if (op == 0) {
			T::add(x);
			b.add(x);
		} else if (op == 1) {
			T::rem(x);
			b.remove(x);
		} else if (op == 2) {
			CHECK(T::rk(x) == b.rank(x), name);
		} else if (op == 3) {
			if (b.size() > 0) {
				int k = 1 + (int) (r() % (unsigned) b.size());
				CHECK(T::kth(k) == b.kth(k), name);
			}
		} else if (op == 4) {
			CHECK(T::pre(x) == b.pre(x), name);
		} else {
			CHECK(T::post(x) == b.post(x), name);
		}
	}
	if (kind == 0) {
		CHECK(sg1Chk(Code02_ScapeGoat1::head) == b.size(), "sg1 one total");
	} else if (kind == 1) {
		CHECK(sg2Chk(Code02_ScapeGoat2::head) == b.size(), "sg2 one total");
	} else if (kind == 2) {
		CHECK(b1Chk(Better1::root) == b.size(), "b1 one total");
	} else {
		CHECK(b2Chk(Better2::root) == b.size(), "b2 one total");
	}
}

int main() {
	// ========================================================
	// 1. 小数据随机对拍：值域很小，制造大量重复 key
	// ========================================================
	Sg1::clr();
	Sg2::clr();
	B1::clr();
	B2::clr();

	randomTestOne<Sg1>(4000, -6, 6, 1, "sg1 small", 0);
	randomTestOne<Sg2>(4000, -6, 6, 2, "sg2 small", 1);
	randomTestOne<B1>(4000, -6, 6, 3, "b1 small", 2);
	randomTestOne<B2>(4000, -6, 6, 4, "b2 small", 3);

	// 每个实现都完整跑一遍（同时校验各自的结构不变量）
	randomTest<Sg1>(2000, -8, 8, 5, "sg1 full small", 0);
	randomTest<Sg2>(2000, -8, 8, 6, "sg2 full small", 1);
	randomTest<B1>(2000, -8, 8, 7, "b1 full small", 2);
	randomTest<B2>(2000, -8, 8, 8, "b2 full small", 3);

	// ========================================================
	// 2. 最大值域：[-10^7, 10^7]，10^5 次操作
	// ========================================================
	randomTest<Sg1>(100000, -10000000, 10000000, 11, "sg1 large", 0);
	randomTest<Sg2>(100000, -10000000, 10000000, 12, "sg2 large", 1);
	randomTest<B1>(100000, -10000000, 10000000, 13, "b1 large", 2);
	randomTest<B2>(100000, -10000000, 10000000, 14, "b2 large", 3);

	// ========================================================
	// 3. 单调插入 / 单调删除：专打重构触发条件
	// ========================================================
	{
		g_case++;
		const int N = 50000;
		Sg1::clr();
		Brute b;
		for (int x = 1; x <= N; x++) {
			Sg1::add(x);
			b.add(x);
		}
		CHECK(Code02_ScapeGoat1::size[Code02_ScapeGoat1::head] == N, "sg1 asc size");
		for (int k = 1; k <= N; k += 997) {
			CHECK(Sg1::kth(k) == k, "sg1 asc kth");
		}
		CHECK(Sg1::rk(1) == 1, "sg1 asc rank min");
		CHECK(Sg1::rk(N) == N, "sg1 asc rank max");
		CHECK(Sg1::pre(1) == INT_MIN, "sg1 asc pre min");
		CHECK(Sg1::post(N) == INT_MAX, "sg1 asc post max");
		for (int x = 1; x <= N; x += 2) { // 删掉所有奇数
			Sg1::rem(x);
			b.remove(x);
		}
		CHECK(Code02_ScapeGoat1::size[Code02_ScapeGoat1::head] == (int) b.size(), "sg1 asc after erase");
		for (int k = 1; k <= b.size(); k += 97) {
			CHECK(Sg1::kth(k) == b.kth(k), "sg1 asc erase kth");
		}
		sg1Chk(Code02_ScapeGoat1::head);
	}
	{
		g_case++;
		const int N = 50000;
		B1::clr();
		Brute b;
		for (int x = N; x >= 1; x--) { // 递减插入
			B1::add(x);
			b.add(x);
		}
		CHECK(Better1::aliveSiz[Better1::root] == N, "b1 desc size");
		for (int k = 1; k <= N; k += 997) {
			CHECK(B1::kth(k) == k, "b1 desc kth");
		}
		for (int x = N; x >= 1; x -= 2) {
			B1::rem(x);
			b.remove(x);
		}
		CHECK(Better1::aliveSiz[Better1::root] == (int) b.size(), "b1 desc after erase");
		for (int k = 1; k <= b.size(); k += 97) {
			CHECK(B1::kth(k) == b.kth(k), "b1 desc erase kth");
		}
		b1Chk(Better1::root);
	}

	// ========================================================
	// 4. 同一 key 插 30000 次：词频压缩 vs 死亡标记两条路都要对
	// ========================================================
	{
		g_case++;
		const int N = 30000;
		const int V = 12345;
		Sg1::clr();
		for (int i = 0; i < N; i++) {
			Sg1::add(V);
		}
		CHECK(Code02_ScapeGoat1::count[Code02_ScapeGoat1::head] == N, "sg1 same count");
		CHECK(Code02_ScapeGoat1::diff[Code02_ScapeGoat1::head] == 1, "sg1 same diff");
		CHECK(Sg1::rk(V) == 1, "sg1 same rank");
		CHECK(Sg1::kth(1) == V && Sg1::kth(N) == V, "sg1 same kth");
		CHECK(Sg1::pre(V) == INT_MIN, "sg1 same pre");
		CHECK(Sg1::post(V) == INT_MAX, "sg1 same post");
		for (int i = 0; i < N; i++) { // 全部删回去
			Sg1::rem(V);
		}
		CHECK(Code02_ScapeGoat1::size[Code02_ScapeGoat1::head] == 0, "sg1 same removed");
		CHECK(Sg1::rk(V) == 1, "sg1 empty rank");
	}
	{
		g_case++;
		const int N = 30000;
		const int V = 12345;
		B1::clr();
		for (int i = 0; i < N; i++) {
			B1::add(V);
		}
		CHECK(Better1::aliveSiz[Better1::root] == N, "b1 same size");
		CHECK(B1::rk(V) == 1, "b1 same rank");
		CHECK(B1::kth(1) == V && B1::kth(N) == V, "b1 same kth");
		CHECK(B1::pre(V) == INT_MIN, "b1 same pre");
		CHECK(B1::post(V) == INT_MAX, "b1 same post");
		CHECK(b1Depth(Better1::root) <= 100, "b1 same depth"); // 同一个 key 也不能退化成链
		for (int i = 0; i < N; i++) {
			B1::rem(V);
		}
		CHECK(Better1::aliveSiz[Better1::root] == 0, "b1 same removed");
		// 空树（全是死亡节点）后继续插入，靠 aliveSiz==0 的剪枝替换子树
		B1::add(7);
		CHECK(Better1::aliveSiz[Better1::root] == 1, "b1 insert after empty");
		CHECK(B1::kth(1) == 7, "b1 kth after empty");
		b1Chk(Better1::root);
	}

	// ========================================================
	// 5. Better1/2 的 P6136 强制在线流程：x ^= lastAns
	// ========================================================
	{
		g_case++;
		const int N = 2000;
		const int M = 100000;
		B1::clr();
		Brute b;
		mt19937 r(99);
		for (int i = 0; i < N; i++) { // 先垫 n 个元素，模拟 P6136 的初始序列
			int v = rnd(-10000000, 10000000);
			B1::add(v);
			b.add(v);
		}
		struct Q { int op, x, third; };
		vector<Q> qs;
		int lastAns = 0;
		long long expectXor = 0;
		for (int i = 0; i < M; i++) {
			int op = 1 + (int) (r() % 6);
			int plain;
			if (op == 4) {
				if (b.size() == 0) { // 空树查第 k 小没意义，退化成查排名
					op = 3;
					plain = -10000000 + (int) (r() % 20000001u);
				} else {
					plain = 1 + (int) (r() % (unsigned) b.size()); // 第 k 小，k 用排名 1..size
				}
			} else {
				plain = -10000000 + (int) (r() % 20000001u);
			}
			// 写进输入文件的是 x = plain ^ lastAns，解码后结构体真正处理的是 plain
			int x = plain ^ lastAns;
			qs.push_back({op, x, 0});
			if (op == 1) {
				b.add(plain);
			} else if (op == 2) {
				b.remove(plain);
			} else if (op == 3) {
				lastAns = b.rank(plain);
				qs.back().third = lastAns;
				expectXor ^= lastAns;
			} else if (op == 4) {
				lastAns = b.kth(plain);
				qs.back().third = lastAns;
				expectXor ^= lastAns;
			} else if (op == 5) {
				lastAns = b.pre(plain);
				qs.back().third = lastAns;
				expectXor ^= lastAns;
			} else {
				lastAns = b.post(plain);
				qs.back().third = lastAns;
				expectXor ^= lastAns;
			}
		}
		// 用被测结构重放一遍同样的在线流程
		int la = 0;
		long long got = 0;
		for (auto &q : qs) {
			int op = q.op, x = q.x ^ la;
			if (op == 1) {
				B1::add(x);
			} else if (op == 2) {
				B1::rem(x);
			} else if (op == 3) {
				la = B1::rk(x);
				got ^= la;
			} else if (op == 4) {
				la = B1::kth(x);
				got ^= la;
			} else if (op == 5) {
				la = B1::pre(x);
				got ^= la;
			} else {
				la = B1::post(x);
				got ^= la;
			}
			if (op >= 3) {
				CHECK(q.third == la, "b1 online step ans");
			}
		}
		CHECK(got == expectXor, "b1 online xor");
		b1Chk(Better1::root);
	}

	// ========================================================
	// 6. Code01_ShowDetails 实验代码的自检
	//    插入 1~10000 后：size=10000、diff=10000、中序严格递增
	// ========================================================
	{
		g_case++;
		using E = Code01_ShowDetails;
		E::ALPHA = 0.7;
		E::max = 10000;
		E::cost = 0;
		for (int i = 1; i <= E::max; i++) {
			E::add(i);
		}
		CHECK(E::cnt == 10000, "exp nodes");
		CHECK(E::size[E::head] == 10000, "exp size");
		CHECK(E::diff[E::head] == 10000, "exp diff");
		CHECK(E::deep(E::head) <= 32, "exp height"); // O(log n)
		CHECK(E::cost > 0, "exp rebuild cost");
		for (int i = 1; i <= 10000; i++) {
			CHECK(E::index(i) == i, "exp kth");
		}
		CHECK(E::rank(1) == 1, "exp rank min");
		CHECK(E::rank(10000) == 10000, "exp rank max");
		CHECK(E::pre(1) == INT_MIN, "exp pre");
		CHECK(E::post(10000) == INT_MAX, "exp post");
		// 再来一组重复 key：同一个数插 5000 次
		for (int i = 0; i < 5000; i++) {
			E::add(777777);
		}
		int p = E::head; // index() 返回的是 key，不是节点编号，这里自己走一遍找节点
		while (E::key[p] != 777777) {
			p = E::key[p] > 777777 ? E::left[p] : E::right[p];
		}
		CHECK(E::count[p] == 5000, "exp dup count");
		CHECK(E::size[E::head] == 15000, "exp dup size");
		CHECK(E::rank(777777) == 10001, "exp dup rank");
		E::clear();
		CHECK(E::cnt == 0 && E::head == 0, "exp clear");
	}

	// ========================================================
	// 7. 空树边界：什么都没插就查询
	// ========================================================
	{
		g_case++;
		Sg1::clr();
		CHECK(Sg1::rk(5) == 1, "empty rank");
		CHECK(Sg1::pre(5) == INT_MIN, "empty pre");
		CHECK(Sg1::post(5) == INT_MAX, "empty post");
		Sg1::rem(5); // 删不存在的数，不能崩
		B1::clr();
		CHECK(B1::rk(5) == 1, "b1 empty rank");
		CHECK(B1::pre(5) == INT_MIN, "b1 empty pre");
		CHECK(B1::post(5) == INT_MAX, "b1 empty post");
		B1::rem(5);
	}

	cout << "all pass\n";
	return 0;
}