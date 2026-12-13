// ============================================================
// 第 152 集 tests.cpp —— 机器对拍 / 边界 / 样例手算 / 大规模
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// 说明：本集 15 个 java 文件里没有 Compare.java（没有随仓库分发的对拍器），
//       这里按左程云课上「随机小规模对拍 + 边界 + 手算样例 + 大规模」的思路
//       重建对拍器，主模式直接是 main，出错打印 FAIL 并 exit 1。
// 注意执行顺序：Code03_TextEditor2 混用 cin 和 getchar，依赖 stdio 同步，
//       所以必须在任何一个 solve() 调用 ios::sync_with_stdio(false) 之前先跑完。
// ============================================================
#define NO_MAIN
// 对拍时把 4 个可持久化版本的大静态数组上限调小（默认值见各文件内 #ifndef），
// 否则 Code05/Code06 的 4 份 MAXN*50 / MAXN*100 数组加起来会超过 PE 的
// 2GB 静态段重定位上限，链接直接失败（relocation truncated to fit）。
// 取小后依然覆盖本文件所有用例的最大规模（n=100000 与 n=60000）。
#define CLASS152_MAXN 100001
#define CLASS152_MAXM 4000000
#include "Code01_FHQTreapWithCount1.cpp"
#include "Code01_FHQTreapWithCount2.cpp"
#include "Code02_FHQTreapWithoutCount1.cpp"
#include "Code02_FHQTreapWithoutCount2.cpp"
#include "Code03_TextEditor1.cpp"
#include "Code03_TextEditor2.cpp"
#include "Code03_TextEditor3.cpp"
#include "Code04_LiteraryTree1.cpp"
#include "Code04_LiteraryTree2.cpp"
#include "Code05_PersistentFHQTreap1.cpp"
#include "Code05_PersistentFHQTreap2.cpp"
#include "Code06_PersistentLiteraryTree1.cpp"
#include "Code06_PersistentLiteraryTree2.cpp"
#include "FollowUp1.cpp"
#include "FollowUp2.cpp"

#include <io.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <functional>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <random>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;

static const char* IN_PATH = "class152_t_in.txt";

static const char* OUT_PATH = "class152_t_out.txt";

// ---------------------------- 通用工具 ----------------------------

static void fail(const string& msg) {
	printf("FAIL: %s\n", msg.c_str());
	fflush(stdout);
	exit(1);
}

static void writeTextFile(const char* path, const string& s) {
	FILE* f = fopen(path, "wb");
	if (f == nullptr) {
		fail("临时输入文件打不开");
	}
	fwrite(s.data(), 1, s.size(), f);
	fclose(f);
}

static string readTextFile(const char* path) {
	string s;
	FILE* f = fopen(path, "rb");
	if (f == nullptr) {
		fail("临时输出文件打不开");
	}
	char buf[8192];
	size_t n;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0) {
		s.append(buf, n);
	}
	fclose(f);
	return s;
}

// 把 fd 0/1 临时指到文件上，这样 cin/cout/printf/getchar 读写的都是同一份数据
static string runStdio(const function<void()>& fn, const string& input) {
	writeTextFile(IN_PATH, input);
	fflush(stdin);
	fflush(stdout);
	clearerr(stdin);
	cin.clear();
	cout.clear();
	int oldIn = _dup(_fileno(stdin));
	int oldOut = _dup(_fileno(stdout));
	FILE* fi = fopen(IN_PATH, "rb");
	FILE* fo = fopen(OUT_PATH, "wb");
	if (fi == nullptr || fo == nullptr) {
		fail("临时重定向文件打不开");
	}
	_dup2(_fileno(fi), _fileno(stdin));
	_dup2(_fileno(fo), _fileno(stdout));
	fn();
	cout.flush();
	fflush(stdout);
	_dup2(oldIn, _fileno(stdin));
	_dup2(oldOut, _fileno(stdout));
	_close(oldIn);
	_close(oldOut);
	fclose(fi);
	fclose(fo);
	fflush(stdin);
	clearerr(stdin);
	clearerr(stdout);
	return readTextFile(OUT_PATH);
}

// 直接吃 FILE* 的解法（Code03_TextEditor1/3、Code05/06 的 1 号版、FollowUp1）
static string runFile(const function<void(FILE*, FILE*)>& fn, const string& input) {
	writeTextFile(IN_PATH, input);
	FILE* fi = fopen(IN_PATH, "rb");
	FILE* fo = fopen(OUT_PATH, "wb");
	if (fi == nullptr || fo == nullptr) {
		fail("临时重定向文件打不开");
	}
	fn(fi, fo);
	fclose(fi);
	fclose(fo);
	return readTextFile(OUT_PATH);
}

static vector<long long> toNumbers(const string& s) {
	vector<long long> v;
	long long x;
	istringstream is(s);
	while (is >> x) {
		v.push_back(x);
	}
	return v;
}

static string escapeText(const string& s, size_t limit) {
	string r;
	for (size_t i = 0; i < s.size() && i < limit; i++) {
		char c = s[i];
		if (c == '\n') {
			r += "\\n";
		} else if (c == '\r') {
			r += "\\r";
		} else if (c == '\t') {
			r += "\\t";
		} else if ((unsigned char) c < 32) {
			char tmp[16];
			snprintf(tmp, sizeof(tmp), "\\x%02X", (unsigned char) c);
			r += tmp;
		} else {
			r += c;
		}
	}
	if (s.size() > limit) {
		r += "...";
	}
	return r;
}

static void expectNumbers(const char* name, const char* tag, const vector<long long>& got,
		const vector<long long>& want) {
	if (got.size() != want.size()) {
		char buf[512];
		snprintf(buf, sizeof(buf), "%s 在 %s 上答案个数不对：得到 %d 个，期望 %d 个", name, tag,
				(int) got.size(), (int) want.size());
		fail(buf);
	}
	for (size_t i = 0; i < want.size(); i++) {
		if (got[i] != want[i]) {
			char buf[512];
			snprintf(buf, sizeof(buf), "%s 在 %s 上第 %d 个答案不对：得到 %lld，期望 %lld", name, tag,
					(int) i + 1, got[i], want[i]);
			fail(buf);
		}
	}
}

static void expectText(const char* name, const char* tag, const string& got, const string& want) {
	if (got != want) {
		char buf[1024];
		snprintf(buf, sizeof(buf), "%s 在 %s 上输出文本不符\n  得到: %s\n  期望: %s", name, tag,
				escapeText(got, 400).c_str(), escapeText(want, 400).c_str());
		fail(buf);
	}
}

static mt19937 rng(20251211u);

static int rnd(int lo, int hi) {
	if (lo >= hi) {
		return lo;
	}
	return lo + (int) (rng() % (unsigned) (hi - lo + 1));
}

// 带序号的随机排序集合（红黑树），用来给普通有序表做标准答案
struct FastOrderSet {
	typedef pair<int, int> Node;
	typedef __gnu_pbds::tree<Node, __gnu_pbds::null_type, less<Node>, __gnu_pbds::rb_tree_tag,
			__gnu_pbds::tree_order_statistics_node_update> Tree;
	Tree t;
	map<int, vector<int>> ids;
	int timer = 0;

	void clear() {
		t.clear();
		ids.clear();
		timer = 0;
	}

	int size() const {
		return (int) t.size();
	}

	void add(int x) {
		ids[x].push_back(++timer);
		t.insert(Node(x, timer));
	}

	// 删掉任意一个等于 x 的元素
	void removeOne(int x) {
		auto it = ids.find(x);
		if (it == ids.end() || it->second.empty()) {
			return;
		}
		int id = it->second.back();
		it->second.pop_back();
		t.erase(Node(x, id));
	}

	int countLess(int x) const {
		return (int) t.order_of_key(Node(x, INT_MIN));
	}

	int countLessEq(int x) const {
		return (int) t.order_of_key(Node(x, INT_MAX));
	}

	int rankOf(int x) const {
		return countLess(x) + 1;
	}

	int kth(int k) const {
		return t.find_by_order((size_t) (k - 1))->first;
	}

	int preOf(int x) const {
		int c = countLess(x);
		return c == 0 ? INT_MIN : t.find_by_order((size_t) (c - 1))->first;
	}

	int postOf(int x) const {
		int c = countLessEq(x);
		return c == size() ? INT_MAX : t.find_by_order((size_t) c)->first;
	}
};

// ---------------------------- 1. 可持久化/普通有序表（Code01、Code02） ----------------------------

struct OrderCase {
	string input;
	vector<long long> expected;
};

// 按 P3369 的输入格式造数据：第一行 n，之后 n 行 op x
//
// distinct = true 时只插入互不相同的数（每个值在树里最多一份），这是
// Code02（不压缩词频的 FHQ-Treap）能支持的契约：它 add 不查重、remove 会把
// 等于 num 的节点全部删掉，遇到重复值就和 P3369 的「删一个」语义对不上；
// 而删除一个不存在的数时，它用 merge(left[0], right[0]) 找 m，会自环。
// 所以重复值、删不存在的数这两类数据只喂 Code01（带词频压缩，find 查不到就跳过）。
static OrderCase genOrderCase(int n, int range, bool distinct) {
	OrderCase c;
	FastOrderSet ref;
	ostringstream in;
	vector<string> lines;
	const int cap = 2 * range + 1; // distinct 模式下的可选值总数
	for (int i = 0; i < n; i++) {
		int op;
		if (ref.size() == 0) {
			op = 1;
		} else {
			int r = rnd(0, 99);
			if (r < 40) {
				op = 1;
			} else if (r < 60) {
				op = 2;
			} else if (r < 75) {
				op = 3;
			} else if (r < 88) {
				op = 4;
			} else if (r < 94) {
				op = 5;
			} else {
				op = 6;
			}
		}
		if (distinct && op == 1 && ref.size() >= cap) {
			op = 3; // 可选值已经用光（只会发生在 range 极小的参数下），改成查询
		}
		int x;
		if (op == 2) {
			x = ref.kth(rnd(1, ref.size()));
		} else if (op == 4) {
			x = rnd(1, ref.size());
		} else if (distinct && op == 1) {
			do {
				x = rnd(-range, range);
			} while (ref.countLessEq(x) > ref.countLess(x)); // 抽一个树里还没有的值
		} else {
			x = rnd(-range, range);
		}
		if (op == 1) {
			ref.add(x);
		} else if (op == 2) {
			ref.removeOne(x);
		} else if (op == 3) {
			c.expected.push_back(ref.rankOf(x));
		} else if (op == 4) {
			c.expected.push_back(ref.kth(x));
		} else if (op == 5) {
			c.expected.push_back(ref.preOf(x));
		} else {
			c.expected.push_back(ref.postOf(x));
		}
		ostringstream one;
		one << op << " " << x;
		lines.push_back(one.str());
	}
	in << n << "\n";
	for (size_t i = 0; i < lines.size(); i++) {
		in << lines[i] << "\n";
	}
	c.input = in.str();
	return c;
}

static void testOrderSet() {
	const char* names[4] = {"Code01_FHQTreapWithCount1", "Code01_FHQTreapWithCount2",
			"Code02_FHQTreapWithoutCount1", "Code02_FHQTreapWithoutCount2"};
	function<void()> run[4];
	run[0] = []() {
		Code01_FHQTreapWithCount1::init();
		Code01_FHQTreapWithCount1::solve();
	};
	run[1] = []() {
		Code01_FHQTreapWithCount2::init();
		Code01_FHQTreapWithCount2::solve();
	};
	run[2] = []() {
		Code02_FHQTreapWithoutCount1::init();
		Code02_FHQTreapWithoutCount1::solve();
	};
	run[3] = []() {
		Code02_FHQTreapWithoutCount2::init();
		Code02_FHQTreapWithoutCount2::solve();
	};

	// 手算样例：洛谷 P3369 的原题样例
	const string sample = string("10\n") + "1 106465\n4 1\n1 317721\n1 460929\n1 644985\n"
			+ "1 84185\n1 89851\n6 81968\n1 492737\n5 493598\n";
	vector<long long> sampleAns;
	sampleAns.push_back(106465);
	sampleAns.push_back(84185);
	sampleAns.push_back(492737);

	// 边界：只有一个操作、没有输出
	const string onlyAdd = "1\n1 5\n";
	// 边界：重复元素的排名 / 第 k 名 / 删除一个之后
	const string dup = string("7\n") + "1 5\n1 5\n1 5\n3 5\n4 2\n2 5\n3 5\n";
	vector<long long> dupAns;
	dupAns.push_back(1);
	dupAns.push_back(5);
	dupAns.push_back(1);
	// 边界：前驱 / 后继不存在时返回 INT_MIN / INT_MAX
	const string noPre = string("5\n") + "1 100\n5 100\n6 100\n3 -1000000000\n4 1\n";
	vector<long long> noPreAns;
	noPreAns.push_back(INT_MIN);
	noPreAns.push_back(INT_MAX);
	noPreAns.push_back(1);
	noPreAns.push_back(100);
	// 边界：全等值，反复删除同一个数
	const string allSame = string("9\n") + "1 7\n1 7\n1 7\n1 7\n3 7\n4 4\n2 7\n4 3\n5 7\n";
	vector<long long> allSameAns;
	allSameAns.push_back(1);
	allSameAns.push_back(7);
	allSameAns.push_back(7);
	allSameAns.push_back(INT_MIN);

	for (int k = 0; k < 4; k++) {
		expectNumbers(names[k], "P3369 原题样例", toNumbers(runStdio(run[k], sample)), sampleAns);
		expectNumbers(names[k], "只有插入", toNumbers(runStdio(run[k], onlyAdd)), vector<long long>());
		expectNumbers(names[k], "前驱后继不存在", toNumbers(runStdio(run[k], noPre)), noPreAns);
		if (k < 2) {
			// 重复值：只有带词频压缩的 Code01 才能正确处理「加两次删一次」
			expectNumbers(names[k], "重复元素", toNumbers(runStdio(run[k], dup)), dupAns);
			expectNumbers(names[k], "全等值", toNumbers(runStdio(run[k], allSame)), allSameAns);
		}
	}

	// 随机对拍：小规模 200 组
	// Code01 用带重复值的数据；Code02 不压缩词频，只能用互不相同的值（见 genOrderCase 注释）
	for (int t = 0; t < 200; t++) {
		OrderCase cDup = genOrderCase(120, 40, false);
		OrderCase cSet = genOrderCase(120, 4000, true);
		char tag[64];
		snprintf(tag, sizeof(tag), "随机小规模第 %d 组", t + 1);
		for (int k = 0; k < 4; k++) {
			const OrderCase& c = k < 2 ? cDup : cSet;
			expectNumbers(names[k], tag, toNumbers(runStdio(run[k], c.input)), c.expected);
		}
	}

	// 删除一个不存在的数：Code01 的 remove 会先 find，查不到直接跳过，树不受影响；
	// Code02 的原版 remove 没有这个判断（原题保证删除的数一定存在），会把自己的树搞成自环，不测。
	for (int k = 0; k < 2; k++) {
		FastOrderSet ref;
		ostringstream in;
		vector<long long> want;
		int n = 60;
		in << n << "\n";
		for (int i = 0; i < n; i++) {
			if (i % 3 == 0) {
				int x = rnd(-20, 20);
				ref.add(x);
				in << "1 " << x << "\n";
			} else if (i % 3 == 1) {
				int x = rnd(-40, 40);
				ref.removeOne(x);
				in << "2 " << x << "\n";
			} else {
				int x = rnd(-20, 20);
				in << "3 " << x << "\n";
				want.push_back(ref.rankOf(x));
			}
		}
		expectNumbers(names[k], "删除不存在的数", toNumbers(runStdio(run[k], in.str())), want);
	}

	// 最大规模：n = 100000（MAXN = 100001）。值域取 1e9 且强制互不相同，四个版本都能跑。
	OrderCase big = genOrderCase(100000, 1000000000, true);
	for (int k = 0; k < 4; k++) {
		expectNumbers(names[k], "最大规模 n=100000", toNumbers(runStdio(run[k], big.input)),
				big.expected);
	}
	printf("[pass] 有序表 Code01/Code02：样例+边界+随机 200 组+最大规模\n");
}

// ---------------------------- 2. 文本编辑器（Code03 的三个版本） ----------------------------

struct TextCase {
	string input;
	string expected;
};

struct TextRef {
	string t;
	int pos = 0;
};

static TextCase genTextCase(int n, int textCap) {
	TextCase c;
	TextRef ref;
	ostringstream in;
	ostringstream out;
	vector<string> lines;
	for (int i = 0; i < n; i++) {
		int choice = rnd(0, 99);
		if (ref.t.empty()) {
			choice = 0;
		}
		if (choice < 25 && (int) ref.t.size() < textCap) {
			int len = rnd(1, 4);
			string s;
			for (int j = 0; j < len; j++) {
				s += (char) ('a' + rnd(0, 25));
			}
			ostringstream one;
			one << "Insert " << len << "\n" << s;
			lines.push_back(one.str());
			ref.t.insert(ref.pos, s);
			// P4008 规定 Insert 之后光标位置不变
		} else if (choice < 45) {
			ostringstream one;
			one << "Move " << rnd(0, (int) ref.t.size());
			lines.push_back(one.str());
			ref.pos = atoi(one.str().c_str() + 5);
		} else if (choice < 65 && ref.pos < (int) ref.t.size()) {
			int len = rnd(1, min(4, (int) ref.t.size() - ref.pos));
			ostringstream one;
			one << "Delete " << len;
			lines.push_back(one.str());
			ref.t.erase(ref.pos, len);
		} else if (choice < 85 && ref.pos < (int) ref.t.size()) {
			int len = rnd(1, min(6, (int) ref.t.size() - ref.pos));
			ostringstream one;
			one << "Get " << len;
			lines.push_back(one.str());
			out << ref.t.substr(ref.pos, len) << "\n";
		} else if (ref.pos > 0) {
			lines.push_back("Prev");
			ref.pos--;
		} else {
			// pos 已经到头/到顶时不能 Prev/Next，改成 Move 保持合法
			int np = rnd(0, (int) ref.t.size());
			ostringstream one;
			one << "Move " << np;
			lines.push_back(one.str());
			ref.pos = np;
		}
	}
	in << n << "\n";
	for (size_t i = 0; i < lines.size(); i++) {
		in << lines[i] << "\n";
	}
	c.input = in.str();
	c.expected = out.str();
	return c;
}

// Code03_TextEditor2 依赖 cin 和 getchar 同源，必须最先跑（此时还没人关掉 stdio 同步）
static void testTextEditor2(const vector<TextCase>& cases) {
	for (size_t t = 0; t < cases.size(); t++) {
		char tag[64];
		snprintf(tag, sizeof(tag), "TextEditor 第 %d 组", (int) t + 1);
		string got = runStdio([]() {
			Code03_TextEditor2::init();
			Code03_TextEditor2::solve();
		}, cases[t].input);
		expectText("Code03_TextEditor2", tag, got, cases[t].expected);
	}
	printf("[pass] Code03_TextEditor2：%d 组文本编辑器用例\n", (int) cases.size());
}

static void testTextEditor13(const vector<TextCase>& cases) {
	for (size_t t = 0; t < cases.size(); t++) {
		char tag[64];
		snprintf(tag, sizeof(tag), "TextEditor 第 %d 组", (int) t + 1);
		string got1 = runFile([](FILE* in, FILE* out) {
			Code03_TextEditor1::init();
			Code03_TextEditor1::solve(in, out);
		}, cases[t].input);
		expectText("Code03_TextEditor1", tag, got1, cases[t].expected);
		string got3 = runFile([](FILE* in, FILE* out) {
			Code03_TextEditor3::init();
			Code03_TextEditor3::solve(in, out);
		}, cases[t].input);
		expectText("Code03_TextEditor3", tag, got3, cases[t].expected);
	}
	printf("[pass] Code03_TextEditor1/3：%d 组文本编辑器用例\n", (int) cases.size());
}

static void testTextEditor() {
	// 手算样例（原题样例带空格，这里换成不带空格的等价序列，三个版本都按
	// 「只跳过控制字符、空格算正文」处理，输入里出现空格也能对，但为了三版一致统一不给空格）
	TextCase hand;
	hand.input = string("8\n") + "Insert 5\nabcde\nMove 2\nGet 3\nPrev\nGet 1\nDelete 2\n"
			+ "Insert 2\nxy\nGet 3\n";
	// P4008 规定 Insert 之后光标位置不变：abcde 插在 pos=0，pos 仍是 0；Move 2 → pos=2
	// Get 3 → cde；Prev → pos=1，Get 1 → b；Delete 2 删掉 bc → ade，pos=1
	// Insert 2 的 xy 插在 pos=1 → axyde，pos 仍是 1；Get 3 → xyd
	hand.expected = string("cde\nb\nxyd\n");
	vector<TextCase> cases;
	cases.push_back(hand);

	TextCase empty;
	empty.input = "0\n";
	empty.expected = "";
	cases.push_back(empty);

	TextCase single;
	single.input = string("2\n") + "Insert 1\nz\nGet 1\n";
	single.expected = string("z\n");
	cases.push_back(single);

	// 随机 120 组
	for (int t = 0; t < 120; t++) {
		cases.push_back(genTextCase(40, 60));
	}

	// 大规模：60000 条命令，正文长度控制在 400 以内
	cases.push_back(genTextCase(60000, 400));

	// 先跑依赖 stdio 同步的 Code03_TextEditor2
	testTextEditor2(cases);
	testTextEditor13(cases);
}

// ---------------------------- 3. 文艺平衡树（Code04） ----------------------------

struct LitCase {
	string input;
	vector<long long> expected;
};

static LitCase genLitCase(int n, int k, int maxLen) {
	LitCase c;
	vector<int> a;
	for (int i = 1; i <= n; i++) {
		a.push_back(i);
	}
	ostringstream in;
	in << n << " " << k << "\n";
	for (int i = 0; i < k; i++) {
		int len = rnd(1, maxLen);
		int l = rnd(1, max(1, n - len + 1));
		int r = min(n, l + len - 1);
		if (r < l) {
			r = l;
		}
		in << l << " " << r << "\n";
		reverse(a.begin() + (l - 1), a.begin() + r);
	}
	for (int i = 0; i < n; i++) {
		c.expected.push_back(a[i]);
	}
	c.input = in.str();
	return c;
}

static void testLiteraryTree() {
	const char* names[2] = {"Code04_LiteraryTree1", "Code04_LiteraryTree2"};
	function<void()> run[2];
	run[0] = []() {
		Code04_LiteraryTree1::init();
		Code04_LiteraryTree1::solve();
	};
	run[1] = []() {
		Code04_LiteraryTree2::init();
		Code04_LiteraryTree2::solve();
	};

	// 手算：n=3，整体翻转一次 → 3 2 1
	LitCase hand;
	hand.input = "3 1\n1 3\n";
	hand.expected.push_back(3);
	hand.expected.push_back(2);
	hand.expected.push_back(1);

	// 手算：n=4，[1,2] 翻 → 2 1 3 4；再 [1,3] 翻 → 3 1 2 4
	LitCase hand2;
	hand2.input = "4 2\n1 2\n1 3\n";
	hand2.expected.push_back(3);
	hand2.expected.push_back(1);
	hand2.expected.push_back(2);
	hand2.expected.push_back(4);

	// 边界：n=1，区间只有一个数
	LitCase one;
	one.input = "1 2\n1 1\n1 1\n";
	one.expected.push_back(1);

	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "手算 n=3", toNumbers(runStdio(run[k], hand.input)), hand.expected);
		expectNumbers(names[k], "手算 n=4", toNumbers(runStdio(run[k], hand2.input)), hand2.expected);
		expectNumbers(names[k], "边界 n=1", toNumbers(runStdio(run[k], one.input)), one.expected);
	}

	for (int t = 0; t < 200; t++) {
		LitCase c = genLitCase(rnd(1, 12), rnd(1, 8), 12);
		char tag[64];
		snprintf(tag, sizeof(tag), "随机第 %d 组", t + 1);
		for (int k = 0; k < 2; k++) {
			expectNumbers(names[k], tag, toNumbers(runStdio(run[k], c.input)), c.expected);
		}
	}

	// 大规模：n=100000，先做 50000 次短区间翻转，再做 3 次整段翻转
	{
		vector<int> a;
		ostringstream in;
		int n = 100000;
		int k = 50003;
		for (int i = 1; i <= n; i++) {
			a.push_back(i);
		}
		in << n << " " << k << "\n";
		for (int i = 0; i < 50000; i++) {
			int len = rnd(1, 50);
			int l = rnd(1, n - len + 1);
			int r = l + len - 1;
			in << l << " " << r << "\n";
			reverse(a.begin() + (l - 1), a.begin() + r);
		}
		for (int i = 0; i < 3; i++) {
			in << 1 << " " << n << "\n";
			reverse(a.begin(), a.end());
		}
		vector<long long> want(a.begin(), a.end());
		for (int kk = 0; kk < 2; kk++) {
			expectNumbers(names[kk], "最大规模 n=100000", toNumbers(runStdio(run[kk], in.str())),
					want);
		}
	}
	printf("[pass] 文艺平衡树 Code04：手算+边界+随机 200 组+最大规模\n");
}

// ---------------------------- 4. 可持久化平衡树（Code05） ----------------------------

struct P05Case {
	string input;
	vector<long long> expected;
};

static P05Case gen05Case(int n, int range, bool branch) {
	P05Case c;
	ostringstream in;
	in << n << "\n";
	vector<multiset<int>> ver;
	if (branch) {
		ver.resize(n + 1);
	}
	multiset<int> cur;
	for (int i = 1; i <= n; i++) {
		int v = branch ? rnd(0, i - 1) : i - 1;
		if (branch) {
			ver[i] = ver[v];
		}
		multiset<int>& s = branch ? ver[i] : cur;
		int op;
		if (s.empty()) {
			op = 1;
		} else {
			int r = rnd(0, 99);
			if (r < 35) {
				op = 1;
			} else if (r < 55) {
				op = 2;
			} else if (r < 70) {
				op = 3;
			} else if (r < 85) {
				op = 4;
			} else if (r < 93) {
				op = 5;
			} else {
				op = 6;
			}
		}
		int x;
		if (op == 2) {
			int k = rnd(1, (int) s.size());
			auto it = s.begin();
			advance(it, k - 1);
			x = *it;
		} else if (op == 4) {
			x = rnd(1, (int) s.size());
		} else {
			x = rnd(-range, range);
		}
		if (op == 1) {
			s.insert(x);
		} else if (op == 2) {
			auto it = s.find(x);
			if (it != s.end()) {
				s.erase(it);
			}
		} else if (op == 3) {
			c.expected.push_back((long long) distance(s.begin(), s.lower_bound(x)) + 1);
		} else if (op == 4) {
			auto it = s.begin();
			advance(it, x - 1);
			c.expected.push_back(*it);
		} else if (op == 5) {
			auto it = s.lower_bound(x);
			c.expected.push_back(it == s.begin() ? INT_MIN + 1 : *prev(it));
		} else {
			auto it = s.upper_bound(x);
			c.expected.push_back(it == s.end() ? INT_MAX : *it);
		}
		in << v << " " << op << " " << x << "\n";
	}
	c.input = in.str();
	return c;
}

static void testPersistentFHQ() {
	const char* names[2] = {"Code05_PersistentFHQTreap1", "Code05_PersistentFHQTreap2"};
	function<string(const string&)> run[2];
	run[0] = [](const string& input) {
		return runFile([](FILE* in, FILE* out) {
			Code05_PersistentFHQTreap1::init();
			Code05_PersistentFHQTreap1::solve(in, out);
		}, input);
	};
	run[1] = [](const string& input) {
		return runStdio([]() {
			Code05_PersistentFHQTreap2::init();
			Code05_PersistentFHQTreap2::solve();
		}, input);
	};

	// 手算：版本链 0→1→2，分支版本，前驱/后继不存在时返回 -2^31+1 / +2^31-1
	P05Case hand;
	hand.input = string("8\n") + "0 1 5\n" + "0 1 3\n" + "1 1 1\n" + "2 3 1\n" + "3 6 1\n"
			+ "2 5 3\n" + "1 1 5\n" + "4 1 5\n";
	// 1) v0{ } 插入 5            → v1{5}
	// 2) v0{ } 插入 3            → v2{3}
	// 3) v1{5} 插入 1            → v3{1,5}
	// 4) v2{3} 查 1 的排名       → 1
	// 5) v3{1,5} 查 1 的后继     → 5
	// 6) v2{3} 查 3 的前驱       → 不存在 → INT_MIN+1
	// 7) v1{5} 插入 5            → v7{5,5}
	// 8) v4{3} 插入 5            → v8{3,5}
	hand.expected.push_back(1);
	hand.expected.push_back(5);
	hand.expected.push_back(INT_MIN + 1);

	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "手算版本链", toNumbers(run[k](hand.input)), hand.expected);
	}

	// 边界：n=1，只查询空树
	P05Case one;
	one.input = "1\n0 3 7\n";
	one.expected.push_back(1);
	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "空树查询", toNumbers(run[k](one.input)), one.expected);
	}

	// 随机分支对拍 60 组
	for (int t = 0; t < 60; t++) {
		P05Case c = gen05Case(80, 15, true);
		char tag[64];
		snprintf(tag, sizeof(tag), "随机分支第 %d 组", t + 1);
		for (int k = 0; k < 2; k++) {
			expectNumbers(names[k], tag, toNumbers(run[k](c.input)), c.expected);
		}
	}

	// 最大规模：n=100000，版本链线性推进
	P05Case big = gen05Case(100000, 1000000000, false);
	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "最大规模 n=100000", toNumbers(run[k](big.input)), big.expected);
	}
	printf("[pass] 可持久化平衡树 Code05：手算+边界+随机 60 组+最大规模\n");
}

// ---------------------------- 5. 可持久化文艺平衡树（Code06） ----------------------------

struct P06Case {
	string input;
	vector<long long> expected;
};

static P06Case gen06Case(int n, bool branch, int sizeCap, int valueRange) {
	P06Case c;
	ostringstream in;
	in << n << "\n";
	vector<vector<int>> ver;
	if (branch) {
		ver.resize(n + 1);
	}
	vector<int> cur;
	long long lastAns = 0;
	for (int i = 1; i <= n; i++) {
		int v = branch ? rnd(0, i - 1) : i - 1;
		if (branch) {
			ver[i] = ver[v];
		}
		vector<int>& s = branch ? ver[i] : cur;
		int op;
		if (s.empty()) {
			op = 1;
		} else {
			int r = rnd(0, 99);
			if (r < 35) {
				op = 1;
			} else if (r < 60) {
				op = 2;
			} else if (r < 80) {
				op = 3;
			} else {
				op = 4;
			}
			if (op == 1 && (int) s.size() >= sizeCap) {
				op = 2;
			}
		}
		int x = 0;
		int y = 0;
		if (op == 1) {
			x = rnd(0, (int) s.size());
			y = rnd(-valueRange, valueRange);
		} else if (op == 2) {
			x = rnd(1, (int) s.size());
		} else {
			x = rnd(1, (int) s.size());
			y = rnd(x, (int) s.size());
		}
		if (op == 1) {
			s.insert(s.begin() + x, y);
		} else if (op == 2) {
			s.erase(s.begin() + (x - 1));
		} else if (op == 3) {
			reverse(s.begin() + (x - 1), s.begin() + y);
		} else {
			long long sum = 0;
			for (int j = x - 1; j < y; j++) {
				sum += s[j];
			}
			lastAns = sum;
			c.expected.push_back(sum);
		}
		in << v << " " << op << " " << (long long) (x ^ lastAns);
		if (op != 2) {
			in << " " << (long long) (y ^ lastAns);
		}
		in << "\n";
	}
	c.input = in.str();
	return c;
}

static void testPersistentLiterary() {
	const char* names[2] = {"Code06_PersistentLiteraryTree1", "Code06_PersistentLiteraryTree2"};
	function<string(const string&)> run[2];
	run[0] = [](const string& input) {
		return runFile([](FILE* in, FILE* out) {
			Code06_PersistentLiteraryTree1::init();
			Code06_PersistentLiteraryTree1::solve(in, out);
		}, input);
	};
	run[1] = [](const string& input) {
		return runStdio([]() {
			Code06_PersistentLiteraryTree2::init();
			Code06_PersistentLiteraryTree2::solve();
		}, input);
	};

	// 手算：lastAns 一直是 0 的三步
	P06Case hand;
	hand.input = string("3\n") + "0 1 0 7\n" + "1 1 1 8\n" + "2 4 1 2\n";
	hand.expected.push_back(15);
	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "手算", toNumbers(run[k](hand.input)), hand.expected);
	}

	// 边界：只插一个数再查询
	P06Case one;
	one.input = string("2\n") + "0 1 0 -1000000\n" + "1 4 1 1\n";
	one.expected.push_back(-1000000);
	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "单个元素", toNumbers(run[k](one.input)), one.expected);
	}

	// 随机分支对拍 50 组
	for (int t = 0; t < 50; t++) {
		P06Case c = gen06Case(40, true, 40, 100);
		char tag[64];
		snprintf(tag, sizeof(tag), "随机分支第 %d 组", t + 1);
		for (int k = 0; k < 2; k++) {
			expectNumbers(names[k], tag, toNumbers(run[k](c.input)), c.expected);
		}
	}

	// 最大规模：n=60000，版本链线性推进，序列长度控制在 300 以内
	P06Case big = gen06Case(60000, false, 300, 1000);
	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "最大规模 n=60000", toNumbers(run[k](big.input)), big.expected);
	}
	printf("[pass] 可持久化文艺平衡树 Code06：手算+边界+随机 50 组+最大规模\n");
}

// ---------------------------- 6. FollowUp（P6136 加强版） ----------------------------

struct FUCase {
	string input;
	long long expected;
};

static FUCase genFUCase(int n, int m, int range) {
	FUCase c;
	FastOrderSet ref;
	ostringstream in;
	in << n << " " << m << "\n";
	for (int i = 0; i < n; i++) {
		int x = rnd(-range, range);
		in << x << " ";
		ref.add(x);
	}
	in << "\n";
	int lastAns = 0;
	int ans = 0;
	for (int i = 0; i < m; i++) {
		int op;
		if (ref.size() == 0) {
			op = 1;
		} else {
			int r = rnd(0, 99);
			if (r < 35) {
				op = 1;
			} else if (r < 55) {
				op = 2;
			} else if (r < 70) {
				op = 3;
			} else if (r < 85) {
				op = 4;
			} else if (r < 93) {
				op = 5;
			} else {
				op = 6;
			}
		}
		int x;
		if (op == 2) {
			x = ref.kth(rnd(1, ref.size()));
		} else if (op == 4) {
			x = rnd(1, ref.size());
		} else {
			x = rnd(-range, range);
		}
		in << op << " " << (int) (x ^ lastAns) << "\n";
		if (op == 1) {
			ref.add(x);
		} else if (op == 2) {
			ref.removeOne(x);
		} else if (op == 3) {
			lastAns = ref.rankOf(x);
			ans ^= lastAns;
		} else if (op == 4) {
			lastAns = ref.kth(x);
			ans ^= lastAns;
		} else if (op == 5) {
			lastAns = ref.preOf(x);
			ans ^= lastAns;
		} else {
			lastAns = ref.postOf(x);
			ans ^= lastAns;
		}
	}
	c.input = in.str();
	c.expected = ans;
	return c;
}

static void testFollowUp() {
	const char* names[2] = {"FollowUp1", "FollowUp2"};
	function<string(const string&)> run[2];
	run[0] = [](const string& input) {
		return runFile([](FILE* in, FILE* out) {
			FollowUp1::init();
			FollowUp1::solve(in, out);
		}, input);
	};
	run[1] = [](const string& input) {
		return runStdio([]() {
			FollowUp2::init();
			FollowUp2::solve();
		}, input);
	};

	// 手算：初始 {1,2,3}，查 2 的排名 → 2，异或和 = 2
	FUCase hand;
	hand.input = string("3 1\n") + "1 2 3\n" + "3 2\n";
	hand.expected = 2;

	// 边界：只有一个数，查它自己的排名 → 1
	FUCase one;
	one.input = string("1 1\n") + "-5\n" + "3 -5\n";
	one.expected = 1;

	// 边界：前驱/后继不存在，答案是 INT_MIN/INT_MAX 参与异或
	FUCase extreme;
	extreme.input = string("1 2\n") + "0\n" + "5 0\n" + "6 0\n";
	extreme.expected = (long long) (int) (INT_MIN ^ INT_MAX);

	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "手算", toNumbers(run[k](hand.input)), vector<long long>(1, hand.expected));
		expectNumbers(names[k], "单元素", toNumbers(run[k](one.input)), vector<long long>(1, one.expected));
		expectNumbers(names[k], "前驱后继不存在", toNumbers(run[k](extreme.input)),
				vector<long long>(1, extreme.expected));
	}

	// 随机对拍 120 组
	for (int t = 0; t < 120; t++) {
		FUCase c = genFUCase(30, 40, 40);
		char tag[64];
		snprintf(tag, sizeof(tag), "随机第 %d 组", t + 1);
		for (int k = 0; k < 2; k++) {
			expectNumbers(names[k], tag, toNumbers(run[k](c.input)), vector<long long>(1, c.expected));
		}
	}

	// 最大规模：n=100000 个初始数 + m=100000 次操作
	FUCase big = genFUCase(100000, 100000, 1000000);
	for (int k = 0; k < 2; k++) {
		expectNumbers(names[k], "最大规模 n=m=100000", toNumbers(run[k](big.input)),
				vector<long long>(1, big.expected));
	}
	printf("[pass] FollowUp1/2：手算+边界+随机 120 组+最大规模\n");
}

// ---------------------------- main ----------------------------

int main() {
	// 顺序有讲究：TextEditor2 混用 cin 和 getchar，必须在 sync_with_stdio(false) 之前跑
	testTextEditor();
	testOrderSet();
	testLiteraryTree();
	testPersistentFHQ();
	testPersistentLiterary();
	testFollowUp();
	remove(IN_PATH);
	remove(OUT_PATH);
	printf("all pass\n");
	return 0;
}