// ============================================================
// 第 067 集【必备】从递归入手二维动态规划  ·  Code02_WordSearch
// 题目：单词搜索（LeetCode 79）
//   给定 m x n 字符网格 board 和字符串 word，判断 word 是否存在于网格中；
//   单词按字母顺序由水平/垂直相邻单元格构成，同一单元格不可重复使用。
// 题目链接：https://leetcode.cn/problems/word-search/
// 原文件  ：src/class067/Code02_WordSearch.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_WordSearch.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           本体是「带路径的递归」，无法改成动态规划，本集用它做反例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 单词搜索（无法改成动态规划）
// 给定一个 m x n 二维字符网格 board 和一个字符串单词 word
// 如果 word 存在于网格中，返回 true ；否则，返回 false 。
// 单词必须按照字母顺序，通过相邻的单元格内的字母构成
// 其中"相邻"单元格是那些水平相邻或垂直相邻的单元格
// 同一个单元格内的字母不允许被重复使用
// 测试链接 : https://leetcode.cn/problems/word-search/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_WordSearch {

    static bool exist(vector<vector<char>>& board, string word) {
        vector<char> w(word.begin(), word.end());
        for (int i = 0; i < (int)board.size(); i++) {
            for (int j = 0; j < (int)board[0].size(); j++) {
                if (f(board, i, j, w, 0)) {
                    return true;
                }
            }
        }
        return false;
    }

    // 因为board会改其中的字符
    // 用来标记哪些字符无法再用
    // 带路径的递归无法改成动态规划或者说没必要
    // 从(i,j)出发，来到w[k]，请问后续能不能把word走出来w[k...]
    static bool f(vector<vector<char>>& b, int i, int j, vector<char>& w, int k) {
        if (k == (int)w.size()) {
            return true;
        }
        if (i < 0 || i == (int)b.size() || j < 0 || j == (int)b[0].size() || b[i][j] != w[k]) {
            return false;
        }
        // 不越界，b[i][j] == w[k]
        // 注意：原 Java 用 char 的 0 值标记「已用过」，C++ 的 char 0 同样是 '\0'，语义一致
        char tmp = b[i][j];
        b[i][j] = 0;
        bool ans = f(b, i - 1, j, w, k + 1)
                || f(b, i + 1, j, w, k + 1)
                || f(b, i, j - 1, w, k + 1)
                || f(b, i, j + 1, w, k + 1);
        b[i][j] = tmp;
        return ans;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：n m，然后 n 行每行 m 个字符（无空格），最后一行 word
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<char>> board(n, vector<char>(m));
    for (int i = 0; i < n; i++) {
        string row;
        cin >> row;
        for (int j = 0; j < m; j++) {
            board[i][j] = row[j];
        }
    }
    string word;
    cin >> word;
    cout << (Code02_WordSearch::exist(board, word) ? "true" : "false") << "\n";
    return 0;
}
#endif