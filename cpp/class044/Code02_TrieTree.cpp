// ============================================================
// 第 044 集【必备】前缀树原理和代码详解  ·  Code02_TrieTree
// 题目：前缀树（牛客）—— 插入、删除、查单词、查前缀单词数
//   第一行 m 表示操作数；之后每行 "op word"：
//     1 插入 word，2 删除 word，3 查询 word 是否存在（YES/NO），
//     4 查询有多少单词以 word 为前缀。
// 题目链接：https://www.nowcoder.com/practice/7f8a8553ddbf4eaab749ec988726702b
// 原文件  ：src/class044/Code02_TrieTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TrieTree.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 "Main" 可以直接通过。
//           用固定数组实现前缀树，空间使用是静态的。推荐！
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TrieTree {

    // 如果将来增加了数据量，就改大这个值
    // 原 java 是 public static int，可以运行期赋值；
    // C++ 要用它做数组维度，必须是编译期常量，所以写成 static const int。
    static const int MAXN = 150001;

    inline static int tree[MAXN][26];

    // 原 java 字段名就是 end；C++ 里作为类成员可以叫 end，成员函数内不会被 std::end 抢走
    inline static int end[MAXN];

    inline static int pass[MAXN];

    inline static int cnt;

    static void build() {
        cnt = 1;
    }

    static void insert(const string& word) {
        int cur = 1;
        pass[cur]++;
        for (int i = 0, path; i < (int) word.length(); i++) {
            path = word[i] - 'a';
            if (tree[cur][path] == 0) {
                tree[cur][path] = ++cnt;
            }
            cur = tree[cur][path];
            pass[cur]++;
        }
        end[cur]++;
    }

    static int search(const string& word) {
        int cur = 1;
        for (int i = 0, path; i < (int) word.length(); i++) {
            path = word[i] - 'a';
            if (tree[cur][path] == 0) {
                return 0;
            }
            cur = tree[cur][path];
        }
        return end[cur];
    }

    static int prefixNumber(const string& pre) {
        int cur = 1;
        for (int i = 0, path; i < (int) pre.length(); i++) {
            path = pre[i] - 'a';
            if (tree[cur][path] == 0) {
                return 0;
            }
            cur = tree[cur][path];
        }
        return pass[cur];
    }

    // 原方法名是 delete，它是 C++ 关键字不能当函数名，这里改名 deleteWord
    static void deleteWord(const string& word) {
        if (search(word) > 0) {
            int cur = 1;
            // 下面这一行代码，讲课的时候没加
            // 本题不会用到pass[1]的信息，所以加不加都可以，不过正确的写法是加上
            pass[cur]--;
            for (int i = 0, path; i < (int) word.length(); i++) {
                path = word[i] - 'a';
                if (--pass[tree[cur][path]] == 0) {
                    tree[cur][path] = 0;
                    return;
                }
                cur = tree[cur][path];
            }
            end[cur]--;
        }
    }

    static void clear() {
        for (int i = 1; i <= cnt; i++) {
            // 原 java: Arrays.fill(tree[i], 0)
            memset(tree[i], 0, sizeof(tree[i]));
            end[i] = 0;
            pass[i] = 0;
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 用 BufferedReader + PrintWriter，这里用 cin/cout 关同步
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        Code02_TrieTree::build();
        int m = stoi(line);
        for (int i = 1; i <= m; i++) {
            getline(cin, line);
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            istringstream iss(line);
            int op = 0;
            string word;
            iss >> op >> word;
            if (op == 1) {
                Code02_TrieTree::insert(word);
            } else if (op == 2) {
                Code02_TrieTree::deleteWord(word);
            } else if (op == 3) {
                cout << (Code02_TrieTree::search(word) > 0 ? "YES" : "NO") << "\n";
            } else if (op == 4) {
                cout << Code02_TrieTree::prefixNumber(word) << "\n";
            }
        }
        Code02_TrieTree::clear();
    }
    cout.flush();
    return 0;
}
#endif