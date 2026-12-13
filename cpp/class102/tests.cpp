// ============================================================
// 第 102 集  tests.cpp —— 对拍 + 边界
//   1) Code01_ACAM      : 随机小数据暴力对拍（每串在文章中出现的次数）
//                         最大数据（总串长≈2e5，文章 2e6）用解析解校验
//                         f1(递归) 与 f2(非递归) 交叉验证
//   2) Code02_Counting  : 小 n 暴力枚比对 f1 / f2
//                         1300 位数最大数据 f1 / f2 交叉验证
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_ACAM.cpp"
#include "Code02_Counting.cpp"

#include <random>

typedef long long ll;

static int cntCheck = 0;

static void must(bool cond, const string& what) {
	if (!cond) {
		cout << "FAIL: " << what << '\n';
		exit(1);
	}
}

// ---------------- Code01 工具 ----------------
static void acamReset() {
	memset(Code01_ACAM::tree, 0, sizeof(Code01_ACAM::tree));
	memset(Code01_ACAM::fail, 0, sizeof(Code01_ACAM::fail));
	memset(Code01_ACAM::times, 0, sizeof(Code01_ACAM::times));
	memset(Code01_ACAM::end, 0, sizeof(Code01_ACAM::end));
	memset(Code01_ACAM::head, 0, sizeof(Code01_ACAM::head));
	memset(Code01_ACAM::next, 0, sizeof(Code01_ACAM::next));
	memset(Code01_ACAM::to, 0, sizeof(Code01_ACAM::to));
	memset(Code01_ACAM::visited, 0, sizeof(Code01_ACAM::visited));
	memset(Code01_ACAM::box, 0, sizeof(Code01_ACAM::box));
	Code01_ACAM::cnt = 0;
	Code01_ACAM::edge = 0;
}

// 建机 + 跑文章，返回每个目标串的出现次数（走 f2 非递归汇总）
static vector<int> acamRun(const vector<string>& pats, const string& text) {
	acamReset();
	int n = (int) pats.size();
	for (int i = 1; i <= n; i++) {
		Code01_ACAM::insert(i, pats[i - 1]);
	}
	Code01_ACAM::setFail();
	for (int u = 0, i = 0; i < (int) text.size(); i++) {
		u = Code01_ACAM::tree[u][text[i] - 'a'];
		Code01_ACAM::times[u]++;
	}
	for (int i = 1; i <= Code01_ACAM::cnt; i++) {
		Code01_ACAM::addEdge(Code01_ACAM::fail[i], i);
	}
	Code01_ACAM::f2(0);
	vector<int> res(n);
	for (int i = 1; i <= n; i++) {
		res[i - 1] = Code01_ACAM::times[Code01_ACAM::end[i]];
	}
	return res;
}

// 同一份机器，改用 f1 递归汇总，返回同样的东西
static vector<int> acamRunF1(const vector<string>& pats, const string& text) {
	acamReset();
	int n = (int) pats.size();
	for (int i = 1; i <= n; i++) {
		Code01_ACAM::insert(i, pats[i - 1]);
	}
	Code01_ACAM::setFail();
	for (int u = 0, i = 0; i < (int) text.size(); i++) {
		u = Code01_ACAM::tree[u][text[i] - 'a'];
		Code01_ACAM::times[u]++;
	}
	for (int i = 1; i <= Code01_ACAM::cnt; i++) {
		Code01_ACAM::addEdge(Code01_ACAM::fail[i], i);
	}
	Code01_ACAM::f1(0);
	vector<int> res(n);
	for (int i = 1; i <= n; i++) {
		res[i - 1] = Code01_ACAM::times[Code01_ACAM::end[i]];
	}
	return res;
}

static int bruteCount(const string& text, const string& pat) {
	int c = 0;
	if (pat.empty() || pat.size() > text.size()) return 0;
	for (size_t i = 0; i + pat.size() <= text.size(); i++) {
		if (text.compare(i, pat.size(), pat) == 0) c++;
	}
	return c;
}

static void testACAM() {
	mt19937 rng(102);

	// ---- 1. 随机小数据暴力对拍 ----
	for (int round = 0; round < 400; round++) {
		int alpha = 2 + (int) (rng() % 2); // 字母表大小 2~3
		int n = 1 + (int) (rng() % 8);
		int plen = 1 + (int) (rng() % 5);
		int tlen = 1 + (int) (rng() % 60);
		vector<string> pats(n);
		for (int i = 0; i < n; i++) {
			int len = 1 + (int) (rng() % plen);
			for (int j = 0; j < len; j++) {
				pats[i].push_back((char) ('a' + rng() % alpha));
			}
		}
		string text;
		for (int j = 0; j < tlen; j++) text.push_back((char) ('a' + rng() % alpha));

		vector<int> got = acamRun(pats, text);
		vector<int> gotF1 = acamRunF1(pats, text);
		for (int i = 0; i < n; i++) {
			int want = bruteCount(text, pats[i]);
			must(got[i] == want, "ACAM 随机: pats[" + to_string(i) + "]=" + pats[i] + " text=" + text);
			must(gotF1[i] == want, "ACAM 随机(f1): pats[" + to_string(i) + "]=" + pats[i]);
			cntCheck++;
		}
	}

	// ---- 2. 重复目标串 / 前后缀包含 / 完全不出现 ----
	{
		vector<string> pats = {"a", "aa", "aaa", "ab", "abc", "z", "a"};
		string text = "aaaaabcab";
		vector<int> got = acamRun(pats, text);
		vector<int> gotF1 = acamRunF1(pats, text);
		for (int i = 0; i < (int) pats.size(); i++) {
			int want = bruteCount(text, pats[i]);
			must(got[i] == want, "ACAM 固定例: " + pats[i]);
			must(gotF1[i] == want, "ACAM 固定例(f1): " + pats[i]);
		}
		must(got[0] == got[6], "ACAM: 重复目标串结果应相同");
		cntCheck += 7;
	}
	{
		// 目标串比文章还长
		vector<string> pats = {"abcdefg"};
		must(acamRun(pats, "abc")[0] == 0, "ACAM: 目标串长于文章应为 0");
		cntCheck++;
	}

	// ---- 3. 最大数据：sum|s| ≈ 2e5，文章 2e6，解析解校验 ----
	{
		const int K = 631;             // 1+2+...+631 = 199396 <= 200000
		const int L = 2000000;         // 文章长度上界
		vector<string> pats(K);
		for (int k = 1; k <= K; k++) pats[k - 1].assign(k, 'a');
		string text(L, 'a');

		vector<int> got = acamRun(pats, text);
		must(Code01_ACAM::cnt <= Code01_ACAM::MAXS - 1, "ACAM: 节点数越界");
		// 1+2+...+631 是 199396 个字符，但 "a"*k 互相共享前缀，trie 只有 631 个节点
		must(Code01_ACAM::cnt == K, "ACAM: 链状 trie 节点数应为 631");
		for (int k = 1; k <= K; k++) {
			int want = L - k + 1;      // "a"*k 在 "a"*L 中出现 L-k+1 次
			must(got[k - 1] == want, "ACAM 最大数据: k=" + to_string(k));
		}
		cntCheck += K;
	}
	{
		// 最大数据下的 f1 递归汇总（C++ 栈足够；万一爆栈说明结论有误）
		const int K = 631;
		vector<string> pats(K);
		for (int k = 1; k <= K; k++) pats[k - 1].assign(k, 'a');
		string text(200000, 'a');
		vector<int> got = acamRunF1(pats, text);
		for (int k = 1; k <= K; k++) {
			must(got[k - 1] == 200000 - k + 1, "ACAM f1 大链: k=" + to_string(k));
		}
		cntCheck += K;
	}
	cout << "Code01_ACAM    : " << cntCheck << " checks done\n";
}

// ---------------- Code02 工具 ----------------
static void countingReset() {
	memset(Code02_Counting::tree, 0, sizeof(Code02_Counting::tree));
	memset(Code02_Counting::fail, 0, sizeof(Code02_Counting::fail));
	memset(Code02_Counting::alert, 0, sizeof(Code02_Counting::alert));
	memset(Code02_Counting::queue, 0, sizeof(Code02_Counting::queue));
	Code02_Counting::cnt = 0;
}

// 建机 + 记忆化；which=1 走 f1，which=2 走 f2
static int countingRun(const string& limitStr, const vector<string>& pats, int which) {
	countingReset();
	Code02_Counting::n = (int) limitStr.size();
	for (int i = 0; i < Code02_Counting::n; i++) {
		Code02_Counting::num[i] = limitStr[i];
	}
	for (const string& p : pats) {
		Code02_Counting::insert(p);
	}
	Code02_Counting::setFail();
	Code02_Counting::clear();
	return which == 1 ? Code02_Counting::f1(0, 0, 0, 0) : Code02_Counting::f2(0, 0, 0, 0);
}

static bool isLucky(string x, const vector<string>& pats) {
	for (const string& p : pats) {
		if (x.find(p) != string::npos) return false;
	}
	return true;
}

static int bruteCounting(int limit, const vector<string>& pats) {
	int c = 0;
	for (int x = 1; x <= limit; x++) {
		if (isLucky(to_string(x), pats)) c++;
	}
	return c;
}

static void testCounting() {
	mt19937 rng(3311);
	const int MOD = Code02_Counting::MOD;

	// ---- 1. 随机小 n：暴力逐个枚举对拍 ----
	for (int round = 0; round < 120; round++) {
		int limit = 1 + (int) (rng() % 3000);
		int m = 1 + (int) (rng() % 4);
		vector<string> pats(m);
		for (int i = 0; i < m; i++) {
			int len = 1 + (int) (rng() % 3);
			for (int j = 0; j < len; j++) {
				// 故意允许前导 0，和题面 s 里可以有 "0233" 一致
				pats[i].push_back((char) ('0' + rng() % 10));
			}
		}
		string limStr = to_string(limit);
		int got1 = countingRun(limStr, pats, 1);
		int got2 = countingRun(limStr, pats, 2);
		int want = bruteCounting(limit, pats) % MOD;
		must(got1 == want, "Counting f1: n=" + limStr + " m=" + to_string(m));
		must(got2 == want, "Counting f2: n=" + limStr + " m=" + to_string(m));
		must(got1 == got2, "Counting f1 != f2: n=" + limStr);
		cntCheck += 3;
	}

	// ---- 2. 固定例：s 含前导 0 / 含 "0" / 目标串长于 n ----
	{
		must(countingRun("300", {"22", "333", "0233"}, 1) == bruteCounting(300, {"22", "333", "0233"}),
		     "Counting: 题面例子");
		must(countingRun("1000", {"0"}, 1) == 819, "Counting: s={0}, n=1000 应为 819");
		must(countingRun("5", {"6"}, 1) == 5, "Counting: 目标串比 n 大, 应为 5");
		must(countingRun("9", {"10"}, 1) == 9, "Counting: 两位目标串, n=9 应为 9");
		must(countingRun("1", {"1"}, 1) == 0, "Counting: n=1, s={1} 应为 0");
		cntCheck += 5;
	}

	// ---- 3. 最大数据：1300 位数 + 总串长 2000，f1 / f2 交叉验证 ----
	{
		string limStr;
		limStr.push_back((char) ('1' + rng() % 9));
		for (int i = 1; i < 1300; i++) limStr.push_back((char) ('0' + rng() % 10));
		vector<string> pats;
		int total = 0;
		while (total < 2000) {
			int len = 1 + (int) (rng() % 8);
			if (total + len > 2000) len = 2000 - total;
			string p;
			for (int j = 0; j < len; j++) p.push_back((char) ('0' + rng() % 10));
			pats.push_back(p);
			total += len;
		}
		int got1 = countingRun(limStr, pats, 1);
		int got2 = countingRun(limStr, pats, 2);
		must(got1 == got2, "Counting 最大数据: f1 != f2");
		must(got1 >= 0 && got1 < MOD, "Counting 最大数据: 结果不在 [0, MOD)");
		must(Code02_Counting::cnt <= Code02_Counting::MAXS - 1, "Counting 最大数据: 节点数越界");
		cntCheck += 3;
	}
	{
		// 1300 位全 9，且只禁一个超长串（必然不命中）→ 答案应为 10^1300-1 mod MOD
		string limStr(1300, '9');
		string p(1900, '7'); // 长度 1900 的目标串，n 只有 1300 位，永远不会命中
		p[1290] = '1';
		int got1 = countingRun(limStr, {p}, 1);
		int got2 = countingRun(limStr, {p}, 2);
		ll want = 0;
		for (int i = 0; i < 1300; i++) want = (want * 10 + 9) % MOD;
		must(got1 == (int) want, "Counting: 全 9 且禁用串超长, 应为 10^1300-1 mod MOD");
		must(got2 == (int) want, "Counting: (f2) 全 9 且禁用串超长");
		cntCheck += 2;
	}
	cout << "Code02_Counting: " << cntCheck << " checks done\n";
}

int main() {
	testACAM();
	testCounting();
	cout << "all pass\n";
	return 0;
}
