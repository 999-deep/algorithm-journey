// ============================================================
// 第 045 集【必备】前缀树的相关题目  ·  Code03_WordSearchII
// 题目：单词搜索 II
//   给 m x n 字符网格 board 和字符串列表 words，返回所有能在网格中按
//   水平/垂直相邻格子拼出的单词；同一格在一个单词里不许重复使用。
// 题目链接：https://leetcode.cn/problems/word-search-ii/
// 原文件  ：src/class045/Code03_WordSearchII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_WordSearchII.cpp -o Code03
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution。
//           C++ 的 string 没有 null，原 java 用 end[t] != null 判「此处是否有词」，
//           这里补一个 bool hasEnd[] 当标记位，其余逻辑完全照搬。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_WordSearchII {

    static vector<string> findWords(vector<vector<char>>& board,
                                    const vector<string>& words) {
        build(words);
        vector<string> ans;
        for (int i = 0; i < (int)board.size(); i++) {
            for (int j = 0; j < (int)board[0].size(); j++) {
                dfs(board, i, j, 1, ans);
            }
        }
        clear();
        return ans;
    }

    // board : 二维网格
    // i,j : 此时来到的格子位置，i行、j列
    // t : 前缀树的编号
    // vector<string> ans : 收集到了哪些字符串，都放入ans
    // 返回值 : 收集到了几个字符串
    static int dfs(vector<vector<char>>& board, int i, int j, int t,
                   vector<string>& ans) {
        // 越界 或者 走了回头路，直接返回0
        if (i < 0 || i == (int)board.size() || j < 0 || j == (int)board[0].size()
            || board[i][j] == 0) {
            return 0;
        }
        // 不越界 且 不是回头路
        // 用tmp记录当前字符
        char tmp = board[i][j];
        // 路的编号
        // a -> 0
        // b -> 1
        // ...
        // z -> 25
        int road = tmp - 'a';
        t = tree[t][road];
        if (pass[t] == 0) {
            return 0;
        }
        // i，j位置有必要来
        // fix ：从当前i，j位置出发，一共收集到了几个字符串
        int fix = 0;
        if (hasEnd[t]) {
            fix++;
            ans.push_back(end[t]);
            end[t].clear();          // 原 java: end[t] = null（去重）
            hasEnd[t] = false;
        }
        // 把i，j位置的字符，改成0，后续的过程，是不可以再来到i，j位置的！
        board[i][j] = 0;
        fix += dfs(board, i - 1, j, t, ans);
        fix += dfs(board, i + 1, j, t, ans);
        fix += dfs(board, i, j - 1, t, ans);
        fix += dfs(board, i, j + 1, t, ans);
        pass[t] -= fix;
        board[i][j] = tmp;
        return fix;
    }

    static const int MAXN = 10001;

    inline static int tree[MAXN][26];
    inline static int pass[MAXN];
    inline static string end[MAXN];      // 原 java: String[] end
    inline static bool hasEnd[MAXN];     // 代替 java 的 end[t] != null
    inline static int cnt;

    static void build(const vector<string>& words) {
        cnt = 1;
        for (const string& word : words) {
            int cur = 1;
            pass[cur]++;
            for (int i = 0, p; i < (int)word.size(); i++) {
                p = word[i] - 'a';
                if (tree[cur][p] == 0) {
                    tree[cur][p] = ++cnt;
                }
                cur = tree[cur][p];
                pass[cur]++;
            }
            end[cur] = word;
            hasEnd[cur] = true;
        }
    }

    static void clear() {
        for (int i = 1; i <= cnt; i++) {
            memset(tree[i], 0, sizeof(tree[i]));   // 原 java: Arrays.fill(tree[i], 0)
            pass[i] = 0;
            end[i].clear();
            hasEnd[i] = false;
        }
    }
};

#ifndef NO_MAIN
int main() {
    vector<vector<char>> board = {
        {'o', 'a', 'a', 'n'},
        {'e', 't', 'a', 'e'},
        {'i', 'h', 'k', 'r'},
        {'i', 'f', 'l', 'v'}
    };
    vector<string> words = {"oath", "pea", "eat", "rain", "oath"};
    vector<string> ans = Code03_WordSearchII::findWords(board, words);
    for (const string& s : ans) {
        cout << s << '\n';
    }
    return 0;
}
#endif