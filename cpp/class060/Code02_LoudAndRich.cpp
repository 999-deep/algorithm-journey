// ============================================================
// 第 060 集【必备】拓扑排序的扩展技巧  ·  Code02_LoudAndRich
// 题目：喧闹和富有（LeetCode 851）
//   给定 richer[i] = [ai, bi] 表示 ai 比 bi 更有钱，quiet[i] 是 i 的安静值；
//   对每个人 x，在「钱不少于 x」的所有人里找出安静值最小的人 y，answer[x] = y。
// 题目链接：https://leetcode.cn/problems/loud-and-rich/
// 原文件  ：src/class060/Code02_LoudAndRich.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LoudAndRich.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把结构体名 Code02_LoudAndRich 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 喧闹和富有
// 从 0 到 n - 1 编号，其中每个人都有不同数目的钱，以及不同程度的安静值
// 给你一个数组richer，其中richer[i] = [ai, bi] 表示
// person ai 比 person bi 更有钱
// 还有一个整数数组 quiet ，其中 quiet[i] 是 person i 的安静值
// richer 中所给出的数据 逻辑自洽
// 也就是说，在 person x 比 person y 更有钱的同时，不会出现
// person y 比 person x 更有钱的情况
// 现在，返回一个整数数组 answer 作为答案，其中 answer[x] = y 的前提是,
// 在所有拥有的钱肯定不少于 person x 的人中，
// person y 是最安静的人（也就是安静值 quiet[y] 最小的人）。

// 保留原 Java 类名
struct Code02_LoudAndRich {

    static vector<int> loudAndRich(vector<vector<int>>& richer, vector<int>& quiet) {
        int n = (int)quiet.size();
        // Java 的 ArrayList<ArrayList<Integer>>，C++ 用 vector<vector<int>>
        vector<vector<int>> graph(n);
        vector<int> indegree(n, 0);
        for (auto& r : richer) {
            graph[r[0]].push_back(r[1]);
            indegree[r[1]]++;
        }
        vector<int> queue(n);
        int l = 0;
        int r = 0;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                queue[r++] = i;
            }
        }
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = i;
        }
        while (l < r) {
            int cur = queue[l++];
            for (int next : graph[cur]) {
                // cur 比 next 有钱，cur 收集到的「更安静的祖先」也属于 next
                if (quiet[ans[cur]] < quiet[ans[next]]) {
                    ans[next] = ans[cur];
                }
                if (--indegree[next] == 0) {
                    queue[r++] = next;
                }
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：n m / m 行 a b（a 比 b 有钱）/ n 个 quiet 值
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> richer(m, vector<int>(2));
    for (int i = 0; i < m; i++) cin >> richer[i][0] >> richer[i][1];
    vector<int> quiet(n);
    for (int i = 0; i < n; i++) cin >> quiet[i];
    vector<int> ans = Code02_LoudAndRich::loudAndRich(richer, quiet);
    for (int i = 0; i < n; i++) cout << ans[i] << " \n"[i + 1 == n];
    return 0;
}
#endif