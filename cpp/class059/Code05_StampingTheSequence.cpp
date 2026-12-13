// ============================================================
// 第 059 集【必备】建图、链式前向星、拓扑排序  ·  Code05_StampingTheSequence
// 题目：戳印序列（LeetCode 936）
//   初始序列是 n 个 '?'，每次把印章 stamp 完全盖在序列内（覆盖对应位置）。
//   返回每回合印章最左字符对齐的下标序列，使最终得到 target；做不到返回空数组。
// 题目链接：https://leetcode.cn/problems/stamping-the-sequence/
// 原文件  ：src/class059/Code05_StampingTheSequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code05_StampingTheSequence.cpp
// 说明    ：LeetCode 模式，没有 main。提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 戳印序列
// 你想最终得到"abcbc"，认为初始序列为"?????"。印章是"abc"
// 那么可以先用印章盖出"??abc"的状态，
// 然后用印章最左字符和序列的0位置对齐，就盖出了"abcbc"
// 这个过程中，"??abc"中的a字符，被印章中的c字符覆盖了
// 每次盖章的时候，印章必须完全盖在序列内
// 给定一个字符串target是最终的目标，长度为n，认为初始序列为n个'?'
// 给定一个印章字符串stamp，目标是最终盖出target
// 但是印章的使用次数必须在10*n次以内
// 返回一个数组，该数组由每个回合中被印下的最左边字母的索引组成
// 上面的例子返回[2,0]，表示印章最左字符依次和序列2位置、序列0位置对齐盖下去，就得到了target
// 如果不能在10*n次内印出序列，就返回一个空数组

// 保留原 Java 类名
struct Code05_StampingTheSequence {

    static vector<int> movesToStamp(const string& stamp, const string& target) {
        const string& s = stamp;
        const string& t = target;
        int m = (int)s.length();
        int n = (int)t.length();
        vector<int> indegree(n - m + 1, m);
        vector<vector<int>> graph;
        for (int i = 0; i < n; i++) {
            graph.push_back({});
        }
        vector<int> queue_(n - m + 1, 0);
        int l = 0, r = 0;
        // O(n*m)
        for (int i = 0; i <= n - m; i++) {
            // i开头....(m个)
            // i+0 i+1 i+m-1
            for (int j = 0; j < m; j++) {
                if (t[i + j] == s[j]) {
                    if (--indegree[i] == 0) {
                        queue_[r++] = i;
                    }
                } else {
                    // i + j
                    // from : 错误的位置
                    // to : i开头的下标
                    graph[i + j].push_back(i);
                }
            }
        }
        // 同一个位置取消错误不要重复统计
        vector<bool> visited(n, false);
        vector<int> path(n - m + 1, 0);
        int size = 0;
        while (l < r) {
            int cur = queue_[l++];
            path[size++] = cur;
            for (int i = 0; i < m; i++) {
                // cur : 开头位置
                // cur + 0 cur + 1 cur + 2 ... cur + m - 1
                if (!visited[cur + i]) {
                    visited[cur + i] = true;
                    for (int next : graph[cur + i]) {
                        if (--indegree[next] == 0) {
                            queue_[r++] = next;
                        }
                    }
                }
            }
        }
        if (size != n - m + 1) {
            return vector<int>();
        }
        // path逆序调整
        for (int i = 0, j = size - 1; i < j; i++, j--) {
            int tmp = path[i];
            path[i] = path[j];
            path[j] = tmp;
        }
        return path;
    }
};