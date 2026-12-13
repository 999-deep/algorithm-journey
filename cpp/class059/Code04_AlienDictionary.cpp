// ============================================================
// 第 059 集【必备】建图、链式前向星、拓扑排序  ·  Code04_AlienDictionary
// 题目：火星词典（LeetCode 269 / 剑指 Offer II 114）
//   单词列表已按外星字母序排好，求这套字母序；无解返回空串，多解返回任意一个。
// 题目链接：https://leetcode.cn/problems/alien-dictionary/
// 测试链接(不需要会员) : https://leetcode.cn/problems/Jf1JuT/
// 原文件  ：src/class059/Code04_AlienDictionary.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code04_AlienDictionary.cpp
// 说明    ：LeetCode 模式，没有 main。提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 火星词典
// 现有一种使用英语字母的火星语言
// 这门语言的字母顺序对你来说是未知的。
// 给你一个来自这种外星语言字典的字符串列表 words
// words 中的字符串已经 按这门新语言的字母顺序进行了排序 。
// 如果这种说法是错误的，并且给出的 words 不能对应任何字母的顺序，则返回 ""
// 否则，返回一个按新语言规则的 字典递增顺序 排序的独特字符串
// 如果有多个解决方案，则返回其中任意一个
// words中的单词一定都是小写英文字母组成的

// 保留原 Java 类名
struct Code04_AlienDictionary {

    static string alienOrder(const vector<string>& words) {
        // 入度表，26种字符
        int indegree[26];
        fill(indegree, indegree + 26, -1);
        for (const string& w : words) {
            for (int i = 0; i < (int)w.length(); i++) {
                indegree[w[i] - 'a'] = 0;
            }
        }
        // 'a' -> 0
        // 'b' -> 1
        // 'z' -> 25
        // x -> x - 'a'
        vector<vector<int>> graph;
        for (int i = 0; i < 26; i++) {
            graph.push_back({});
        }
        for (int i = 0, j, len; i < (int)words.size() - 1; i++) {
            const string& cur = words[i];
            const string& next = words[i + 1];
            j = 0;
            len = (int)min(cur.length(), next.length());
            for (; j < len; j++) {
                if (cur[j] != next[j]) {
                    graph[cur[j] - 'a'].push_back(next[j] - 'a');
                    indegree[next[j] - 'a']++;
                    break;
                }
            }
            if (j < (int)cur.length() && j == (int)next.length()) {
                return "";
            }
        }
        int queue_[26];
        int l = 0, r = 0;
        int kinds = 0;
        for (int i = 0; i < 26; i++) {
            if (indegree[i] != -1) {
                kinds++;
            }
            if (indegree[i] == 0) {
                queue_[r++] = i;
            }
        }
        string ans;
        while (l < r) {
            int cur = queue_[l++];
            ans.push_back((char)(cur + 'a'));
            for (int next : graph[cur]) {
                if (--indegree[next] == 0) {
                    queue_[r++] = next;
                }
            }
        }
        return (int)ans.length() == kinds ? ans : "";
    }
};