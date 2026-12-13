// ============================================================
// 第 059 集【必备】建图、链式前向星、拓扑排序  ·  Code02_TopoSortDynamicNowcoder
// 题目：拓扑排序模版（牛客，邻接表建图 / 动态方式）
//   多组数据，每组给 n 个点（1..n）、m 条有向边，输出任意一种拓扑序；有环输出 -1。
// 题目链接：https://www.nowcoder.com/practice/88f7e156ca7d43a1a535f619cd3f495c
// 原文件  ：src/class059/Code02_TopoSortDynamicNowcoder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TopoSortDynamicNowcoder.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 拓扑排序模版（牛客）
// 邻接表建图（动态方式）
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code02_TopoSortDynamicNowcoder {

    static const int MAXN = 200001;

    // 拓扑排序，用到队列
    inline static int queue_[MAXN];

    inline static int l, r;

    // 拓扑排序，入度表
    inline static int indegree[MAXN];

    // 收集拓扑排序的结果
    inline static int ans[MAXN];

    inline static int n, m;

    // 有拓扑排序返回true
    // 没有拓扑排序返回false
    // 原方法参数是 ArrayList<ArrayList<Integer>>，这里用 vector<vector<int>> 按值接收（同一份数据）
    static bool topoSort(vector<vector<int>> graph) {
        l = r = 0;
        for (int i = 1; i <= n; i++) {
            if (indegree[i] == 0) {
                queue_[r++] = i;
            }
        }
        int fill = 0;
        while (l < r) {
            int cur = queue_[l++];
            ans[fill++] = cur;
            for (int next : graph[cur]) {
                if (--indegree[next] == 0) {
                    queue_[r++] = next;
                }
            }
        }
        return fill == n;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 用 BufferedReader + StreamTokenizer + PrintWriter，这里用关同步的 cin/cout，等价且够快
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_TopoSortDynamicNowcoder;
    // 原 java 是 while (in.nextToken() != TT_EOF)，对应 while (cin >> n)
    while (cin >> C::n) {
        cin >> C::m;
        // 动态建图，比赛肯定不行，但是一般大厂笔试、面试允许
        vector<vector<int>> graph;
        for (int i = 0; i <= C::n; i++) {
            graph.push_back({});
        }
        for (int i = 0; i <= C::n; i++) {
            C::indegree[i] = 0;
        }
        for (int i = 0, from, to; i < C::m; i++) {
            cin >> from >> to;
            graph[from].push_back(to);
            C::indegree[to]++;
        }
        if (!C::topoSort(graph)) {
            cout << -1 << '\n';
        } else {
            for (int i = 0; i < C::n - 1; i++) {
                cout << C::ans[i] << " ";
            }
            cout << C::ans[C::n - 1] << '\n';
        }
    }
    cout.flush();
    return 0;
}
#endif