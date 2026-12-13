// ============================================================
// 第 101 集【扩展】KMP算法相关题目  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests     期望最后一行输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_RepeatMinimumLength.cpp"
#include "Code02_DeleteAgainAndAgain.cpp"
#include "Code03_LinkedListInBinaryTree.cpp"
#include "Code04_FindAllGoodStrings.cpp"

#include <random>
#include <cassert>

using namespace std;
using C1 = Code01_RepeatMinimumLength;
using C2 = Code02_DeleteAgainAndAgain;
using C3 = Code03_LinkedListInBinaryTree;
using C4 = Code04_FindAllGoodStrings;

static mt19937 rng(20211211);

// ------------------------------------------------------------
// 通用小工具
// ------------------------------------------------------------
static int rnd(int l, int r) { return (int) (rng() % (unsigned) (r - l + 1)) + l; }

static void check(bool ok, const string &msg) {
    if (!ok) {
        cerr << "FAIL: " << msg << "\n";
        exit(1);
    }
}

// ============================================================
// 题目 1：最短循环节  暴力 = 枚举最小周期 p，验证 s[i] == s[i % p]
// ============================================================
static int bruteMinPeriod(const string &s) {
    int n = (int) s.size();
    for (int p = 1; p <= n; p++) {
        bool ok = true;
        for (int i = p; i < n; i++) {
            if (s[i] != s[i - p]) { ok = false; break; }
        }
        if (ok) return p;
    }
    return n;
}

static int solve1(const string &s) {
    C1::n = (int) s.size();
    C1::s = s;
    return C1::compute();
}

// 独立实现：Z 函数求最小周期（p 满足 z[p] >= n - p）
static int zMinPeriod(const string &s) {
    int n = (int) s.size();
    vector<int> z(n, 0);
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    for (int p = 1; p < n; p++) {
        if (z[p] >= n - p) return p;
    }
    return n;
}

static void test1() {
    // 1) 构造「某个循环节重复若干次再截断」的串，暴力对拍
    for (int iter = 0; iter < 3000; iter++) {
        int len = rnd(1, 6);              // 循环节长度
        int alpha = rnd(1, 3);            // 字母表大小
        string base;
        for (int i = 0; i < len; i++) base += char('a' + rnd(0, alpha - 1));
        int rep = rnd(2, 6);              // 至少重复 2 次
        string s;
        for (int i = 0; i < rep; i++) s += base;
        // 最后一个循环节不一定完整
        if (rnd(0, 1)) s = s.substr(0, rnd((int) base.size(), (int) s.size()));
        int got = solve1(s), want = bruteMinPeriod(s);
        check(got == want, "Code01 periodic s=" + s + " got=" + to_string(got) + " want=" + to_string(want));
    }
    // 2) 完全随机串（可能不循环，答案就是 n）
    for (int iter = 0; iter < 2000; iter++) {
        int n = rnd(1, 12);
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rnd(0, 1));
        int got = solve1(s), want = bruteMinPeriod(s);
        check(got == want, "Code01 random s=" + s + " got=" + to_string(got) + " want=" + to_string(want));
    }
    // 3) 大边界 n = 10^6：与 Z 函数独立实现交叉验证
    {
        const int N = 1000000;
        string block;
        for (int i = 0; i < 137; i++) block += char('a' + rnd(0, 1));
        string s;
        s.reserve(N);
        while ((int) s.size() < N) s += block;
        s.resize(N);
        int got = solve1(s), want = zMinPeriod(s);
        check(got == want, "Code01 big got=" + to_string(got) + " want=" + to_string(want));
        // 周期性质自检：s[i] == s[i-got]
        for (int i = got; i < N; i++) check(s[i] == s[i - got], "Code01 big period broken");
    }
    // 4) 边界 n = 1 / n = 2
    check(solve1("a") == 1, "Code01 n=1");
    check(solve1("ab") == 2, "Code01 n=2 not periodic");
    check(solve1("aa") == 1, "Code01 n=2 periodic");
    cout << "[1] Code01_RepeatMinimumLength  pass\n";
}

// ============================================================
// 题目 2：不停删除  暴力 = 每次找最左出现并 erase，反复直到没有
// ============================================================
static string bruteDelete(string s1, const string &s2) {
    size_t pos;
    while ((pos = s1.find(s2)) != string::npos) {
        s1.erase(pos, s2.size());
    }
    return s1;
}

static string solve2(string s1, const string &s2) {
    C2::s1 = s1;
    C2::s2 = s2;
    C2::compute();
    string res;
    res.reserve(C2::size);
    for (int i = 0; i < C2::size; i++) res += C2::s1[C2::stack1[i]];
    return res;
}

static bool isSubsequence(const string &sub, const string &s) {
    size_t j = 0;
    for (size_t i = 0; i < s.size() && j < sub.size(); i++) {
        if (s[i] == sub[j]) j++;
    }
    return j == sub.size();
}

static void test2() {
    // 1) 小数据暴力对拍
    for (int iter = 0; iter < 4000; iter++) {
        int n = rnd(1, 40), m = rnd(1, 4);
        string s1, s2;
        int alpha = rnd(1, 3);
        for (int i = 0; i < n; i++) s1 += char('a' + rnd(0, alpha - 1));
        for (int i = 0; i < m; i++) s2 += char('a' + rnd(0, alpha - 1));
        string got = solve2(s1, s2), want = bruteDelete(s1, s2);
        check(got == want, "Code02 s1=" + s1 + " s2=" + s2 + " got=" + got + " want=" + want);
    }
    // 2) 中等数据（n=2000, m<=20），覆盖多次级联删除
    for (int iter = 0; iter < 200; iter++) {
        int n = 2000, m = rnd(1, 20);
        string s1, s2;
        for (int i = 0; i < n; i++) s1 += char('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) s2 += char('a' + rnd(0, 1));
        string got = solve2(s1, s2), want = bruteDelete(s1, s2);
        check(got == want, "Code02 medium mismatch m=" + to_string(m));
    }
    // 3) 大边界 n = 10^6：只验证不变量（剩下的串里不再含 s2，且是原串子序列）
    {
        const int N = 1000000;
        string s1;
        s1.reserve(N);
        for (int i = 0; i < N; i++) s1 += char('a' + rnd(0, 1));
        string s2 = "abba";
        string got = solve2(s1, s2);
        check(got.find(s2) == string::npos, "Code02 big still contains s2");
        check(isSubsequence(got, s1), "Code02 big not subsequence");
    }
    // 4) 边界：m == 1，以及 s2 比 s1 长
    check(solve2("aaa", "a") == "", "Code02 m=1 all match");
    check(solve2("abab", "ab") == "", "Code02 repeated delete");
    check(solve2("abc", "abcd") == "abc", "Code02 s2 longer");
    check(solve2("aabbaa", "abba") == "aa", "Code02 bridge");
    cout << "[2] Code02_DeleteAgainAndAgain   pass\n";
}

// ============================================================
// 题目 3：二叉树中的链表  暴力 = 枚举每个起点往下逐层比
// ============================================================
static bool bruteDown(C3::TreeNode *cur, const vector<int> &a, int i) {
    if (i == (int) a.size()) return true;
    if (cur == nullptr) return false;
    if (cur->val != a[i]) return false;
    return bruteDown(cur->left, a, i + 1) || bruteDown(cur->right, a, i + 1);
}

static bool bruteSubPath(C3::TreeNode *root, const vector<int> &a) {
    if (root == nullptr) return false;
    if (bruteDown(root, a, 0)) return true;
    return bruteSubPath(root->left, a) || bruteSubPath(root->right, a);
}

static void freeTree(C3::TreeNode *r) {
    if (!r) return;
    freeTree(r->left);
    freeTree(r->right);
    delete r;
}

static C3::ListNode *makeList(const vector<int> &a) {
    C3::ListNode *head = nullptr;
    for (int i = (int) a.size() - 1; i >= 0; i--) head = new C3::ListNode(a[i], head);
    return head;
}

static void freeList(C3::ListNode *h) {
    while (h) { C3::ListNode *n = h->next; delete h; h = n; }
}

static void test3() {
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 12);
        int alpha = rnd(1, 3);
        // 按「每个点最多两个父亲候选」随机建树，保证是一棵真二叉树
        vector<C3::TreeNode *> pool;
        C3::TreeNode *root = new C3::TreeNode(rnd(1, alpha));
        pool.push_back(root);
        for (int i = 1; i < n; i++) {
            C3::TreeNode *node = new C3::TreeNode(rnd(1, alpha));
            // 先收集所有还有空孩子的节点，保证一定能挂上（不会死循环）
            vector<pair<C3::TreeNode *, int>> slots;
            for (C3::TreeNode *p : pool) {
                if (p->left == nullptr) slots.push_back({p, 0});
                if (p->right == nullptr) slots.push_back({p, 1});
            }
            auto [p, side] = slots[rnd(0, (int) slots.size() - 1)];
            if (side == 0) p->left = node; else p->right = node;
            pool.push_back(node);
        }
        int len = rnd(1, 4);
        vector<int> a(len);
        for (int i = 0; i < len; i++) a[i] = rnd(1, alpha);
        C3::ListNode *head = makeList(a);
        bool got = C3::isSubPath(head, root);
        bool want = bruteSubPath(root, a);
        check(got == want, "Code03 iter=" + to_string(iter) + " got=" + to_string(got) + " want=" + to_string(want));
        freeList(head);
        freeTree(root);
    }
    // 边界：空树 / 单节点
    {
        vector<int> a{1};
        C3::ListNode *h = makeList(a);
        check(!C3::isSubPath(h, nullptr), "Code03 empty tree");
        C3::TreeNode *one = new C3::TreeNode(1);
        check(C3::isSubPath(h, one), "Code03 single node match");
        C3::TreeNode *two = new C3::TreeNode(2);
        check(!C3::isSubPath(h, two), "Code03 single node mismatch");
        freeList(h);
        delete one;
        delete two;
    }
    // LeetCode 官方例子：树 [1,4,4,null,2,2,null,1,null,6,8,...]，链表 4->2->8 -> true
    {
        C3::TreeNode *root = new C3::TreeNode(1);
        root->left = new C3::TreeNode(4);
        root->right = new C3::TreeNode(4);
        root->left->right = new C3::TreeNode(2);
        root->left->right->left = new C3::TreeNode(1);
        root->right->left = new C3::TreeNode(2);
        root->right->left->left = new C3::TreeNode(6);
        root->right->left->right = new C3::TreeNode(8);
        root->right->left->right->left = new C3::TreeNode(1);
        root->right->left->right->right = new C3::TreeNode(3);
        C3::ListNode *h1 = makeList({4, 2, 8});
        C3::ListNode *h2 = makeList({1, 4, 2, 6});
        C3::ListNode *h3 = makeList({1, 4, 2, 6, 8});
        check(C3::isSubPath(h1, root), "Code03 example1");
        check(C3::isSubPath(h2, root), "Code03 example2");
        check(!C3::isSubPath(h3, root), "Code03 example3");
        freeList(h1); freeList(h2); freeList(h3);
        freeTree(root);
    }
    cout << "[3] Code03_LinkedListInBinaryTree  pass\n";
}

// ============================================================
// 题目 4：找到所有好字符串
// 暴力：在字母表 {'a'..'d'} 上枚举所有长度 n 的串
// 注意：为了让「区间内所有串都不出字母表」，测试里限定 s1、s2 只在末位不同
// ============================================================
static bool inRange(const string &x, const string &s1, const string &s2) {
    return x >= s1 && x <= s2;
}

static long long bruteGood(const string &s1, const string &s2, const string &evil) {
    int n = (int) s1.size();
    string x(n, 'a');
    if (evil.empty()) return 0;
    long long cnt = 0;
    function<void(int)> dfs = [&](int i) {
        if (i == n) {
            if (inRange(x, s1, s2) && x.find(evil) == string::npos) cnt++;
            return;
        }
        for (char c = 'a'; c <= 'd'; c++) {
            x[i] = c;
            dfs(i + 1);
        }
    };
    dfs(0);
    return cnt;
}

static void test4() {
    // 1) 小数据暴力对拍：s1 / s2 仅在最后一位不同，保证枚举空间覆盖完整
    for (int iter = 0; iter < 3000; iter++) {
        int n = rnd(1, 4);
        int alpha = 4;
        string s1, s2;
        for (int i = 0; i < n; i++) s1 += char('a' + rnd(0, alpha - 1));
        s2 = s1;
        if (n >= 1) {
            char lo = s1[n - 1];
            char hi = char('a' + rnd(0, alpha - 1));
            if (lo > hi) swap(lo, hi);
            s1[n - 1] = lo;
            s2[n - 1] = hi;
        }
        int m = rnd(1, 4);
        string evil;
        for (int i = 0; i < m; i++) evil += char('a' + rnd(0, alpha - 1));
        long long got = C4::findGoodStrings(n, s1, s2, evil);
        long long want = bruteGood(s1, s2, evil);
        check(got == want, "Code04 n=" + to_string(n) + " s1=" + s1 + " s2=" + s2 + " evil=" + evil +
                            " got=" + to_string(got) + " want=" + to_string(want));
    }
    // 2) 完全相同的区间（s1 == s2）
    for (int iter = 0; iter < 500; iter++) {
        int n = rnd(1, 5);
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rnd(0, 3));
        string evil;
        for (int i = 0, m = rnd(1, 3); i < m; i++) evil += char('a' + rnd(0, 3));
        long long got = C4::findGoodStrings(n, s, s, evil);
        long long want = (s.find(evil) == string::npos) ? 1 : 0;
        check(got == want, "Code04 same range s=" + s + " evil=" + evil);
    }
    // 3) LeetCode 官方例子
    check(C4::findGoodStrings(2, "aa", "da", "b") == 51, "Code04 example1");
    check(C4::findGoodStrings(8, "leetcode", "leetgoes", "leet") == 0, "Code04 example2");
    check(C4::findGoodStrings(2, "gx", "gz", "x") == 2, "Code04 example3");
    // 4) 大边界 n=500, evil 长 50：只检查值域和耗时（不发散）
    {
        string s1(500, 'a'), s2(500, 'z');
        string evil(50, 'a');
        int got = C4::findGoodStrings(500, s1, s2, evil);
        check(got >= 0 && got < C4::MOD, "Code04 big out of range");
        // 结果不应为 0：至少 "bbb...b" 是好字符串
        check(got > 0, "Code04 big should be positive");
    }
    cout << "[4] Code04_FindAllGoodStrings    pass\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    test1();
    test2();
    test3();
    test4();
    cout << "all pass\n";
    return 0;
}