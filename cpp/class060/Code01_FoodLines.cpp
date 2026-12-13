// ============================================================
// 第 060 集【必备】拓扑排序的扩展技巧  ·  Code01_FoodLines
// 题目：最大食物链计数（洛谷 P4017）
//   有向边 a -> b 表示 a 在食物链中被 b 捕食；给定有向无环图（n 个点、m 条边），
//   返回从最初级动物（入度 0）到最顶级捕食者（出度 0）的食物链条数，对 80112002 取模。
// 题目链接：https://www.luogu.com.cn/problem/P4017
// 原文件  ：src/class060/Code01_FoodLines.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_FoodLines.cpp -o Code01
// 说明    ：ACM 模式（洛谷），提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最大食物链计数
// a -> b，代表a在食物链中被b捕食
// 给定一个有向无环图，返回
// 这个图中从最初级动物到最顶级捕食者的食物链有几条
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code01_FoodLines {

    static const int MAXN = 5001;

    static const int MAXM = 500001;

    static const int MOD = 80112002;

    // 链式前向星建图
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int cnt;

    // 拓扑排序需要的队列
    inline static int queue[MAXN];

    // 拓扑排序需要的入度表
    inline static int indegree[MAXN];

    // 拓扑排序需要的推送信息
    inline static int lines[MAXN];

    inline static int n, m;

    static void build(int n) {
        cnt = 1;
        // 对应 Java 的 Arrays.fill(arr, 0, n + 1, 0)
        fill(indegree, indegree + n + 1, 0);
        fill(lines, lines + n + 1, 0);
        fill(head, head + n + 1, 0);
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    static int ways() {
        int l = 0;
        int r = 0;
        for (int i = 1; i <= n; i++) {
            if (indegree[i] == 0) {
                // 入度为 0 的是最初级动物，从它出发的食物链先记 1 条「空链」
                queue[r++] = i;
                lines[i] = 1;
            }
        }
        int ans = 0;
        while (l < r) {
            int u = queue[l++];
            if (head[u] == 0) {
                // 当前的u节点不再有后续邻居了
                ans = (ans + lines[u]) % MOD;
            } else {
                for (int ei = head[u], v; ei > 0; ei = next[ei]) {
                    // u -> v
                    v = to[ei];
                    lines[v] = (lines[v] + lines[u]) % MOD;
                    if (--indegree[v] == 0) {
                        queue[r++] = v;
                    }
                }
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 原 Java 用 BufferedReader + StreamTokenizer，这里用关同步的 cin 等价替代
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using Self = Code01_FoodLines;
    // 原 Java: while (in.nextToken() != StreamTokenizer.TT_EOF)
    while (cin >> Self::n >> Self::m) {
        Self::build(Self::n);
        for (int i = 0, u, v; i < Self::m; i++) {
            // 输入不完整时直接退出，避免用到未初始化的 u、v
            if (!(cin >> u >> v)) return 0;
            Self::addEdge(u, v);
            Self::indegree[v]++;
        }
        cout << Self::ways() << '\n';
    }
    return 0;
}
#endif