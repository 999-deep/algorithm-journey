// ============================================================
// class045 对拍 / 边界测试
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：.\tests.exe   必须输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_CountConsistentKeys.cpp"
#include "Code02_TwoNumbersMaximumXor.cpp"
#include "Code03_WordSearchII.cpp"

static int failures = 0;

static void check(bool cond, const string& what) {
    if (!cond) {
        failures++;
        cout << "  [FAIL] " << what << "\n";
    }
}

static mt19937 rng(20261211u);

static int rnd(int lo, int hi) {
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

// ------------------------------------------------------------
// Code01 暴力：逐个 a 判断「b 的差分串」是不是它的前缀
// ------------------------------------------------------------
static int bruteCountConsistent(const vector<int>& b, const vector<vector<int>>& a) {
    int c = 0;
    for (const vector<int>& x : a) {
        if (b.size() > x.size()) {
            continue;
        }
        bool ok = true;
        for (int i = 1; i < (int)b.size(); i++) {
            if (b[i] - b[i - 1] != x[i] - x[i - 1]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            c++;
        }
    }
    return c;
}

static void testCode01() {
    cout << "Code01 CountConsistentKeys\n";

    // 小数据随机对拍
    for (int round = 0; round < 400; round++) {
        int n = rnd(1, 6);   // a 的个数
        int m = rnd(1, 6);   // b 的个数
        vector<vector<int>> a(n), b(m);
        for (int i = 0; i < n; i++) {
            int len = rnd(1, 5);
            a[i].resize(len);
            for (int j = 0; j < len; j++) {
                a[i][j] = rnd(-20, 20);
            }
        }
        for (int i = 0; i < m; i++) {
            int len = rnd(1, 6);
            b[i].resize(len);
            for (int j = 0; j < len; j++) {
                b[i][j] = rnd(-20, 20);
            }
            // 一半概率直接抄一个 a 的前缀，保证「能匹配」的情况被覆盖
            if (i < n && rnd(0, 1) == 0) {
                int len = rnd(1, (int)a[i].size());
                b[i].assign(a[i].begin(), a[i].begin() + len);
            }
        }
        vector<int> got = Code01_CountConsistentKeys::countConsistentKeys(b, a);
        check((int)got.size() == m, "Code01 返回值长度");
        for (int i = 0; i < m && i < (int)got.size(); i++) {
            int want = bruteCountConsistent(b[i], a);
            if (got[i] != want) {
                check(false, "Code01 第 " + to_string(round) + " 轮 b[" + to_string(i)
                                 + "] got=" + to_string(got[i]) + " want="
                                 + to_string(want));
                break;
            }
        }
    }

    // 边界：长度 1 的 b，差分串为空，应该匹配所有 a
    {
        vector<vector<int>> a = {{1, 2, 3}, {5}, {9, 8, 7, 6}};
        vector<vector<int>> b = {{42}, {0}};
        vector<int> got = Code01_CountConsistentKeys::countConsistentKeys(b, a);
        check(got[0] == 3 && got[1] == 3, "Code01 长度为1的b匹配全部a");
    }

    // 边界：完全相同的数组重复插入，pass 要累加
    {
        vector<vector<int>> a(5, vector<int>{1, 1, 1, 1});
        vector<vector<int>> b = {{1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1, 1}};
        vector<int> got = Code01_CountConsistentKeys::countConsistentKeys(b, a);
        check(got[0] == 5 && got[1] == 5 && got[2] == 0, "Code01 重复密匙与超长b");
    }

    // 大规模：单数组 10^5 个元素（题目给的元素个数上限）
    {
        vector<vector<int>> a(2), b(3);
        for (int i = 0; i < 2; i++) {
            a[i].resize(100000);
            for (int j = 0; j < 100000; j++) {
                a[i][j] = rnd(0, 100000);
            }
        }
        for (int i = 0; i < 3; i++) {
            b[i] = a[0];
            // 前 99999 个前缀必须匹配，最后一个元素随便改
            b[i].resize(100000);
            b[i][99999] = rnd(0, 100000);
        }
        vector<int> got = Code01_CountConsistentKeys::countConsistentKeys(b, a);
        for (int i = 0; i < 3; i++) {
            check(got[i] == bruteCountConsistent(b[i], a), "Code01 10^5 边界");
        }
        // 静态空间必须没被写爆（cnt 是最后一个分配的节点编号）
        check(Code01_CountConsistentKeys::cnt < Code01_CountConsistentKeys::MAXN,
              "Code01 前缀树节点数未超过 MAXN");
    }
}

// ------------------------------------------------------------
// Code02 暴力 O(n^2)
// ------------------------------------------------------------
static int bruteMaxXor(const vector<int>& nums) {
    int ans = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        for (int j = i; j < (int)nums.size(); j++) {
            ans = max(ans, nums[i] ^ nums[j]);
        }
    }
    return ans;
}

static void testCode02() {
    cout << "Code02 TwoNumbersMaximumXor\n";

    auto both = [](const vector<int>& nums) {
        return pair<int, int>(Code02_TwoNumbersMaximumXor::findMaximumXOR1(nums),
                              Code02_TwoNumbersMaximumXor::findMaximumXOR2(nums));
    };

    // 特殊值
    {
        vector<vector<int>> cases = {{0}, {0, 0}, {5}, {1 << 30, 0}, {INT_MAX},
                                     {INT_MAX, 0}, {INT_MAX, INT_MAX}, {3, 10, 5, 25, 2, 8}};
        for (const vector<int>& c : cases) {
            pair<int, int> got = both(c);
            int want = bruteMaxXor(c);
            check(got.first == want, "Code02 前缀树版特殊值");
            check(got.second == want, "Code02 哈希版特殊值");
        }
    }

    // 小数据随机对拍（值域 10 bit）
    for (int round = 0; round < 400; round++) {
        int n = rnd(1, 40);
        vector<int> nums(n);
        for (int& x : nums) {
            x = rnd(0, 1023);
        }
        pair<int, int> got = both(nums);
        int want = bruteMaxXor(nums);
        check(got.first == want, "Code02 前缀树版小数据");
        check(got.second == want, "Code02 哈希版小数据");
    }

    // 中等数据对拍（值域全 31 bit）
    for (int round = 0; round < 30; round++) {
        int n = rnd(2, 150);
        vector<int> nums(n);
        for (int& x : nums) {
            x = (int)(rng() & 0x7FFFFFFFu);
        }
        pair<int, int> got = both(nums);
        int want = bruteMaxXor(nums);
        check(got.first == want, "Code02 前缀树版 31bit 数据");
        check(got.second == want, "Code02 哈希版 31bit 数据");
    }

    // n = 2000 暴力对拍（仍然 O(n^2)，但值域是满的）
    {
        vector<int> nums(2000);
        for (int& x : nums) {
            x = (int)(rng() & 0x7FFFFFFFu);
        }
        pair<int, int> got = both(nums);
        int want = bruteMaxXor(nums);
        check(got.first == want, "Code02 n=2000 暴力对拍");
        check(got.second == want, "Code02 n=2000 哈希对拍");
    }

    // 最大规模 n = 2*10^5（值域 30 bit，保证前缀树节点数落在 MAXN 内），两个版本互验
    {
        vector<int> nums(200000);
        for (int& x : nums) {
            x = rnd(0, (1 << 30) - 1);
        }
        pair<int, int> got = both(nums);
        check(got.first >= 0 && got.first <= INT_MAX, "Code02 大边界结果范围");
        check(got.first == got.second, "Code02 大边界两版本一致");
        // 30 位数最大异或值不会超过 2^30-1
        check(got.first <= (1 << 30) - 1, "Code02 大边界上界");
        // 静态空间必须没被写爆
        check(Code02_TwoNumbersMaximumXor::cnt < Code02_TwoNumbersMaximumXor::MAXN,
              "Code02 前缀树节点数未超过 MAXN");
        cout << "  (n=200000 时前缀树节点数 " << Code02_TwoNumbersMaximumXor::cnt << ")\n";
    }

    // 全 0 / 全相同值：答案必须是 0
    {
        vector<int> nums(200000, 12345);
        pair<int, int> got = both(nums);
        check(got.first == 0 && got.second == 0, "Code02 全部相同答案 0");
    }
}

// ------------------------------------------------------------
// Code03 暴力：对每个词单独在网格上做回溯搜索
// ------------------------------------------------------------
static bool bsDfs(vector<vector<char>>& g, const string& w, int i, int j, int idx) {
    if (i < 0 || i >= (int)g.size() || j < 0 || j >= (int)g[0].size()) {
        return false;
    }
    if (g[i][j] != w[idx]) {
        return false;
    }
    if (idx + 1 == (int)w.size()) {
        return true;
    }
    char tmp = g[i][j];
    g[i][j] = 0;
    bool ok = bsDfs(g, w, i - 1, j, idx + 1) || bsDfs(g, w, i + 1, j, idx + 1)
           || bsDfs(g, w, i, j - 1, idx + 1) || bsDfs(g, w, i, j + 1, idx + 1);
    g[i][j] = tmp;
    return ok;
}

static bool bsExists(vector<vector<char>> g, const string& w) {
    for (int i = 0; i < (int)g.size(); i++) {
        for (int j = 0; j < (int)g[0].size(); j++) {
            if (bsDfs(g, w, i, j, 0)) {
                return true;
            }
        }
    }
    return false;
}

static vector<string> bruteFindWords(vector<vector<char>> g, const vector<string>& words) {
    set<string> s;
    for (const string& w : words) {
        if (!w.empty() && bsExists(g, w)) {
            s.insert(w);
        }
    }
    return vector<string>(s.begin(), s.end());
}

static vector<string> normal(const vector<string>& v) {
    set<string> s(v.begin(), v.end());
    return vector<string>(s.begin(), s.end());
}

static string joinVec(const vector<string>& v) {
    string s = "[";
    for (int i = 0; i < (int)v.size(); i++) {
        s += (i ? "," : "") + v[i];
    }
    return s + "]";
}

static void testCode03() {
    cout << "Code03 WordSearchII\n";

    // LeetCode 官方样例
    {
        vector<vector<char>> board = {{'o', 'a', 'a', 'n'},
                                      {'e', 't', 'a', 'e'},
                                      {'i', 'h', 'k', 'r'},
                                      {'i', 'f', 'l', 'v'}};
        vector<string> words = {"oath", "pea", "eat", "rain"};
        vector<string> got = normal(Code03_WordSearchII::findWords(board, words));
        check(joinVec(got) == "[eat,oath]", "Code03 官方样例1 " + joinVec(got));
    }
    {
        vector<vector<char>> board = {{'a', 'b'}, {'c', 'd'}};
        vector<string> words = {"abcb"};
        vector<string> got = Code03_WordSearchII::findWords(board, words);
        check(got.empty(), "Code03 官方样例2 走回头路不算");
    }
    // 1x1 网格
    {
        vector<vector<char>> board = {{'a'}};
        vector<string> words = {"a", "ab", "a"};
        vector<string> got = Code03_WordSearchII::findWords(board, words);
        check(got.size() == 1 && got[0] == "a", "Code03 1x1 网格与去重");
    }

    // 小数据随机对拍
    for (int round = 0; round < 300; round++) {
        int m = rnd(1, 4), n = rnd(1, 4);
        vector<vector<char>> board(m, vector<char>(n));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                board[i][j] = (char)('a' + rnd(0, 2));
            }
        }
        int k = rnd(1, 12);
        vector<string> words(k);
        for (int i = 0; i < k; i++) {
            int len = rnd(1, 5);
            string w;
            for (int j = 0; j < len; j++) {
                w += (char)('a' + rnd(0, 2));
            }
            words[i] = w;
        }
        vector<string> got = normal(Code03_WordSearchII::findWords(board, words));
        vector<string> want = bruteFindWords(board, words);
        if (got != want) {
            check(false, "Code03 随机第 " + to_string(round) + " 轮 got=" + joinVec(got)
                             + " want=" + joinVec(want));
            break;
        }
    }

    // 网格里全是 'a'，词是 a、aa、...、a^12：12 个都该被搜到（不重复）
    {
        vector<vector<char>> board(12, vector<char>(12, 'a'));
        vector<string> words;
        for (int len = 1; len <= 12; len++) {
            words.push_back(string(len, 'a'));
        }
        words.push_back("a");
        words.push_back(string(12, 'a'));
        vector<string> got = normal(Code03_WordSearchII::findWords(board, words));
        check(got.size() == 12, "Code03 全a网格应命中12个 " + to_string(got.size()));
    }

    // 最大规模：12x12 网格，800 个长度 10 的词（节点数 < MAXN）
    {
        vector<vector<char>> board(12, vector<char>(12));
        for (int i = 0; i < 12; i++) {
            for (int j = 0; j < 12; j++) {
                board[i][j] = (char)('a' + rnd(0, 25));
            }
        }
        vector<string> words(800);
        for (int i = 0; i < 800; i++) {
            string w;
            for (int j = 0; j < 10; j++) {
                w += (char)('a' + rnd(0, 25));
            }
            words[i] = w;
        }
        vector<string> got = Code03_WordSearchII::findWords(board, words);
        set<string> dict(words.begin(), words.end());
        set<string> uniq;
        for (const string& w : got) {
            check(dict.count(w) == 1, "Code03 大边界返回值来自词表");
            uniq.insert(w);
            // 独立实现验证：这个词确实能在网格上拼出来
            check(bsExists(board, w), "Code03 大边界返回词真实存在");
        }
        check(uniq.size() == got.size(), "Code03 大边界返回值不重复");
        check(Code03_WordSearchII::cnt < Code03_WordSearchII::MAXN,
              "Code03 前缀树节点数未超过 MAXN");
        cout << "  (800 个 10 长词时前缀树节点数 " << Code03_WordSearchII::cnt << ")\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testCode01();
    testCode02();
    testCode03();

    if (failures != 0) {
        cout << "failures = " << failures << "\n";
        return 1;
    }
    cout << "all pass\n";
    return 0;
}