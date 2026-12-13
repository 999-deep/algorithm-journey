// ============================================================
// 第 062 集【必备】宽度优先遍历及其扩展  ·  Code06_WordLadderII
// 题目：单词接龙 II（LeetCode 126）
//   给定 beginWord、endWord 和字典 wordList，每次只改一个字母，
//   求所有从 beginWord 到 endWord 的最短转换序列。
// 题目链接：https://leetcode.cn/problems/word-ladder-ii/
// 原文件  ：src/class062/Code06_WordLadderII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_WordLadderII.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           BFS 按层建反向图 + DFS 从 endWord 倒着收路径。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 单词接龙 II
// 按字典 wordList 完成从单词 beginWord 到单词 endWord 转化
// 一个表示此过程的 转换序列 是形式上像
// beginWord -> s1 -> s2 -> ... -> sk 这样的单词序列，并满足：
// 每对相邻的单词之间仅有单个字母不同
// 转换过程中的每个单词 si（1 <= i <= k）必须是字典 wordList 中的单词
// 注意，beginWord 不必是字典 wordList 中的单词
// sk == endWord
// 给你两个单词 beginWord 和 endWord ，以及一个字典 wordList
// 请你找出并返回所有从 beginWord 到 endWord 的 最短转换序列
// 如果不存在这样的转换序列，返回一个空列表
// 每个序列都应该以单词列表 [beginWord, s1, s2, ..., sk] 的形式返回
// 测试链接 : https://leetcode.cn/problems/word-ladder-ii/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code06_WordLadderII {

    // 单词表 ： list -> hashSet
    inline static unordered_set<string> dict;

    inline static unordered_set<string> curLevel;

    inline static unordered_set<string> nextLevel;

    // 反向图
    inline static unordered_map<string, vector<string>> graph;

    // 记录路径，当生成一条有效路的时候，拷贝进ans！
    inline static list<string> path;

    inline static vector<vector<string>> ans;

    static void build(vector<string>& wordList) {
        dict = unordered_set<string>(wordList.begin(), wordList.end());
        graph.clear();
        ans.clear();
        curLevel.clear();
        nextLevel.clear();
    }

    static vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        build(wordList);
        if (!dict.count(endWord)) {
            return ans;
        }
        if (bfs(beginWord, endWord)) {
            dfs(endWord, beginWord);
        }
        return ans;
    }

    // begin -> end ，一层层bfs去，建图
    // 返回值：真的能找到end，返回true；false
    static bool bfs(const string& begin, const string& end) {
        bool find = false;
        curLevel.insert(begin);
        while (!curLevel.empty()) {
            // Java: dict.removeAll(curLevel)
            // 本层词从词表里删掉，保证每个词只被扩展一次、且只连向上一层
            for (const string& word : curLevel) {
                dict.erase(word);
            }
            for (const string& word : curLevel) {
                // word : 去扩
                // 每个位置，字符a~z，换一遍！检查在词表中是否存在
                // 避免，加工出自己
                string w = word;
                for (int i = 0; i < (int)w.length(); i++) {
                    char old = w[i];
                    for (char ch = 'a'; ch <= 'z'; ch++) {
                        w[i] = ch;
                        // Java 这里是 String.valueOf(w)，即当前这份字符数组的快照
                        string str = w;
                        if (dict.count(str) && str != word) {
                            if (str == end) {
                                find = true;
                            }
                            graph[str].push_back(word);
                            nextLevel.insert(str);
                        }
                    }
                    w[i] = old;
                }
            }
            if (find) {
                return true;
            } else {
                swap(curLevel, nextLevel);
                nextLevel.clear();
            }
        }
        return false;
    }

    static void dfs(const string& word, const string& aim) {
        path.push_front(word);
        if (word == aim) {
            ans.push_back(vector<string>(path.begin(), path.end()));
        } else if (graph.count(word)) {
            for (const string& nxt : graph[word]) {
                dfs(nxt, aim);
            }
        }
        path.pop_front();
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<string> wordList(n);
    for (int i = 0; i < n; i++) cin >> wordList[i];
    string beginWord, endWord;
    cin >> beginWord >> endWord;
    vector<vector<string>> res = Code06_WordLadderII::findLadders(beginWord, endWord, wordList);
    cout << res.size() << "\n";
    for (const vector<string>& p : res) {
        for (int i = 0; i < (int)p.size(); i++) {
            cout << p[i] << " \n"[i + 1 == (int)p.size()];
        }
    }
    return 0;
}
#endif