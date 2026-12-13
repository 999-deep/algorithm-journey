// ============================================================
// 第 044 集【必备】前缀树原理和代码详解  ·  tests.cpp
// 对拍 + 边界检查：
//   1. Code01 Trie1 / Trie2 与暴力 map 三方对拍（随机 2 万次操作）
//   2. Code01 穷举 {a,b} 长度 1..4 的全部单词，插入后逐个前缀核对
//   3. Code02 静态数组版与暴力 map 对拍（随机 3 万次操作，含重复单词）
//   4. Code02 最大边界：单条长度 150000 的单词，节点数刚好顶到 MAXN，
//      再查、再删、再查，最后 clear 复用
//   5. 空串前缀 = 总单词数 这一不变量，三个实现都核对
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_TrieTree.cpp"
#include "Code02_TrieTree.cpp"

static int fails = 0;

static void expectEq(const string& what, long long got, long long want) {
    if (got != want) {
        cout << "FAIL " << what << " : got " << got << " want " << want << "\n";
        fails++;
    }
}

// ------------------------------------------------------------
// 暴力标准答案：map 存每个单词出现次数，前缀数就遍历一遍
// ------------------------------------------------------------
struct Brute {
    map<string, int> cnt;

    void insert(const string& w) {
        cnt[w]++;
    }

    void erase(const string& w) {
        auto it = cnt.find(w);
        if (it != cnt.end()) {
            if (--it->second == 0) {
                cnt.erase(it);
            }
        }
    }

    int countEq(const string& w) const {
        auto it = cnt.find(w);
        return it == cnt.end() ? 0 : it->second;
    }

    int countPre(const string& p) const {
        int s = 0;
        for (const auto& kv : cnt) {
            if (kv.first.size() >= p.size() && kv.first.compare(0, p.size(), p) == 0) {
                s += kv.second;
            }
        }
        return s;
    }

    int total() const {
        int s = 0;
        for (const auto& kv : cnt) {
            s += kv.second;
        }
        return s;
    }
};

static mt19937 rng(20261211u);

static string randWord(int maxLen, const string& alpha) {
    int len = 1 + (int) (rng() % maxLen);
    string s;
    for (int i = 0; i < len; i++) {
        s.push_back(alpha[rng() % alpha.size()]);
    }
    return s;
}

int main() {
    const string alpha = "abc";

    // ---------- 1. Code01 三方随机对拍 ----------
    {
        Code01_TrieTree::Trie1 t1;
        Code01_TrieTree::Trie2 t2;
        Brute b;
        for (int step = 0; step < 20000; step++) {
            int kind = (int) (rng() % 10);
            string w = randWord(6, alpha);
            if (kind < 5) {                 // 插入
                t1.insert(w);
                t2.insert(w);
                b.insert(w);
            } else if (kind < 7) {          // 删除（可能删不存在的）
                t1.erase(w);
                t2.erase(w);
                b.erase(w);
            } else if (kind < 9) {          // 查单词
                int want = b.countEq(w);
                expectEq("Trie1 countEq " + w, t1.countWordsEqualTo(w), want);
                expectEq("Trie2 countEq " + w, t2.countWordsEqualTo(w), want);
            } else {                        // 查前缀（含空串）
                string p = (rng() % 4 == 0) ? "" : w;
                int want = b.countPre(p);
                expectEq("Trie1 countPre [" + p + "]", t1.countWordsStartingWith(p), want);
                expectEq("Trie2 countPre [" + p + "]", t2.countWordsStartingWith(p), want);
            }
        }
        int tot = b.total();
        expectEq("Trie1 root pass", t1.countWordsStartingWith(""), tot);
        expectEq("Trie2 root pass", t2.countWordsStartingWith(""), tot);
        cout << "Code01 随机对拍 ok (20000 ops, 剩余单词总数 " << tot << ")\n";
    }

    // ---------- 2. Code01 穷举 {a,b} 长度 1..4 ----------
    {
        Code01_TrieTree::Trie1 t1;
        Code01_TrieTree::Trie2 t2;
        Brute b;
        vector<string> all;
        function<void(string)> gen = [&](string cur) {
            if (!cur.empty()) {
                all.push_back(cur);
                t1.insert(cur);
                t2.insert(cur);
                b.insert(cur);
                b.insert(cur);              // 每个单词插两次，测重复计数
                t1.insert(cur);
                t2.insert(cur);
            }
            if ((int) cur.size() == 4) {
                return;
            }
            gen(cur + "a");
            gen(cur + "b");
        };
        gen("");
        for (const string& w : all) {
            int want = b.countEq(w);
            expectEq("ex countEq " + w, t1.countWordsEqualTo(w), want);
            expectEq("ex countEq " + w, t2.countWordsEqualTo(w), want);
            // 该单词的每个前缀
            for (size_t len = 0; len <= w.size(); len++) {
                string p = w.substr(0, len);
                int wp = b.countPre(p);
                expectEq("ex countPre " + w + " [" + p + "]", t1.countWordsStartingWith(p), wp);
                expectEq("ex countPre " + w + " [" + p + "]", t2.countWordsStartingWith(p), wp);
            }
        }
        // 全部删一遍，树必须回到空
        for (const string& w : all) {
            for (int k = 0; k < 2; k++) {
                t1.erase(w);
                t2.erase(w);
                b.erase(w);
            }
        }
        expectEq("ex Trie1 清空后总数", t1.countWordsStartingWith(""), 0);
        expectEq("ex Trie2 清空后总数", t2.countWordsStartingWith(""), 0);
        expectEq("ex 暴力清空后总数", b.total(), 0);
        cout << "Code01 穷举 " << all.size() << " 个单词 ok\n";
    }

    // ---------- 3. Code02 随机对拍（含重复插入、重复删除） ----------
    {
        Code02_TrieTree::build();
        Brute b;
        for (int step = 0; step < 30000; step++) {
            int kind = (int) (rng() % 10);
            string w = randWord(5, alpha);
            if (kind < 5) {
                Code02_TrieTree::insert(w);
                b.insert(w);
            } else if (kind < 7) {
                Code02_TrieTree::deleteWord(w);
                b.erase(w);
            } else if (kind < 9) {
                expectEq("Code02 search " + w, Code02_TrieTree::search(w), b.countEq(w));
            } else {
                string p = (rng() % 4 == 0) ? "" : w;
                expectEq("Code02 prefixNumber [" + p + "]",
                         Code02_TrieTree::prefixNumber(p), b.countPre(p));
            }
        }
        expectEq("Code02 root pass", Code02_TrieTree::prefixNumber(""), b.total());
        Code02_TrieTree::clear();
        expectEq("Code02 clear 后 root pass", Code02_TrieTree::prefixNumber(""), 0);
        // clear 之后还能继续用
        Code02_TrieTree::build();
        Code02_TrieTree::insert("a");
        expectEq("Code02 clear 后复用", Code02_TrieTree::search("a"), 1);
        Code02_TrieTree::clear();
        cout << "Code02 随机对拍 ok (30000 ops)\n";
    }

    // ---------- 4. Code02 最大边界：一条 150000 的单词 ----------
    {
        Code02_TrieTree::build();
        string w(150000, 'a');
        Code02_TrieTree::insert(w);
        // 根 1 个 + 每个字符 1 个节点 = 150001，正好等于 MAXN
        expectEq("边界 cnt", Code02_TrieTree::cnt, Code02_TrieTree::MAXN);
        expectEq("边界 search", Code02_TrieTree::search(w), 1);
        expectEq("边界 prefix 全串", Code02_TrieTree::prefixNumber(w), 1);
        expectEq("边界 prefix 短一", Code02_TrieTree::prefixNumber(string(149999, 'a')), 1);
        expectEq("边界 prefix 过界", Code02_TrieTree::prefixNumber(string(150001, 'a')), 0);
        expectEq("边界 不存在词", Code02_TrieTree::search(string(149999, 'a')), 0);
        Code02_TrieTree::deleteWord(w);
        expectEq("边界 删除后 search", Code02_TrieTree::search(w), 0);
        expectEq("边界 删除后 prefix", Code02_TrieTree::prefixNumber(w), 0);
        expectEq("边界 删除后 root pass", Code02_TrieTree::prefixNumber(""), 0);
        Code02_TrieTree::clear();
        cout << "Code02 最大边界 150000 长度 ok\n";
    }

    // ---------- 5. 重复单词 + 只删一次的场景 ----------
    {
        Code02_TrieTree::build();
        Code02_TrieTree::insert("ab");
        Code02_TrieTree::insert("ab");
        Code02_TrieTree::insert("abc");
        expectEq("dup end(ab)", Code02_TrieTree::search("ab"), 2);
        expectEq("dup prefix(ab)", Code02_TrieTree::prefixNumber("ab"), 3);
        Code02_TrieTree::deleteWord("ab");
        expectEq("dup 删一次 end(ab)", Code02_TrieTree::search("ab"), 1);
        expectEq("dup 删一次 prefix(ab)", Code02_TrieTree::prefixNumber("ab"), 2);
        Code02_TrieTree::deleteWord("abc");
        expectEq("dup 删 abc 后 prefix(ab)", Code02_TrieTree::prefixNumber("ab"), 1);
        Code02_TrieTree::deleteWord("ab");
        expectEq("dup 删干净 prefix(ab)", Code02_TrieTree::prefixNumber("ab"), 0);
        expectEq("dup 删干净 root pass", Code02_TrieTree::prefixNumber(""), 0);
        Code02_TrieTree::clear();
        cout << "Code02 重复单词 ok\n";
    }

    if (fails != 0) {
        cout << "fails = " << fails << "\n";
        return 1;
    }
    cout << "all pass\n";
    return 0;
}