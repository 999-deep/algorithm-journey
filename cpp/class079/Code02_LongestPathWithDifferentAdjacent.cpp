// ============================================================
// 079【必备】树型dp-下  ·  Code02_LongestPathWithDifferentAdjacent
// 题目：相邻字符不同的最长路径
//   树根是 0，parent[i] 给出每个点的父亲，s[i] 是点 i 的字符
//   求路径上任意一对相邻节点字符都不相同的最长路径长度（节点数）
// 题目链接：https://leetcode.cn/problems/longest-path-with-different-adjacent-characters/
// 原文件  ：src/class079/Code02_LongestPathWithDifferentAdjacent.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LongestPathWithDifferentAdjacent.cpp -o Code02
// 提交 LeetCode 时把类名 Code02_LongestPathWithDifferentAdjacent 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_LongestPathWithDifferentAdjacent {

    static int longestPath(vector<int>& parent, const string& str) {
        int n = (int)parent.size();
        vector<char> s(str.begin(), str.end());   // 对应 Java 的 str.toCharArray()
        vector<vector<int>> graph(n);
        for (int i = 1; i < n; i++) {
            graph[parent[i]].push_back(i);
        }
        return f(s, graph, 0).maxPath;
    }

    struct Info {
        int maxPathFromHead; // 一定要从头节点出发的情况下，相邻字符不等的最长路径长度
        int maxPath; // 整棵树上，相邻字符不等的最长路径长度

        Info(int a, int b) : maxPathFromHead(a), maxPath(b) {}
    };

    static Info f(const vector<char>& s, const vector<vector<int>>& graph, int u) {
        if (graph[u].empty()) {
            // u节点是叶
            return Info(1, 1);
        }
        int max1 = 0; // 下方最长链
        int max2 = 0; // 下方次长链
        int maxPath = 1;
        for (int v : graph[u]) {
            Info nextInfo = f(s, graph, v);
            maxPath = max(maxPath, nextInfo.maxPath);
            if (s[u] != s[v]) {
                if (nextInfo.maxPathFromHead > max1) {
                    max2 = max1;
                    max1 = nextInfo.maxPathFromHead;
                } else if (nextInfo.maxPathFromHead > max2) {
                    max2 = nextInfo.maxPathFromHead;
                }
            }
        }
        int maxPathFromHead = max1 + 1;
        maxPath = max(maxPath, max1 + max2 + 1);
        return Info(maxPathFromHead, maxPath);
    }
};

#ifndef NO_MAIN
// 输入：n，parent[0..n-1]（parent[0] = -1），字符串 s
int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        vector<int> parent(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &parent[i]);
        }
        vector<char> buf(n + 2);
        scanf("%s", buf.data());
        string s(buf.data());
        printf("%d\n", Code02_LongestPathWithDifferentAdjacent::longestPath(parent, s));
    }
    return 0;
}
#endif