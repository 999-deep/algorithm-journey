// ============================================================
// 第 062 集【必备】宽度优先遍历及其扩展  ·  Code02_StickersToSpellWord
// 题目：贴纸拼词（LeetCode 691）
//   给定 n 种贴纸（每张可切出任意字母，且每种无限张）和目标串 target，
//   求拼出 target 需要的最少贴纸数，拼不出来返回 -1。
// 题目链接：https://leetcode.cn/problems/stickers-to-spell-word/
// 原文件  ：src/class062/Code02_StickersToSpellWord.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_StickersToSpellWord.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 贴纸拼词
// 我们有 n 种不同的贴纸。每个贴纸上都有一个小写的英文单词。
// 您想要拼写出给定的字符串 target ，方法是从收集的贴纸中切割单个字母并重新排列它们
// 如果你愿意，你可以多次使用每个贴纸，每个贴纸的数量是无限的。
// 返回你需要拼出 target 的最小贴纸数量。如果任务不可能，则返回 -1
// 注意：在所有的测试用例中，所有的单词都是从 1000 个最常见的美国英语单词中随机选择的
// 并且 target 被选择为两个随机单词的连接。
// 测试链接 : https://leetcode.cn/problems/stickers-to-spell-word/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_StickersToSpellWord {

    // 原版是 String queue[MAXN]（MAXN = 401）的定长数组：
    // 这里换成 vector 动态扩容，语义完全相同，且状态数超过 400 时也不会越界
    // （原版靠「所有单词都来自 1000 个常用词」保证状态数不会太多，属于题面约定，不是算法保证）
    static const int MAXN = 401;

    inline static vector<string> queue;

    inline static int l, r;

    // 下标0 -> a
    // 下标1 -> b
    // 下标2 -> c
    // ...
    // 下标25 -> z
    inline static vector<vector<string>> graph;

    inline static unordered_set<string> visited;

    // 宽度优先遍历的解法
    // 也可以使用动态规划
    // 后续课程会有动态规划专题讲解
    static int minStickers(vector<string>& stickers, string target) {
        // 原版用 static 代码块建好 26 个桶，这里第一次调用时补上
        if ((int)graph.size() < 26) {
            graph.assign(26, vector<string>());
        }
        for (int i = 0; i < 26; i++) {
            graph[i].clear();
        }
        visited.clear();
        for (const string& s0 : stickers) {
            string str = sort(s0);
            for (int i = 0; i < (int)str.length(); i++) {
                if (i == 0 || str[i] != str[i - 1]) {
                    graph[str[i] - 'a'].push_back(str);
                }
            }
        }
        target = sort(target);
        visited.insert(target);
        l = r = 0;
        queue.clear();
        queue.push_back(target);
        r++;
        int level = 1;
        // 使用队列的形式是整层弹出
        while (l < r) {
            int size = r - l;
            for (int i = 0; i < size; i++) {
                string cur = queue[l++];
                for (const string& s : graph[cur[0] - 'a']) {
                    string nxt = next(cur, s);
                    if (nxt.empty()) {
                        return level;
                    } else if (!visited.count(nxt)) {
                        visited.insert(nxt);
                        queue.push_back(nxt);
                        r++;
                    }
                }
            }
            level++;
        }
        return -1;
    }

    static string sort(string str) {
        // Java 是 Arrays.sort(char[])；这里直接排 string 的字符
        std::sort(str.begin(), str.end());
        return str;
    }

    // t、s 都已升序：走一遍归并式的双指针，把 t 里被 s 消耗掉的字符剔除
    static string next(const string& t, const string& s) {
        string builder;
        for (int i = 0, j = 0; i < (int)t.length();) {
            if (j == (int)s.length()) {
                builder.push_back(t[i++]);
            } else {
                if (t[i] < s[j]) {
                    builder.push_back(t[i++]);
                } else if (t[i] > s[j]) {
                    j++;
                } else {
                    i++;
                    j++;
                }
            }
        }
        return builder;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<string> stickers(n);
    for (int i = 0; i < n; i++) cin >> stickers[i];
    string target;
    cin >> target;
    cout << Code02_StickersToSpellWord::minStickers(stickers, target) << "\n";
    return 0;
}
#endif