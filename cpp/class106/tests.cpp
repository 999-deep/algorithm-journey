// ============================================================
// 第 106 集【扩展】哈希函数、哈希表、布隆过滤器、一致性哈希  ·  对拍 + 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
// ============================================================
#define NO_MAIN
#include "HashFunction.cpp"

static int failures = 0;

#define CHECK(cond, msg) do { \
	if (!(cond)) { \
		cout << "FAIL line " << __LINE__ << " : " << msg << '\n'; \
		failures++; \
	} \
} while (0)

// ------------------------------------------------------------
// 0. MD5 标准测试向量（RFC 1321 附录 A.5 + 用 Python hashlib 独立算出的补位边界值）
//    digestHex 必须原样输出 32 位小写十六进制
// ------------------------------------------------------------
static void testMD5Vectors() {
	struct Vec { string input; string expect; };
	vector<Vec> vs = {
		// RFC 1321 官方测试集
		{ "", "d41d8cd98f00b204e9800998ecf8427e" },
		{ "a", "0cc175b9c0f1b6a831c399e269772661" },
		{ "abc", "900150983cd24fb0d6963f7d28e17f72" },
		{ "message digest", "f96b697d7cb7938d525a2f31aaf161d0" },
		{ "abcdefghijklmnopqrstuvwxyz", "c3fcd3d76192e4007dfb496cca67e13b" },
		{ "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789",
		  "d174ab98d277d9f5a5611c2c9f419d9f" },
		{ "12345678901234567890123456789012345678901234567890123456789012345678901234567890",
		  "57edf4a22be3c955ac49da2e2107b67a" },
		// 补位边界：55/56/57 卡在「补 1 再补 0 到 %64==56」前后，63/64/65 卡在整块边界
		{ string(55, 'a'), "ef1772b6dff9a122358552954ad0df65" },
		{ string(56, 'a'), "3b0c8ac703f828b04c6c197006d17218" },
		{ string(57, 'a'), "652b906d60af96844ebd21b674f35e93" },
		{ string(63, 'a'), "b06521f39153d618550606be297466d5" },
		{ string(64, 'a'), "014842d480b571495a4a0363793f7367" },
		{ string(65, 'a'), "c743a45e0d2e6a95cb859adae0248435" },
		{ string(127, 'a'), "020406e1d05cdc2aa287641f7ae2cc39" },
		{ string(128, 'a'), "e510683b3f5ffe4093d021808bc6ff70" },
		{ string(129, 'a'), "b325dc1c6f5e7a2b7cf465b9feab7948" },
		{ string(1000, 'a'), "cabe45dcc9ae5b66ba86600cca6b8ba8" },
		// 多字节 UTF-8：Java 用 getBytes(UTF_8)，C++ 直接吃字节串，两者一致
		{ "左程云", "cfa509dafb35a1bc74443c816fd430bb" },
		{ "\xc3\xa9\xc3\xa9", "0c63a3452c46569a70c4fedbf2a84e86" },  // "éé" 的 UTF-8 字节
		// 任意字节串（不是合法 UTF-8 也行）：70 个 0xE9
		{ string(70, '\xe9'), "d2c6ea6decd921457f3442484b298e89" },
		// 含 0 字节的输入：Java 的 byte[] 与 C++ 的 string 都能存 0
		{ string(100, '\0'), "6d0bb00954ceb7fbee436bb55a8397a9" },
		{ string("ab\0cd", 5), "5d622b3d4d8cc07754fd386e7f29326e" }
	};
	for (const Vec& v : vs) {
		string got = MD5Core::digestHex(v.input);
		CHECK(got == v.expect, "MD5 向量不符，len=" << v.input.size());
	}
}

// Java 的 new BigInteger(1, bytes).toString(16)：去掉前导 0，值为 0 时输出 "0"
static string javaBigIntegerHex(const string& full32) {
	size_t p = 0;
	while (p + 1 < full32.size() && full32[p] == '0') {
		p++;
	}
	return full32.substr(p);
}

// ------------------------------------------------------------
// 1. Hash::hashValue：验证「MD5 + 去前导 0」与 Java BigInteger 行为一致
// ------------------------------------------------------------
static void testHashValue() {
	HashFunction::Hash md5("MD5");
	CHECK(md5.hashValue("abc") == "900150983cd24fb0d6963f7d28e17f72", "hashValue(abc)");
	CHECK(md5.hashValue("") == "d41d8cd98f00b204e9800998ecf8427e", "hashValue(空串)");
	// 原版 7 个演示串里的第 1 个和第 7 个相同，哈希必须相同
	string s1 = "zuochengyunzuochengyunzuochengyun1";
	string s7 = "zuochengyunzuochengyunzuochengyun1";
	CHECK(md5.hashValue(s1) == md5.hashValue(s7), "同串同哈希");
	CHECK(md5.hashValue(s1) == "8478aa9aa72447480926644e3c280706", "hashValue(演示串1)");

	// 去前导 0：string(64,'a') 的 MD5 以 0 开头，hashValue 应该只剩 31 位
	{
		string full = MD5Core::digestHex(string(64, 'a'));
		string expect = javaBigIntegerHex(full);
		CHECK(expect.size() == 31, "构造的样例应恰好少 1 位十六进制");
		CHECK(md5.hashValue(string(64, 'a')) == expect, "hashValue 应去掉前导 0");
		CHECK(md5.hashValue(string(64, 'a'))[0] == '1', "去前导 0 后首位是 1");
	}
	// 把所有 1000 字节以内的边界样本都过一遍「整串 digest -> 去 0」的等价关系
	{
		for (int n = 0; n <= 1000; n += 7) {
			string in((size_t) n, 'x');
			CHECK(md5.hashValue(in) == javaBigIntegerHex(MD5Core::digestHex(in)), "hashValue 去 0 等价");
		}
		for (int n = 0; n <= 200; n++) {
			string in((size_t) n, '\0');
			CHECK(md5.hashValue(in) == javaBigIntegerHex(MD5Core::digestHex(in)), "hashValue 含 0 字节去 0 等价");
		}
	}
	// 算法名不支持：原版会 NPE，移植版返回空串（注释里写明这是刻意的偏差）
	{
		HashFunction::Hash bad("SHA-256");
		CHECK(bad.hashValue("abc").empty(), "不支持的算法返回空串");
	}
}

// ------------------------------------------------------------
// 2. generateStrings：与「k 进制计数器」的独立枚举对拍
// ------------------------------------------------------------
static vector<string> bruteGenerateStrings(const vector<char>& arr, int n) {
	vector<string> ans;
	long long total = 1;
	for (int i = 0; i < n; i++) {
		total *= (long long) arr.size();
	}
	for (long long code = 0; code < total; code++) {
		string s((size_t) n, '\0');
		long long x = code;
		for (int i = n - 1; i >= 0; i--) {
			s[(size_t) i] = arr[(size_t) (x % (long long) arr.size())];
			x /= (long long) arr.size();
		}
		ans.push_back(s);
	}
	return ans;
}

static bool sameStringSet(vector<string> a, vector<string> b) {
	sort(a.begin(), a.end());
	sort(b.begin(), b.end());
	return a == b;
}

static void testGenerateStrings() {
	vector<vector<char>> alphabets = {
		{ 'a' },
		{ 'a', 'b' },
		{ 'a', 'b', 'c' },
		{ '0', '1', '2', '3' },
		{ 'a', 'b', 'c', 'd', 'e' }
	};
	for (const vector<char>& arr : alphabets) {
		for (int n = 0; n <= 5; n++) {
			vector<string> got = HashFunction::generateStrings(arr, n);
			vector<string> want = bruteGenerateStrings(arr, n);
			CHECK(got.size() == want.size(), "generateStrings 数量不符 n=" << n);
			CHECK(sameStringSet(got, want), "generateStrings 集合不符 n=" << n);
			// 每个串长度必须是 n、字符必须来自 arr
			for (const string& s : got) {
				CHECK((int) s.size() == n, "generateStrings 长度不符");
				for (char c : s) {
					CHECK(find(arr.begin(), arr.end(), c) != arr.end(), "generateStrings 出现非法字符");
				}
			}
		}
	}
	// 边界：n = 20、字母表 {'a','b'}，2^20 个串，全部互不相同
	{
		vector<char> arr = { 'a', 'b' };
		int n = 20;
		vector<string> strs = HashFunction::generateStrings(arr, n);
		CHECK(strs.size() == (1u << 20), "2^20 个串");
		// 用二进制编码做去重（比 set<string> 省内存）：a->0, b->1
		vector<bool> seen(1u << 20, false);
		bool allLen = true, allChar = true, dup = false;
		for (const string& s : strs) {
			if ((int) s.size() != n) {
				allLen = false;
				continue;
			}
			unsigned code = 0;
			for (char c : s) {
				if (c != 'a' && c != 'b') {
					allChar = false;
				}
				code = (code << 1) | (c == 'b' ? 1u : 0u);
			}
			if (seen[code]) {
				dup = true;
			}
			seen[code] = true;
		}
		CHECK(allLen, "边界：长度都为 20");
		CHECK(allChar, "边界：字符都来自 {a,b}");
		CHECK(!dup, "边界：2^20 个串互不相同");
		// 顺便验证 MD5 后也没有碰撞，并检查 %13 的分布（这是 main 里印出来的东西）
		unordered_set<string> hs;
		hs.reserve(strs.size() * 2);
		for (const string& s : strs) {
			hs.insert(MD5Core::digestHex(s));
		}
		CHECK(hs.size() == strs.size(), "边界：2^20 个哈希值无碰撞");
		vector<int> cnt(13, 0);
		for (const string& h : hs) {
			int r = 0;
			for (char c : h) {
				int d = (c <= '9') ? (c - '0') : (c - 'a' + 10);
				r = (r * 16 + d) % 13;
			}
			cnt[(size_t) r]++;
		}
		int sum = 0;
		for (int x : cnt) {
			sum += x;
			// 理论均值 1048576/13 ≈ 80659.7，标准差 ≈ 272，±2000 已是 7σ 以外
			CHECK(abs(x - 80660) < 2000, "余数分布偏差过大: " << x);
		}
		CHECK(sum == (int) hs.size(), "余数计数之和 == 哈希值个数");
	}
}

// ------------------------------------------------------------
// 3. 十六进制串取模：与 __int128 / 分段取模两种独立算法交叉验证
// ------------------------------------------------------------
static int modHexByBlock(const string& hex) {
	// 32 位十六进制刚好装进 128 位，直接整块转成数值再取模
	unsigned __int128 v = 0;
	for (char c : hex) {
		int d = (c <= '9') ? (c - '0') : (c - 'a' + 10);
		v = v * 16 + (unsigned) d;
	}
	return (int) (v % 13);
}

static void testModHex() {
	// 演示串的完整哈希值（32 位，一定装得下 128 位）
	vector<string> samples = {
		"8478aa9aa72447480926644e3c280706",
		"9af74b837deb3003983cecf0be1c3646",
		"9d81566b704473c9d9386408d0f9b509",
		"c9f60f3da96e524afbb579e0cf0e7d83",
		"f4d6fa5996b318a106dccf5ae11be521",
		"6e35cf75fb713aa5e7ae7cf273a54bed"
	};
	for (const string& h : samples) {
		CHECK(modHexByBlock(h) == [&] {
			int r = 0;
			for (char c : h) {
				int d = (c <= '9') ? (c - '0') : (c - 'a' + 10);
				r = (r * 16 + d) % 13;
			}
			return r;
		}(), "取模两种写法应一致");
	}
	// 全 0 / 全 f 的极端串
	CHECK(modHexByBlock(string(32, '0')) == 0, "全 0 取模");
	CHECK(modHexByBlock(string(32, 'f')) == [&] {
		int r = 0;
		for (int i = 0; i < 32; i++) {
			r = (r * 16 + 15) % 13;
		}
		return r;
	}(), "全 f 取模");
}

int main() {
	testMD5Vectors();
	testHashValue();
	testGenerateStrings();
	testModHex();
	if (failures == 0) {
		cout << "all pass\n";
		return 0;
	}
	cout << failures << " check(s) failed\n";
	return 1;
}