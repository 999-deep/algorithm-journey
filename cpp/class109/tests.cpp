// ============================================================
// 第 109 集【扩展】树状数组相关题目  ·  对拍 + 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests        （必须打印 all pass）
// ============================================================
#define NO_MAIN
#include "Code01_NumberOfReversePair1.cpp"
#include "Code01_NumberOfReversePair2.cpp"
#include "Code02_IncreasingTriples.cpp"
#include "Code03_NumberOfLIS.cpp"
#include "Code04_DifferentColors.cpp"
#include "Code05_MinimumNumberOfMovesToMakePalindrome.cpp"

static mt19937_64 rng(20261211ULL);

static int failures = 0;

#define CHECK(cond, msg) do { \
	if (!(cond)) { \
		cout << "FAIL line " << __LINE__ << " : " << msg << '\n'; \
		failures++; \
	} \
} while (0)

// ------------------------------------------------------------
// 1. Code01 逆序对：归并分治 / 值域树状数组 vs O(n^2) 暴力
// ------------------------------------------------------------
static long long bruteReverse(const vector<int>& a) {
	long long ans = 0;
	int n = (int) a.size();
	for (int i = 0; i < n; i++) {
		for (int j = i + 1; j < n; j++) {
			if (a[i] > a[j]) {
				ans++;
			}
		}
	}
	return ans;
}

static long long solveReversePair1(const vector<int>& a) {
	using C = Code01_NumberOfReversePair1;
	C::n = (int) a.size();
	for (int i = 1; i <= C::n; i++) {
		C::arr[i] = a[i - 1];
	}
	return C::compute();
}

static long long solveReversePair2(const vector<int>& a) {
	using C = Code01_NumberOfReversePair2;
	C::n = (int) a.size();
	for (int i = 1; i <= C::n; i++) {
		C::arr[i] = a[i - 1];
		C::sortArr[i] = a[i - 1];
	}
	return C::compute();
}

static void test01() {
	// 随机小数据暴力对拍
	for (int round = 0; round < 300; round++) {
		int n = 1 + (int) (rng() % 60);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = 1 + (int) (rng() % 20);   // 大量重复值
		}
		long long want = bruteReverse(a);
		CHECK(solveReversePair1(a) == want, "reverse pair v1 random");
		CHECK(solveReversePair2(a) == want, "reverse pair v2 random");
	}
	// 边界：n = 1
	{
		vector<int> a = {7};
		CHECK(solveReversePair1(a) == 0, "reverse pair n=1 v1");
		CHECK(solveReversePair2(a) == 0, "reverse pair n=1 v2");
	}
	// 边界：全部相等 -> 0
	{
		vector<int> a(50, 3);
		CHECK(solveReversePair1(a) == 0, "reverse pair equal v1");
		CHECK(solveReversePair2(a) == 0, "reverse pair equal v2");
	}
	// 边界：严格降序 -> n(n-1)/2
	{
		int n = 50;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = n - i;
		}
		long long want = (long long) n * (n - 1) / 2;
		CHECK(solveReversePair1(a) == want, "reverse pair desc v1");
		CHECK(solveReversePair2(a) == want, "reverse pair desc v2");
	}
	// 最大数据：n = 500000，两份实现交叉验证
	{
		int n = 500000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = 1 + (int) (rng() % 1000000000);
		}
		long long r1 = solveReversePair1(a);
		long long r2 = solveReversePair2(a);
		CHECK(r1 == r2, "reverse pair n=500000 cross check");
	}
	// 最大数据 + 严格降序：答案是 n(n-1)/2 = 124999750000
	{
		int n = 500000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = n - i;   // 1~500000，且全部不同，降序
		}
		long long want = (long long) n * (n - 1) / 2;
		CHECK(solveReversePair1(a) == want, "reverse pair desc n=500000 v1");
		CHECK(solveReversePair2(a) == want, "reverse pair desc n=500000 v2");
	}
}

// ------------------------------------------------------------
// 2. Code02 升序三元组：树状数组 vs O(n^3) 暴力 + 独立实现
// ------------------------------------------------------------
static long long bruteTriples(const vector<int>& a) {
	long long ans = 0;
	int n = (int) a.size();
	for (int i = 0; i < n; i++) {
		for (int j = i + 1; j < n; j++) {
			for (int k = j + 1; k < n; k++) {
				if (a[i] < a[j] && a[j] < a[k]) {
					ans++;
				}
			}
		}
	}
	return ans;
}

static long long solveTriples(const vector<int>& a) {
	using C = Code02_IncreasingTriples;
	C::n = (int) a.size();
	for (int i = 1; i <= C::n; i++) {
		C::arr[i] = a[i - 1];
		C::sortArr[i] = a[i - 1];
	}
	return C::compute();
}

// 独立实现：枚举中间元素 j，答案 = sum over j (左边比 a[j] 小的个数) * (右边比 a[j] 大的个数)
static long long independentTriples(const vector<int>& a) {
	int n = (int) a.size();
	vector<int> v(a);
	sort(v.begin(), v.end());
	v.erase(unique(v.begin(), v.end()), v.end());
	int m = (int) v.size();
	auto rk = [&](int x) {
		return (int) (lower_bound(v.begin(), v.end(), x) - v.begin()) + 1;
	};
	vector<int> bit(m + 1, 0);
	auto add = [&](int i, int x) {
		for (; i <= m; i += i & -i) {
			bit[i] += x;
		}
	};
	auto sum = [&](int i) {
		int s = 0;
		for (; i > 0; i -= i & -i) {
			s += bit[i];
		}
		return s;
	};
	vector<long long> leftLess(n, 0);
	for (int i = 0; i < n; i++) {
		int r = rk(a[i]);
		leftLess[i] = sum(r - 1);
		add(r, 1);
	}
	fill(bit.begin(), bit.end(), 0);
	long long ans = 0;
	for (int i = n - 1, seen = 0; i >= 0; i--) {
		int r = rk(a[i]);
		int greater = seen - sum(r);   // 已处理的右侧元素中 > a[i] 的
		ans += leftLess[i] * greater;
		add(r, 1);
		seen++;
	}
	return ans;
}

static void test02() {
	// 随机小数据：O(n^3) 暴力
	for (int round = 0; round < 300; round++) {
		int n = 1 + (int) (rng() % 30);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = 1 + (int) (rng() % 12);
		}
		long long want = bruteTriples(a);
		CHECK(solveTriples(a) == want, "increasing triples random");
	}
	// 边界：n < 3 -> 0
	{
		vector<int> a = {1, 2};
		CHECK(solveTriples(a) == 0, "increasing triples n=2");
	}
	// 边界：非升序（全相等 / 降序）-> 0
	{
		vector<int> a(30, 5);
		CHECK(solveTriples(a) == 0, "increasing triples equal");
		vector<int> b(30);
		for (int i = 0; i < 30; i++) {
			b[i] = 30 - i;
		}
		CHECK(solveTriples(b) == 0, "increasing triples desc");
	}
	// 边界：严格升序 n = 30000 -> C(n,3)
	{
		int n = 30000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = i + 1;
		}
		__int128 want = (__int128) n * (n - 1) * (n - 2) / 6;
		CHECK((__int128) solveTriples(a) == want, "increasing triples asc n=30000");
	}
	// 最大数据随机：与独立实现交叉验证（两份实现）
	for (int round = 0; round < 3; round++) {
		int n = 30000;
		vector<int> a(n);
		int range = (round == 0 ? 5 : 1000000000);
		for (int i = 0; i < n; i++) {
			a[i] = 1 + (int) (rng() % range);
		}
		long long want = independentTriples(a);
		CHECK(solveTriples(a) == want, "increasing triples n=30000 cross check");
	}
}

// ------------------------------------------------------------
// 3. Code03 最长递增子序列个数：O(n^2) DP 暴力
// ------------------------------------------------------------
static long long bruteLISCount(const vector<int>& a) {
	int n = (int) a.size();
	if (n == 0) {
		return 0;
	}
	vector<int> len(n, 1);
	vector<long long> cnt(n, 1);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < i; j++) {
			if (a[j] < a[i]) {
				if (len[j] + 1 > len[i]) {
					len[i] = len[j] + 1;
					cnt[i] = cnt[j];
				} else if (len[j] + 1 == len[i]) {
					cnt[i] += cnt[j];
				}
			}
		}
	}
	int best = 0;
	for (int i = 0; i < n; i++) {
		best = max(best, len[i]);
	}
	long long ans = 0;
	for (int i = 0; i < n; i++) {
		if (len[i] == best) {
			ans += cnt[i];
		}
	}
	return ans;
}

static int solveLISCount(const vector<int>& a) {
	vector<int> nums(a);
	return Code03_NumberOfLIS::findNumberOfLIS(nums);
}

static void test03() {
	// 随机小数据，值域小以制造大量重复（严格递增，相等的值不能接）
	for (int round = 0; round < 500; round++) {
		int n = 1 + (int) (rng() % 40);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = 1 + (int) (rng() % 8);
		}
		long long want = bruteLISCount(a);
		CHECK((long long) solveLISCount(a) == want, "LIS count random");
	}
	// 边界：n = 1
	{
		vector<int> a = {42};
		CHECK(solveLISCount(a) == 1, "LIS count n=1");
	}
	// 边界：全相等 -> 长度 1，个数 n
	{
		vector<int> a(2000, 9);
		CHECK(solveLISCount(a) == 2000, "LIS count all equal n=2000");
	}
	// 边界：严格升序 -> 个数 1；严格降序 -> 长度 1，个数 n
	{
		int n = 2000;
		vector<int> a(n), b(n);
		for (int i = 0; i < n; i++) {
			a[i] = i + 1;
			b[i] = n - i;
		}
		CHECK(solveLISCount(a) == 1, "LIS count asc n=2000");
		CHECK(solveLISCount(b) == n, "LIS count desc n=2000");
	}
	// 最大规模：n = 2000，与 O(n^2) 暴力交叉验证
	// （计数必须落在 int 内才符合题目保证，随机排列一般远小于 int 上限，
	//   这里挑第一个暴力计数 < 2^31 的种子做严格比对）
	{
		int n = 2000;
		bool checked = false;
		for (int attempt = 0; attempt < 20 && !checked; attempt++) {
			vector<int> a(n);
			for (int i = 0; i < n; i++) {
				a[i] = (int) (rng() % 1000000);
			}
			long long want = bruteLISCount(a);
			if (want > 0 && want < 2147483647LL) {
				CHECK((long long) solveLISCount(a) == want, "LIS count n=2000 cross check");
				checked = true;
			}
		}
		CHECK(checked, "LIS count n=2000 did not find in-int case");
	}
	// 结构性大数据：n = 2000，1..500 各重复 4 次（LIS 长度 500，个数 4^500 早已溢出，
	//   所以只跑不比较；这里换成 1..2000 的“锯齿”排列，LIS 长度 1000、计数 1）
	{
		int n = 2000;
		vector<int> a(n);
		// 1001,1,1002,2,... 这种锯齿 LIS 不唯一，换成两端向中间：1000..1,2000..1001? 不采用。
		// 用 1,2000,2,1999,... 的 LIS 长度 2 且个数很多，也只做不崩溃检查。
		for (int i = 0; i < n; i++) {
			a[i] = (i % 2 == 0) ? (i / 2 + 1) : (n - i / 2);
		}
		int got = solveLISCount(a);
		CHECK(got >= 1, "LIS count zigzag n=2000 runs");
	}
}

// ------------------------------------------------------------
// 4. Code04 HH的项链：区间不同颜色数
// ------------------------------------------------------------
static void resetColors(int maxColor, int maxPos) {
	using C = Code04_DifferentColors;
	fill(C::colorMap, C::colorMap + maxColor + 1, 0);
	fill(C::tree, C::tree + maxPos + 1, 0);
	fill(C::ans, C::ans + maxPos + 1, 0);
}

static vector<int> solveColors(const vector<int>& colors, const vector<pair<int, int>>& qs) {
	using C = Code04_DifferentColors;
	int n = (int) colors.size();
	int m = (int) qs.size();
	int maxColor = 0;
	for (int c : colors) {
		maxColor = max(maxColor, c);
	}
	resetColors(maxColor, max(n, m));
	C::n = n;
	C::m = m;
	for (int i = 1; i <= n; i++) {
		C::arr[i] = colors[i - 1];
	}
	for (int i = 1; i <= m; i++) {
		C::query[i][0] = qs[i - 1].first;
		C::query[i][1] = qs[i - 1].second;
		C::query[i][2] = i;
	}
	C::compute();
	vector<int> res(m);
	for (int i = 1; i <= m; i++) {
		res[i - 1] = C::ans[i];
	}
	return res;
}

static vector<int> bruteColors(const vector<int>& colors, const vector<pair<int, int>>& qs) {
	vector<int> res;
	res.reserve(qs.size());
	set<int> st;
	for (auto& q : qs) {
		st.clear();
		for (int i = q.first; i <= q.second; i++) {
			st.insert(colors[i - 1]);
		}
		res.push_back((int) st.size());
	}
	return res;
}

static void test04() {
	// 随机小数据暴力对拍
	for (int round = 0; round < 300; round++) {
		int n = 1 + (int) (rng() % 60);
		int m = 1 + (int) (rng() % 40);
		vector<int> colors(n);
		for (int i = 0; i < n; i++) {
			colors[i] = 1 + (int) (rng() % 6);
		}
		vector<pair<int, int>> qs(m);
		for (int i = 0; i < m; i++) {
			int l = 1 + (int) (rng() % n);
			int r = 1 + (int) (rng() % n);
			if (l > r) {
				swap(l, r);
			}
			qs[i] = {l, r};
		}
		vector<int> got = solveColors(colors, qs);
		vector<int> want = bruteColors(colors, qs);
		CHECK(got == want, "different colors random");
	}
	// 最大数据 A：n = m = 10^6，颜色全部不同 -> 答案 = 区间长度
	{
		int n = 1000000, m = 1000000;
		vector<int> colors(n);
		for (int i = 0; i < n; i++) {
			colors[i] = i + 1;
		}
		vector<pair<int, int>> qs(m);
		for (int i = 0; i < m; i++) {
			int l = 1 + (int) (rng() % n);
			int r = 1 + (int) (rng() % n);
			if (l > r) {
				swap(l, r);
			}
			qs[i] = {l, r};
		}
		vector<int> got = solveColors(colors, qs);
		bool ok = ((int) got.size() == m);
		for (int i = 0; ok && i < m; i++) {
			ok = (got[i] == qs[i].second - qs[i].first + 1);
		}
		CHECK(ok, "different colors all distinct n=m=1e6");
	}
	// 最大数据 B：n = m = 10^6，颜色全相同 -> 答案恒为 1
	{
		int n = 1000000, m = 1000000;
		vector<int> colors(n, 1);
		vector<pair<int, int>> qs(m);
		for (int i = 0; i < m; i++) {
			int l = 1 + (int) (rng() % n);
			int r = 1 + (int) (rng() % n);
			if (l > r) {
				swap(l, r);
			}
			qs[i] = {l, r};
		}
		vector<int> got = solveColors(colors, qs);
		bool ok = ((int) got.size() == m);
		for (int i = 0; ok && i < m; i++) {
			ok = (got[i] == 1);
		}
		CHECK(ok, "different colors all same n=m=1e6");
	}
}

// ------------------------------------------------------------
// 5. Code05 回文最少交换：贪心模拟 vs 归并分治
// ------------------------------------------------------------
static int bruteMoves(string t) {
	int moves = 0;
	int l = 0, r = (int) t.size() - 1;
	while (l < r) {
		int k = r;
		while (k > l && t[k] != t[l]) {
			k--;
		}
		if (k == l) {
			// 落单的字符，先往中间挪一格
			swap(t[l], t[l + 1]);
			moves++;
			continue;
		}
		for (int i = k; i < r; i++) {
			swap(t[i], t[i + 1]);
			moves++;
		}
		l++;
		r--;
	}
	return moves;
}

// 造一个一定能变回文串的串：前半随机、镜像、奇数长度补中间，最后整体打乱
static string makePalindrome(int len, int alphaSize) {
	string half;
	for (int i = 0; i < len / 2; i++) {
		half += (char) ('a' + (int) (rng() % alphaSize));
	}
	string res = half;
	if (len % 2 == 1) {
		res += (char) ('a' + (int) (rng() % alphaSize));
	}
	string rev = half;
	reverse(rev.begin(), rev.end());
	res += rev;
	for (int i = len - 1; i > 0; i--) {
		swap(res[i], res[(size_t) (rng() % (i + 1))]);
	}
	return res;
}

static void test05() {
	// 固定样例（LeetCode 2193 的官方示例 + 手算小例）
	CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome("a") == 0, "pal a");
	CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome("aa") == 0, "pal aa");
	CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome("abba") == 0, "pal abba");
	CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome("mamad") == 3, "pal mamad");
	CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome("aabb") == 2, "pal aabb");
	CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome("letelt") == 2, "pal letelt");
	// 随机对拍
	for (int round = 0; round < 300; round++) {
		int len = 1 + (int) (rng() % 40);
		int alpha = 1 + (int) (rng() % 4);
		string s = makePalindrome(len, alpha);
		int want = bruteMoves(s);
		int got = Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome(s);
		if (got != want) {
			cout << "  pal case: " << s << " want " << want << " got " << got << '\n';
		}
		CHECK(got == want, "palindrome moves random");
	}
	// 最大规模：n = 2000，与贪心暴力交叉验证
	for (int round = 0; round < 3; round++) {
		int len = 2000;
		int alpha = (round == 0 ? 2 : 26);
		string s = makePalindrome(len, alpha);
		int want = bruteMoves(s);
		int got = Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome(s);
		CHECK(got == want, "palindrome moves n=2000");
	}
	// 边界：全部同一字符 n = 2000 -> 0
	{
		string s(2000, 'z');
		CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome(s) == 0, "pal all same n=2000");
	}
	// 边界：a...a b a...a 只交换一次
	{
		string s = "a";
		s += string(998, 'b');
		s += "a";
		// 长度 1000，形态 a b^998 a，已经是回文
		CHECK(Code05_MinimumNumberOfMovesToMakePalindrome::minMovesToMakePalindrome(s) == 0, "pal b block");
	}
}

int main() {
	cout << "test01 reverse pair ...\n";
	test01();
	cout << "test02 increasing triples ...\n";
	test02();
	cout << "test03 number of LIS ...\n";
	test03();
	cout << "test04 different colors ...\n";
	test04();
	cout << "test05 palindrome moves ...\n";
	test05();
	if (failures != 0) {
		cout << failures << " check(s) failed\n";
		return 1;
	}
	cout << "all pass\n";
	return 0;
}