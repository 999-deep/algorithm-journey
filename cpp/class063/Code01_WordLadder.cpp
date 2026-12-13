// ============================================================
// 第 063 集【必备】双向广搜  ·  Code01_WordLadder
// 题目：单词接龙（Word Ladder）
//   字典 wordList 中从单词 beginWord 和 endWord 的 转换序列
//   是一个按下述规格形成的序列 beginWord -> s1 -> s2 -> ... -> sk ：
//   每一对相邻的单词只差一个字母。
//   对于 1 <= i <= k 时，每个 si 都在 wordList 中
//   注意，beginWord 不需要在 wordList 中。sk == endWord
//   给你两个单词 beginWord 和 endWord 和一个字典 wordList
//   返回 从 beginWord 到 endWord 的 最短转换序列 中的 单词数目
//   如果不存在这样的转换序列，返回 0 。
// 题目链接：https://leetcode.cn/problems/word-ladder/
// 原文件  ：src/class063/Code01_WordLadder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_WordLadder.cpp -o Code01
// 提交 LeetCode 时把结构体名 Code01_WordLadder 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_WordLadder {

    // 双向广搜：从 begin 和 end 两头同时扩展，每次扩展数量少的一侧
    static int ladderLength(const string& begin, const string& end, const vector<string>& wordList) {
        // 总词表
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.count(end)) {
            return 0;
        }
        // 数量小的一侧
        unordered_set<string> smallLevel;
        // 数量大的一侧
        unordered_set<string> bigLevel;
        // 由数量小的一侧，所扩展出的下一层列表
        unordered_set<string> nextLevel;
        smallLevel.insert(begin);
        bigLevel.insert(end);
        for (int len = 2; !smallLevel.empty(); len++) {
            for (const string& w : smallLevel) {
                // 从小侧扩展
                string word = w;
                for (size_t j = 0; j < word.size(); j++) {
                    // 每一位字符都试
                    char old = word[j];
                    for (char change = 'a'; change <= 'z'; change++) {
                        // 每一位字符都从a到z换一遍
                        if (change != old) {
                            word[j] = change;
                            if (bigLevel.count(word)) {
                                return len;
                            }
                            if (dict.count(word)) {
                                dict.erase(word);
                                nextLevel.insert(word);
                            }
                        }
                    }
                    word[j] = old;
                }
            }
            if (nextLevel.size() <= bigLevel.size()) {
                unordered_set<string> tmp = smallLevel;
                smallLevel = nextLevel;
                nextLevel = tmp;
            } else {
                unordered_set<string> tmp = smallLevel;
                smallLevel = bigLevel;
                bigLevel = nextLevel;
                nextLevel = tmp;
            }
            nextLevel.clear();
        }
        return 0;
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code01 是 LeetCode 模式，没有原 main；
    // 这里给一个便于本地手测的输入格式：
    //   begin end k / 然后 k 行单词
    // 输出最短转换序列的单词数。
    string begin, end;
    if (!(cin >> begin >> end)) {
        return 0;
    }
    int k;
    cin >> k;
    vector<string> wordList(k);
    for (int i = 0; i < k; i++) {
        cin >> wordList[i];
    }
    cout << Code01_WordLadder::ladderLength(begin, end, wordList) << "\n";
    return 0;
}
#endif