// ============================================================
// 第 105 集【扩展】字符串哈希原理、代码、题目详解  ·  对拍 + 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
// ============================================================
#define NO_MAIN
#include "Code01_DifferentStrings.cpp"
#include "Code02_NumberOfUniqueString.cpp"
#include "Code03_SubstringHash.cpp"
#include "Code04_RepeatedStringMatch.cpp"
#include "Code05_ConcatenationAllWords.cpp"
#include "Code06_DNA.cpp"

static mt19937_64 rng(20261211ULL);

static int failures = 0;

#define CHECK(cond, msg) do { \
	if (!(cond)) { \
		cout << "FAIL line " << __LINE__ << " : " << msg << '\n'; \
		failures++; \
	} \
} while (0)

static string randStr(int len, const string& alpha) {
	string s;
	s.reserve(len);
	for (int i = 0; i < len; i++) {
		s += alpha[(size_t) (rng() % alpha.size())];
	}
	return s;
}

// ------------------------------------------------------------
// 1. Code01_DifferentStrings：哈希判重 vs set<string> 暴力
// ------------------------------------------------------------
static int bruteDifferentStrings(const vector<string>& v) {
	set<string> st(v.begin(), v.end());
	return (int) st.size();
}

static int solveDifferentStrings(const vector<string>& v) {
	Code01_DifferentStrings::n = (int) v.size();
	for (int i = 0; i < (int) v.size(); i++) {
		Code01_DifferentStrings::nums[i] = Code01_DifferentStrings::value(v[i]);
	}
	return Code01_DifferentStrings::cnt();
}

static void test01() {
	const string alpha = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
	// 小数据随机对拍：长度短，大量重复串
	for (int t = 0; t < 400; t++) {
		int n = 1 + (int) (rng() % 40);
		vector<string> v;
		for (int i = 0; i < n; i++) {
			v.push_back(randStr(1 + (int) (rng() % 8), alpha));
		}
		CHECK(solveDifferentStrings(v) == bruteDifferentStrings(v), "Code01 随机对拍");
	}
	// 特殊形状：全相同 / 只差最后一位
	{
		vector<string> v(50, "abc");
		CHECK(solveDifferentStrings(v) == 1, "Code01 全相同");
		v.clear();
		for (int i = 0; i < 50; i++) {
			string s = "abcdefg";
			s[6] = (char) ('a' + i % 26);
			v.push_back(s);
		}
		CHECK(solveDifferentStrings(v) == bruteDifferentStrings(v), "Code01 只差末位");
	}
	// 最大边界：n = 10000，每个串长 1500（洛谷 P3370 的上限）
	{
		int n = 10000, len = 1500;
		vector<string> v;
		v.reserve(n);
		for (int i = 0; i < n; i++) {
			v.push_back(randStr(len, alpha));
		}
		CHECK(solveDifferentStrings(v) == bruteDifferentStrings(v), "Code01 最大边界");
	}
	cout << "[1] DifferentStrings ok\n";
}

// ------------------------------------------------------------
// 2. Code02_NumberOfUniqueString：哈希去重 vs 直接比字符串
// ------------------------------------------------------------
static int bruteUniqueSubstring(const string& s) {
	set<string> st;
	int n = (int) s.size();
	for (int i = 0; i < n; i++) {
		int cnt[10] = {0};
		for (int j = i; j < n; j++) {
			cnt[s[j] - '0']++;
			int target = -1;
			bool ok = true;
			for (int d = 0; d < 10; d++) {
				if (cnt[d] == 0) continue;
				if (target < 0) {
					target = cnt[d];
				} else if (cnt[d] != target) {
					ok = false;
					break;
				}
			}
			if (ok) {
				st.insert(s.substr(i, j - i + 1));
			}
		}
	}
	return (int) st.size();
}

static void test02() {
	const string digit = "0123456789";
	for (int t = 0; t < 300; t++) {
		string s = randStr(1 + (int) (rng() % 14), digit);
		CHECK(Code02_NumberOfUniqueString::equalDigitFrequency(s) == bruteUniqueSubstring(s),
				"Code02 随机对拍");
	}
	// 边界 1：全同一个数字，长 1000 -> 答案就是 1000（"1","11",...）
	{
		string s(1000, '1');
		CHECK(Code02_NumberOfUniqueString::equalDigitFrequency(s) == 1000, "Code02 全同数字");
	}
	// 边界 2：长 300 的随机数字串，和暴力完全一致
	{
		string s = randStr(300, digit);
		CHECK(Code02_NumberOfUniqueString::equalDigitFrequency(s) == bruteUniqueSubstring(s),
				"Code02 长 300");
	}
	// 边界 3：两两不同频率的串
	{
		string s = "112123123412345";
		CHECK(Code02_NumberOfUniqueString::equalDigitFrequency(s) == bruteUniqueSubstring(s),
				"Code02 递增串");
	}
	cout << "[2] NumberOfUniqueString ok\n";
}

// ------------------------------------------------------------
// 3. Code03_SubstringHash：子串哈希 vs std::string::find
// ------------------------------------------------------------
static void test03() {
	const string alpha = "abc";
	for (int t = 0; t < 500; t++) {
		string hay = randStr(1 + (int) (rng() % 40), alpha);
		string needle = randStr(1 + (int) (rng() % 5), alpha);
		size_t pos = hay.find(needle);
		int expect = pos == string::npos ? -1 : (int) pos;
		CHECK(Code03_SubstringHash::strStr(hay, needle) == expect, "Code03 随机对拍");
	}
	// needle 比 haystack 长
	CHECK(Code03_SubstringHash::strStr("ab", "abc") == -1, "Code03 模式串更长");
	CHECK(Code03_SubstringHash::strStr("abc", "abc") == 0, "Code03 完全相等");
	// 最大边界：n = 100000
	{
		string hay(100000, 'a');
		string needle(100, 'a');
		CHECK(Code03_SubstringHash::strStr(hay, needle) == 0, "Code03 全 a 最大边界");
		CHECK(Code03_SubstringHash::strStr(hay, "b") == -1, "Code03 最大边界不匹配");
		hay[99999] = 'b';
		CHECK(Code03_SubstringHash::strStr(hay, "b") == 99999, "Code03 最大边界末尾命中");
		string nd(100, 'a');
		nd[99] = 'b';
		CHECK(Code03_SubstringHash::strStr(hay, nd) == 99900, "Code03 长模式串末尾命中");
	}
	// 随机大串：与 find 一致
	{
		string hay = randStr(100000, alpha);
		string needle = randStr(30, alpha);
		size_t pos = hay.find(needle);
		int expect = pos == string::npos ? -1 : (int) pos;
		CHECK(Code03_SubstringHash::strStr(hay, needle) == expect, "Code03 随机大串");
	}
	cout << "[3] SubstringHash ok\n";
}

// ------------------------------------------------------------
// 4. Code04_RepeatedStringMatch：最小叠加次数 vs 暴力重复
// ------------------------------------------------------------
static int bruteRepeatedMatch(const string& a, const string& b) {
	string cur;
	int limit = (int) (b.size() / a.size()) + 2;
	for (int cnt = 1; cnt <= limit; cnt++) {
		cur += a;
		if (cur.find(b) != string::npos) {
			return cnt;
		}
	}
	return -1;
}

static void test04() {
	const string alpha = "ab";
	for (int t = 0; t < 500; t++) {
		string a = randStr(1 + (int) (rng() % 4), alpha);
		string b = randStr(1 + (int) (rng() % 10), alpha);
		CHECK(Code04_RepeatedStringMatch::repeatedStringMatch(a, b) == bruteRepeatedMatch(a, b),
				"Code04 随机对拍 a=" + a + " b=" + b);
	}
	CHECK(Code04_RepeatedStringMatch::repeatedStringMatch("abc", "abc") == 1, "Code04 相等");
	// "cabcab" 要落在第 3 份拷贝的尾部，2 份 "abcabc" 里找不到
	CHECK(Code04_RepeatedStringMatch::repeatedStringMatch("abc", "cabcab") == 3, "Code04 跨边界");
	CHECK(Code04_RepeatedStringMatch::repeatedStringMatch("abc", "abcd") == -1, "Code04 不存在");
	CHECK(Code04_RepeatedStringMatch::repeatedStringMatch("a", "aaaaaaaaaa") == 10, "Code04 单字符 10 次");
	// 最大边界：a 长 1，b 长 10000
	{
		string a = "a";
		string b(10000, 'a');
		CHECK(Code04_RepeatedStringMatch::repeatedStringMatch(a, b) == 10000, "Code04 最大边界");
		string c(9999, 'a');
		c += 'b';
		CHECK(Code04_RepeatedStringMatch::repeatedStringMatch(a, c) == -1, "Code04 最大边界不存在");
	}
	// a 长 10000 的情况
	{
		string a = randStr(10000, alpha);
		string b = a + a;
		CHECK(Code04_RepeatedStringMatch::repeatedStringMatch(a, b) == 2, "Code04 大 a 拼两次");
	}
	cout << "[4] RepeatedStringMatch ok\n";
}

// ------------------------------------------------------------
// 5. Code05_ConcatenationAllWords：哈希滑动窗口 vs 逐段计数
// ------------------------------------------------------------
static vector<int> bruteConcatWords(const string& s, const vector<string>& words) {
	vector<int> res;
	if (words.empty()) return res;
	int wl = (int) words[0].size();
	int wn = (int) words.size();
	int all = wl * wn;
	int n = (int) s.size();
	if (n < all) return res;
	map<string, int> need;
	for (const string& w : words) need[w]++;
	for (int i = 0; i + all <= n; i++) {
		map<string, int> cur;
		for (int j = 0; j < wn; j++) {
			cur[s.substr(i + j * wl, wl)]++;
		}
		if (cur == need) res.push_back(i);
	}
	return res;
}

static void test05() {
	const string alpha = "abc";
	for (int t = 0; t < 400; t++) {
		int wl = 1 + (int) (rng() % 3);
		int wn = 1 + (int) (rng() % 3);
		vector<string> words;
		for (int i = 0; i < wn; i++) {
			words.push_back(randStr(wl, alpha));
		}
		string s = randStr(1 + (int) (rng() % 30), alpha);
		vector<int> got = Code05_ConcatenationAllWords::findSubstring(s, words);
		vector<int> want = bruteConcatWords(s, words);
		sort(got.begin(), got.end());
		sort(want.begin(), want.end());
		CHECK(got == want, "Code05 随机对拍 s=" + s);
	}
	// 手算样例：s = "barfoothefoobarman", words = {"foo","bar"}
	{
		vector<string> words = {"foo", "bar"};
		vector<int> got = Code05_ConcatenationAllWords::findSubstring("barfoothefoobarman", words);
		sort(got.begin(), got.end());
		vector<int> want = {0, 9};
		CHECK(got == want, "Code05 样例 1");
	}
	// 重复单词
	{
		string s = "wordgoodgoodgoodbestword";
		vector<string> words = {"word", "good", "best", "good"};
		vector<int> got = Code05_ConcatenationAllWords::findSubstring(s, words);
		vector<int> want = bruteConcatWords(s, words);
		sort(got.begin(), got.end());
		sort(want.begin(), want.end());
		CHECK(got == want, "Code05 重复单词");
	}
	// 最大边界：n = 10000，单词长 2、3 个
	{
		string s = randStr(10000, alpha);
		vector<string> words(3, "");
		for (int i = 0; i < 3; i++) words[i] = randStr(2, alpha);
		vector<int> got = Code05_ConcatenationAllWords::findSubstring(s, words);
		vector<int> want = bruteConcatWords(s, words);
		sort(got.begin(), got.end());
		sort(want.begin(), want.end());
		CHECK(got == want, "Code05 最大边界 10000");
	}
	// 最大边界：每次 1 个字母，全窗口扫描
	{
		string s = randStr(10000, alpha);
		vector<string> words = {"ab", "bc", "ca"};
		vector<int> got = Code05_ConcatenationAllWords::findSubstring(s, words);
		vector<int> want = bruteConcatWords(s, words);
		sort(got.begin(), got.end());
		sort(want.begin(), want.end());
		CHECK(got == want, "Code05 最大边界 10000 二");
	}
	cout << "[5] ConcatenationAllWords ok\n";
}

// ------------------------------------------------------------
// 6. Code06_DNA：二分 + 哈希 vs 逐字符比较
// ------------------------------------------------------------
static int bruteDNA(const string& s, const string& p, int k) {
	int n = (int) s.size();
	int m = (int) p.size();
	if (n < m) return 0;
	int ans = 0;
	for (int i = 0; i + m <= n; i++) {
		int diff = 0;
		for (int j = 0; j < m; j++) {
			if (s[i + j] != p[j]) diff++;
		}
		if (diff <= k) ans++;
	}
	return ans;
}

static void test06() {
	const string alpha = "ACGT";
	for (int t = 0; t < 400; t++) {
		string s = randStr(1 + (int) (rng() % 25), alpha);
		string p = randStr(1 + (int) (rng() % 25), alpha);
		int k = (int) (rng() % 4);
		CHECK(Code06_DNA::compute(s, p, k) == bruteDNA(s, p, k),
				"Code06 随机对拍 s=" + s + " p=" + p);
	}
	// 样例：p 比 s 长
	CHECK(Code06_DNA::compute("ACGT", "ACGTA", 3) == 0, "Code06 p 更长");
	// 完全匹配
	CHECK(Code06_DNA::compute("ACGTACGT", "ACGT", 0) == 2, "Code06 完全匹配");
	// k = 3 时几乎全匹配
	{
		string s = "ACGTACGTACGT";
		string p = "TTTT";
		CHECK(Code06_DNA::compute(s, p, 3) == bruteDNA(s, p, 3), "Code06 k=3");
	}
	// 最大边界 1：n = 100000，m = 100
	{
		string s = randStr(100000, alpha);
		string p = randStr(100, alpha);
		CHECK(Code06_DNA::compute(s, p, 3) == bruteDNA(s, p, 3), "Code06 最大边界 n=1e5");
	}
	// 最大边界 2：n = m = 100000
	{
		string s = randStr(100000, alpha);
		string p = s;
		// 前 3 个位置故意改掉 -> 恰好 k 个不同，应该算 1 个
		p[0] = p[0] == 'A' ? 'C' : 'A';
		p[1] = p[1] == 'A' ? 'C' : 'A';
		p[2] = p[2] == 'A' ? 'C' : 'A';
		CHECK(Code06_DNA::compute(s, p, 3) == 1, "Code06 n=m=1e5 k=3");
		CHECK(Code06_DNA::compute(s, p, 2) == 0, "Code06 n=m=1e5 k=2");
	}
	cout << "[6] DNA ok\n";
}

int main() {
	ios::sync_with_stdio(false);
	cout.tie(nullptr);
	test01();
	test02();
	test03();
	test04();
	test05();
	test06();
	if (failures == 0) {
		cout << "all pass\n";
	} else {
		cout << failures << " test(s) failed\n";
		return 1;
	}
	return 0;
}