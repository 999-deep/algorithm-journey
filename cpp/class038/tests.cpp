// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   期望输出 all pass
// ------------------------------------------------------------
// 覆盖：
//   Code01 全部子序列（去重）  —— 位掩码暴力 + set 去重对拍
//   Code02 含重复元素的组合    —— 位掩码枚举子集 + set 去重对拍
//   Code03 无重复全排列        —— next_permutation 暴力对拍
//   Code04 有重复去重全排列    —— next_permutation + set 暴力对拍
//   Code05 递归逆序栈          —— 与「原本的底到顶序列」逐位比较
//   Code06 递归排序栈          —— 与 std::sort 结果比较，并校验元素不丢
//   Code07 汉诺塔              —— 捕获输出后按规则模拟，验证每步合法、终局正确
// ============================================================
#define NO_MAIN
#include "Code01_Subsequences.cpp"
#include "Code02_Combinations.cpp"
#include "Code03_Permutations.cpp"
#include "Code04_PermutationWithoutRepetition.cpp"
#include "Code05_ReverseStackWithRecursive.cpp"
#include "Code06_SortStackWithRecursive.cpp"
#include "Code07_TowerOfHanoi.cpp"

#include <random>

static mt19937 rng(20261211u);

// ---------------- 通用工具 ----------------

static string captureOutput(const function<void()>& fn) {
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());
    fn();
    cout.rdbuf(old);
    return oss.str();
}

static bool sameStringSet(const vector<string>& got, const set<string>& expect,
                          const string& tag) {
    set<string> g(got.begin(), got.end());
    if (g.size() != got.size()) {
        cout << "FAIL dup [" << tag << "] got " << got.size() << " entries but only "
             << g.size() << " distinct\n";
        return false;
    }
    if (g != expect) {
        cout << "FAIL [" << tag << "] got " << g.size() << " distinct, expect "
             << expect.size() << "\n";
        for (const string& s : g) {
            if (!expect.count(s)) {
                cout << "  extra: \"" << s << "\"\n";
                break;
            }
        }
        for (const string& s : expect) {
            if (!g.count(s)) {
                cout << "  missing: \"" << s << "\"\n";
                break;
            }
        }
        return false;
    }
    return true;
}

static bool sameIntSets(const vector<vector<int>>& got,
                        const set<vector<int>>& expect, const string& tag) {
    set<vector<int>> g(got.begin(), got.end());
    if (g.size() != got.size()) {
        cout << "FAIL dup [" << tag << "] got " << got.size() << " entries but only "
             << g.size() << " distinct\n";
        return false;
    }
    if (g != expect) {
        cout << "FAIL [" << tag << "] got " << g.size() << " distinct, expect "
             << expect.size() << "\n";
        return false;
    }
    return true;
}

// ---------------- 暴力参考实现 ----------------

// 全部子序列（去重）：2^n 个位掩码
static set<string> bruteSubsequences(const string& s) {
    set<string> st;
    int n = (int) s.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        string t;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                t.push_back(s[i]);
            }
        }
        st.insert(t);
    }
    return st;
}

// 全部组合（去重）：先排序，再枚举位掩码子集
static set<vector<int>> bruteCombinations(const vector<int>& nums) {
    vector<int> a = nums;
    sort(a.begin(), a.end());
    set<vector<int>> st;
    int n = (int) a.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> cur;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                cur.push_back(a[i]);
            }
        }
        st.insert(cur);
    }
    return st;
}

// 全部全排列（去重）：排序后 next_permutation
static set<vector<int>> brutePermutations(const vector<int>& nums) {
    vector<int> a = nums;
    sort(a.begin(), a.end());
    set<vector<int>> st;
    do {
        st.insert(a);
    } while (next_permutation(a.begin(), a.end()));
    return st;
}

// ---------------- 各题跑一遍 ----------------

static bool runCode01(const string& s, const string& tag) {
    set<string> expect = bruteSubsequences(s);
    vector<string> got1 = Code01_Subsequences::generatePermutation1(s);
    vector<string> got2 = Code01_Subsequences::generatePermutation2(s);
    if (!sameStringSet(got1, expect, "c1-v1 " + tag)) return false;
    if (!sameStringSet(got2, expect, "c1-v2 " + tag)) return false;
    return true;
}

static bool runCode02(const vector<int>& a, const string& tag) {
    set<vector<int>> expect = bruteCombinations(a);
    vector<int> nums = a;
    vector<vector<int>> got = Code02_Combinations::subsetsWithDup(nums);
    return sameIntSets(got, expect, "c2 " + tag);
}

static bool runCode03(const vector<int>& a, const string& tag) {
    set<vector<int>> expect = brutePermutations(a);
    vector<int> nums = a;
    vector<vector<int>> got = Code03_Permutations::permute(nums);
    return sameIntSets(got, expect, "c3 " + tag);
}

static bool runCode04(const vector<int>& a, const string& tag) {
    set<vector<int>> expect = brutePermutations(a);
    vector<int> nums = a;
    vector<vector<int>> got = Code04_PermutationWithoutRepetition::permuteUnique(nums);
    return sameIntSets(got, expect, "c4 " + tag);
}

static vector<int> stackToVector(stack<int> st) {
    vector<int> v;
    while (!st.empty()) {
        v.push_back(st.top());
        st.pop();
    }
    return v;
}

static bool runCode05(const vector<int>& bottomToTop, const string& tag) {
    stack<int> st;
    for (int x : bottomToTop) {
        st.push(x);
    }
    Code05_ReverseStackWithRecursive::reverse(st);
    if (st.size() != bottomToTop.size()) {
        cout << "FAIL size [" << tag << "]\n";
        return false;
    }
    // 逆序之后：栈顶到栈底 == 原来的 底到顶
    vector<int> got = stackToVector(st);
    if (got != bottomToTop) {
        cout << "FAIL [" << tag << "]\n";
        return false;
    }
    return true;
}

static bool runCode06(const vector<int>& bottomToTop, const string& tag) {
    stack<int> st;
    for (int x : bottomToTop) {
        st.push(x);
    }
    Code06_SortStackWithRecursive::sort(st);
    if (st.size() != bottomToTop.size()) {
        cout << "FAIL size [" << tag << "]\n";
        return false;
    }
    vector<int> got = stackToVector(st);  // 顶 -> 底
    vector<int> expect = bottomToTop;
    sort(expect.begin(), expect.end());   // 顶到底要求从小到大
    if (got != expect) {
        cout << "FAIL [" << tag << "] got " << got.size() << " elems, first diff:";
        for (size_t i = 0; i < got.size() && i < 12; i++) {
            cout << ' ' << got[i];
        }
        cout << "\n";
        return false;
    }
    return true;
}

// 汉诺塔：捕获输出，按行解析 + 模拟三根柱子
static bool runCode07(int n, const string& tag) {
    string out = captureOutput([n]() { Code07_TowerOfHanoi::hanoi(n); });

    vector<string> lines;
    {
        string cur;
        for (char ch : out) {
            if (ch == '\n') {
                if (!cur.empty()) lines.push_back(cur);
                cur.clear();
            } else {
                cur.push_back(ch);
            }
        }
        if (!cur.empty()) lines.push_back(cur);
    }
    long long want = (1LL << n) - 1;  // n <= 20 时安全
    if ((long long) lines.size() != want) {
        cout << "FAIL move count [" << tag << "] got " << lines.size() << " want "
             << want << "\n";
        return false;
    }

    map<string, vector<int>> peg;  // back() 是栈顶（最小盘）
    peg["左"];
    peg["中"];
    peg["右"];
    for (int i = n; i >= 1; i--) {
        peg["左"].push_back(i);
    }
    for (const string& line : lines) {
        vector<string> tok;
        string cur;
        for (char ch : line) {
            if (ch == ' ') {
                tok.push_back(cur);
                cur.clear();
            } else {
                cur.push_back(ch);
            }
        }
        tok.push_back(cur);
        if (tok.size() != 6 || tok[0] != "移动圆盘" || tok[2] != "从" || tok[4] != "到") {
            cout << "FAIL bad line [" << tag << "]: " << line << "\n";
            return false;
        }
        int disk = atoi(tok[1].c_str());
        const string& from = tok[3];
        const string& to = tok[5];
        if (from == to || !peg.count(from) || !peg.count(to)) {
            cout << "FAIL bad peg [" << tag << "]: " << line << "\n";
            return false;
        }
        vector<int>& src = peg[from];
        vector<int>& dst = peg[to];
        if (src.empty() || src.back() != disk) {
            cout << "FAIL disk not on top [" << tag << "]: " << line << "\n";
            return false;
        }
        if (!dst.empty() && dst.back() < disk) {
            cout << "FAIL bigger on smaller [" << tag << "]: " << line << "\n";
            return false;
        }
        src.pop_back();
        dst.push_back(disk);
    }
    if ((int) peg["右"].size() != n) {
        cout << "FAIL final peg [" << tag << "]\n";
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (peg["右"][i] != n - i) {
            cout << "FAIL final order [" << tag << "]\n";
            return false;
        }
    }
    if (!peg["左"].empty() || !peg["中"].empty()) {
        cout << "FAIL final residue [" << tag << "]\n";
        return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);

    // ---------- 1. Code01 特例 + 随机对拍 ----------
    if (!runCode01("", "empty")) return 1;
    if (!runCode01("a", "len1")) return 1;
    if (!runCode01("aa", "len2 same")) return 1;
    if (!runCode01("ab", "len2 diff")) return 1;
    if (!runCode01("aaa", "all same")) return 1;
    for (int it = 0; it < 300; it++) {
        int n = (int) (rng() % 9);  // 0..8
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back((char) ('a' + (int) (rng() % 2)));  // 只有 a、b，重复多
        }
        if (!runCode01(s, "rand2 n=" + to_string(n) + " #" + to_string(it))) return 1;
    }
    for (int it = 0; it < 200; it++) {
        int n = (int) (rng() % 7);  // 0..6
        string s;
        for (int i = 0; i < n; i++) {
            s.push_back((char) ('a' + (int) (rng() % 3)));
        }
        if (!runCode01(s, "rand3 #" + to_string(it))) return 1;
    }
    // 边界：12 个相同字符 -> 13 个不同子序列
    if (!runCode01(string(12, 'x'), "len12 same")) return 1;
    // 边界：16 个互不相同字符 -> 65536 个不同子序列
    {
        string s;
        for (int i = 0; i < 16; i++) s.push_back((char) ('a' + i));
        if (!runCode01(s, "len16 distinct")) return 1;
    }
    // 边界：18 个 a/b -> 最多 2^18 = 262144 个叶子
    {
        string s;
        for (int i = 0; i < 18; i++) s.push_back((char) ('a' + (int) (rng() % 2)));
        if (!runCode01(s, "len18 ab")) return 1;
    }

    // ---------- 2. Code02 特例 + 随机对拍 ----------
    if (!runCode02({}, "empty")) return 1;
    if (!runCode02({1}, "single")) return 1;
    if (!runCode02({2, 2}, "pair same")) return 1;
    if (!runCode02({1, 2, 2}, "sample [1,2,2]")) return 1;
    if (!runCode02({0, 0, 0}, "triple same")) return 1;
    if (!runCode02({-1, -1, 2}, "with negative")) return 1;
    for (int it = 0; it < 400; it++) {
        int n = (int) (rng() % 9);  // 0..8
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int) (rng() % 3);  // 只有 0/1/2，重复非常多
        }
        if (!runCode02(a, "rand small #" + to_string(it))) return 1;
    }
    for (int it = 0; it < 100; it++) {
        int n = 1 + (int) (rng() % 10);  // 1..10
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int) (rng() % 21) - 10;
        }
        if (!runCode02(a, "rand wide #" + to_string(it))) return 1;
    }
    // 边界：n = 10 但只有两种值 -> 组合数 11*11 级别
    {
        vector<int> a(10);
        for (int i = 0; i < 10; i++) a[i] = (i < 5 ? 1 : 2);
        if (!runCode02(a, "n=10 two values")) return 1;
    }

    // ---------- 3. Code03 特例 + 随机对拍 ----------
    if (!runCode03({}, "empty")) return 1;
    if (!runCode03({7}, "single")) return 1;
    if (!runCode03({1, 2}, "two")) return 1;
    if (!runCode03({1, 2, 3}, "three")) return 1;
    for (int it = 0; it < 100; it++) {
        int n = (int) (rng() % 8);  // 0..7，最多 5040 个排列
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = i;  // 无重复值，和题目一致
        }
        shuffle(a.begin(), a.end(), rng);
        if (!runCode03(a, "rand #" + to_string(it))) return 1;
    }
    // 边界：n = 8（40320 个排列）
    {
        vector<int> a(8);
        for (int i = 0; i < 8; i++) a[i] = i;
        shuffle(a.begin(), a.end(), rng);
        if (!runCode03(a, "n=8")) return 1;
    }

    // ---------- 4. Code04 特例 + 随机对拍 ----------
    if (!runCode04({}, "empty")) return 1;
    if (!runCode04({1}, "single")) return 1;
    if (!runCode04({1, 1}, "pair same")) return 1;
    if (!runCode04({1, 1, 2}, "sample [1,1,2]")) return 1;
    if (!runCode04({2, 2, 1, 1}, "two pairs")) return 1;
    for (int it = 0; it < 300; it++) {
        int n = (int) (rng() % 8);  // 0..7
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int) (rng() % 3);  // 重复概率高
        }
        if (!runCode04(a, "rand small #" + to_string(it))) return 1;
    }
    for (int it = 0; it < 60; it++) {
        int n = 1 + (int) (rng() % 8);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int) (rng() % 5) - 2;
        }
        if (!runCode04(a, "rand neg #" + to_string(it))) return 1;
    }
    // 边界：8 个全相同 -> 只有 1 个排列
    if (!runCode04(vector<int>(8, 3), "n=8 all same")) return 1;

    // ---------- 5. Code05 逆序栈 ----------
    if (!runCode05({}, "empty")) return 1;
    if (!runCode05({42}, "single")) return 1;
    if (!runCode05({1, 2}, "two")) return 1;
    if (!runCode05({1, 2, 3, 4, 5}, "main case")) return 1;
    if (!runCode05({5, 5, 5, 5}, "all same")) return 1;
    if (!runCode05({INT_MIN, 0, INT_MAX}, "extremes")) return 1;
    for (int it = 0; it < 200; it++) {
        int n = (int) (rng() % 40);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = (int) (rng() % 201) - 100;
        if (!runCode05(a, "rand #" + to_string(it))) return 1;
    }
    // 边界：n = 2000
    {
        vector<int> a(2000);
        for (int i = 0; i < 2000; i++) a[i] = (int) (rng() % 1000001);
        if (!runCode05(a, "n=2000")) return 1;
    }

    // ---------- 6. Code06 排序栈 ----------
    if (!runCode06({}, "empty")) return 1;
    if (!runCode06({7}, "single")) return 1;
    if (!runCode06({1, 5, 4, 5, 3, 2, 3, 1, 4, 2}, "main case")) return 1;
    if (!runCode06({3, 3, 3, 3}, "all same")) return 1;
    if (!runCode06({5, 4, 3, 2, 1}, "worst desc")) return 1;
    if (!runCode06({1, 2, 3, 4, 5}, "already asc")) return 1;
    if (!runCode06({INT_MIN, INT_MAX, 0, INT_MIN}, "extremes")) return 1;
    for (int it = 0; it < 3000; it++) {
        int n = (int) (rng() % 21);  // 0..20，和原 Java 随机测试同规模
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = (int) (rng() % 20);
        if (!runCode06(a, "rand #" + to_string(it))) return 1;
    }
    // 边界：n = 300 随机
    {
        vector<int> a(300);
        for (int i = 0; i < 300; i++) a[i] = (int) (rng() % 1000) - 500;
        if (!runCode06(a, "n=300")) return 1;
    }
    // 边界：n = 1000，只有三个值（大量重复，k 很大）
    {
        vector<int> a(1000);
        for (int i = 0; i < 1000; i++) a[i] = (int) (rng() % 3);
        if (!runCode06(a, "n=1000 three values")) return 1;
    }
    // 边界：n = 1500 严格递增（每次 k = 1，最多次外层循环）
    {
        vector<int> a(1500);
        for (int i = 0; i < 1500; i++) a[i] = i;
        if (!runCode06(a, "n=1500 asc")) return 1;
    }

    // ---------- 7. Code07 汉诺塔 ----------
    for (int n = 0; n <= 12; n++) {
        if (!runCode07(n, "n=" + to_string(n))) return 1;
    }

    cout << "all pass\n";
    return 0;
}