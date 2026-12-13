// ============================================================
// 第 044 集【必备】前缀树原理和代码详解  ·  Code01_TrieTree
// 题目：实现前缀树 II（插入、删除、查单词出现次数、查前缀单词数）
//   维护一个字符串集合，支持 insert / erase / countWordsEqualTo /
//   countWordsStartingWith 四种操作。
// 题目链接：https://leetcode.cn/problems/implement-trie-ii-prefix-tree/
// 原文件  ：src/class044/Code01_TrieTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_TrieTree.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把类名 Trie1 / Trie2 改成 Trie，
//           构造方法改成 Trie()（原 java 注释已写明）。
//           两个版本：Trie1 的路是数组（26 个孩子），
//                     Trie2 的路是哈希表（适合字符集大的场景）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 用类描述实现前缀树。不推荐！
// 保留原 Java 类名
struct Code01_TrieTree {

    // 路是数组实现的
    // 提交时把类名、构造方法改为Trie
    struct Trie1 {

        struct TrieNode {
            int pass;
            int end;
            TrieNode* nexts[26];

            TrieNode() : pass(0), end(0) {
                // 原 java: nexts = new TrieNode[26]，元素默认 null
                for (int i = 0; i < 26; i++) {
                    nexts[i] = nullptr;
                }
            }
        };

        // 原 java 是 private，这里放开只为方便 tests.cpp 检查结构；
        // 语义上和 private 一样，外部不要直接改它。
        TrieNode* root;

        Trie1() {
            root = new TrieNode();
        }

        void insert(const string& word) {
            TrieNode* node = root;
            node->pass++;
            for (int i = 0, path; i < (int) word.length(); i++) { // 从左往右遍历字符
                path = word[i] - 'a'; // 由字符，对应成走向哪条路
                if (node->nexts[path] == nullptr) {
                    node->nexts[path] = new TrieNode();
                }
                node = node->nexts[path];
                node->pass++;
            }
            node->end++;
        }

        // 如果之前word插入过前缀树，那么此时删掉一次
        // 如果之前word没有插入过前缀树，那么什么也不做
        void erase(const string& word) {
            if (countWordsEqualTo(word) > 0) {
                TrieNode* node = root;
                node->pass--;
                for (int i = 0, path; i < (int) word.length(); i++) {
                    path = word[i] - 'a';
                    if (--node->nexts[path]->pass == 0) {
                        // 原 java 把整棵子树的引用置 null 交给 GC；
                        // C++ 里先回收整棵子树再置空，避免内存泄漏。
                        destroy(node->nexts[path]);
                        node->nexts[path] = nullptr;
                        return;
                    }
                    node = node->nexts[path];
                }
                node->end--;
            }
        }

        // 查询前缀树里，word单词出现了几次
        int countWordsEqualTo(const string& word) {
            TrieNode* node = root;
            for (int i = 0, path; i < (int) word.length(); i++) {
                path = word[i] - 'a';
                if (node->nexts[path] == nullptr) {
                    return 0;
                }
                node = node->nexts[path];
            }
            return node->end;
        }

        // 查询前缀树里，有多少单词以pre做前缀
        int countWordsStartingWith(const string& pre) {
            TrieNode* node = root;
            for (int i = 0, path; i < (int) pre.length(); i++) {
                path = pre[i] - 'a';
                if (node->nexts[path] == nullptr) {
                    return 0;
                }
                node = node->nexts[path];
            }
            return node->pass;
        }

        // 析构时整棵释放（java 无此步骤，交给 GC）
        ~Trie1() {
            destroy(root);
        }

    private:
        static void destroy(TrieNode* node) {
            if (node == nullptr) {
                return;
            }
            for (int i = 0; i < 26; i++) {
                destroy(node->nexts[i]);
            }
            delete node;
        }
    };

    // 路是哈希表实现的
    // 提交时把类名、构造方法改为Trie
    struct Trie2 {

        struct TrieNode {
            int pass;
            int end;
            unordered_map<int, TrieNode*> nexts;

            TrieNode() : pass(0), end(0) {}
        };

        TrieNode* root;

        Trie2() {
            root = new TrieNode();
        }

        void insert(const string& word) {
            TrieNode* node = root;
            node->pass++;
            for (int i = 0, path; i < (int) word.length(); i++) { // 从左往右遍历字符
                path = (unsigned char) word[i]; // 原 java 存的是 char 的码值
                if (node->nexts.find(path) == node->nexts.end()) {
                    node->nexts[path] = new TrieNode();
                }
                node = node->nexts[path];
                node->pass++;
            }
            node->end++;
        }

        void erase(const string& word) {
            if (countWordsEqualTo(word) > 0) {
                TrieNode* node = root;
                TrieNode* next;
                node->pass--;
                for (int i = 0, path; i < (int) word.length(); i++) {
                    path = (unsigned char) word[i];
                    next = node->nexts[path];
                    if (--next->pass == 0) {
                        destroy(next);
                        node->nexts.erase(path);
                        return;
                    }
                    node = next;
                }
                node->end--;
            }
        }

        int countWordsEqualTo(const string& word) {
            TrieNode* node = root;
            for (int i = 0, path; i < (int) word.length(); i++) {
                path = (unsigned char) word[i];
                if (node->nexts.find(path) == node->nexts.end()) {
                    return 0;
                }
                node = node->nexts[path];
            }
            return node->end;
        }

        int countWordsStartingWith(const string& pre) {
            TrieNode* node = root;
            for (int i = 0, path; i < (int) pre.length(); i++) {
                path = (unsigned char) pre[i];
                if (node->nexts.find(path) == node->nexts.end()) {
                    return 0;
                }
                node = node->nexts[path];
            }
            return node->pass;
        }

        ~Trie2() {
            destroy(root);
        }

    private:
        static void destroy(TrieNode* node) {
            if (node == nullptr) {
                return;
            }
            for (auto& kv : node->nexts) {
                destroy(kv.second);
            }
            delete node;
        }
    };
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式，本题没有标准输入输出。
    // 这里给一个最小的自测，方便单独运行看效果。
    Code01_TrieTree::Trie1 t1;
    t1.insert("apple");
    t1.insert("apple");
    t1.insert("app");
    cout << t1.countWordsEqualTo("apple") << "\n";      // 2
    cout << t1.countWordsStartingWith("app") << "\n";   // 3
    t1.erase("apple");
    cout << t1.countWordsEqualTo("apple") << "\n";      // 1
    cout << t1.countWordsStartingWith("app") << "\n";   // 2

    Code01_TrieTree::Trie2 t2;
    t2.insert("apple");
    t2.insert("apple");
    t2.insert("app");
    cout << t2.countWordsEqualTo("apple") << "\n";      // 2
    cout << t2.countWordsStartingWith("app") << "\n";   // 3
    t2.erase("apple");
    cout << t2.countWordsEqualTo("apple") << "\n";      // 1
    cout << t2.countWordsStartingWith("app") << "\n";   // 2
    return 0;
}
#endif