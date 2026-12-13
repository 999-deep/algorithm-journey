// ============================================================
// 第 059 集【必备】建图、链式前向星、拓扑排序  ·  Code02_TopoSortStaticNowcoder
// 题目：拓扑排序模版（牛客，链式前向星建图 / 静态方式）
//   多组数据，每组给 n 个点（1..n）、m 条有向边，输出任意一种拓扑序；有环输出 -1。
// 题目链接：https://www.nowcoder.com/practice/88f7e156ca7d43a1a535f619cd3f495c
// 原文件  ：src/class059/Code02_TopoSortStaticNowcoder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TopoSortStaticNowcoder.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 拓扑排序模版（牛客）
// 链式前向星建图（静态方式）
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code02_TopoSortStaticNowcoder {

    static const int MAXN = 200001;

    static const int MAXM = 200001;

    // 建图相关，链式前向星
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int cnt;

    // 拓扑排序，用到队列
    inline static int queue_[MAXN];

    inline static int l, r;

    // 拓扑排序，入度表
    inline static int indegree[MAXN];

    // 收集拓扑排序的结果
    inline static int ans[MAXN];

    inline static int n, m;

    static void build(int n) {
        cnt = 1;
        for (int i = 0; i <= n; i++) {
            head[i] = 0;
            indegree[i] = 0;
        }
    }

    // 用链式前向星建图
    static void addEdge(int f, int t) {
        next[cnt] = head[f];
        to[cnt] = t;
        head[f] = cnt++;
    }

    static bool topoSort() {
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
            // 用链式前向星的方式，遍历cur的相邻节点
            for (int ei = head[cur]; ei != 0; ei = next[ei]) {
                if (--indegree[to[ei]] == 0) {
                    queue_[r++] = to[ei];
                }
            }
        }
        return fill == n;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_TopoSortStaticNowcoder;
    while (cin >> C::n) {
        cin >> C::m;
        C::build(C::n);
        for (int i = 0, from, to; i < C::m; i++) {
            cin >> from >> to;
            C::addEdge(from, to);
            C::indegree[to]++;
        }
        if (!C::topoSort()) {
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