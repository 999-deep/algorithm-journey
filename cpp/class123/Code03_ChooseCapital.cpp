// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code03_ChooseCapital
// 题目：翻转道路数量最少的首都
//   给定一棵 n 个点的树，每条边都有方向。选一个城市做首都，
//   要求首都能沿边方向到达任何城市，允许翻转一些边；
//   打印最少翻转几条道路，以及所有能取到该最小值的首都（多组数据读到 EOF）
// 题目链接：https://www.luogu.com.cn/problem/CF219D
// 原文件  ：src/class123/Code03_ChooseCapital.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_ChooseCapital.cpp -o Code03_ChooseCapital
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_ChooseCapital {

    static const int MAXN = 200001;

    inline static int n;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    // reverse[u] : u到所有子节点需要逆转的边数
    inline static int reverse[MAXN];

    // dp[u] : u做根到全树节点需要逆转的边数
    inline static int dp[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(reverse + 1, reverse + n + 1, 0);
        fill(dp + 1, dp + n + 1, 0);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void dfs1(int u, int f) {
        for (int e = head[u], v, w; e != 0; e = next[e]) {
            v = to[e];
            w = weight[e];
            if (v != f) {
                dfs1(v, u);
                reverse[u] += reverse[v] + w;
            }
        }
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v, w; e != 0; e = next[e]) {
            v = to[e];
            w = weight[e];
            if (v != f) {
                if (w == 0) {
                    // 边的方向 : u -> v
                    dp[v] = dp[u] + 1;
                } else {
                    // 边的方向 : v -> u
                    dp[v] = dp[u] - 1;
                }
                dfs2(v, u);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code03_ChooseCapital::n) {
        Code03_ChooseCapital::build();
        for (int i = 1, u, v; i < Code03_ChooseCapital::n; i++) {
            cin >> u >> v;
            Code03_ChooseCapital::addEdge(u, v, 0);
            Code03_ChooseCapital::addEdge(v, u, 1);
        }
        Code03_ChooseCapital::dfs1(1, 0);
        Code03_ChooseCapital::dp[1] = Code03_ChooseCapital::reverse[1];
        Code03_ChooseCapital::dfs2(1, 0);
        int min = INT_MAX;
        for (int i = 1; i <= Code03_ChooseCapital::n; i++) {
            if (min > Code03_ChooseCapital::dp[i]) {
                min = Code03_ChooseCapital::dp[i];
            }
        }
        cout << min << '\n';
        for (int i = 1; i <= Code03_ChooseCapital::n; i++) {
            if (min == Code03_ChooseCapital::dp[i]) {
                cout << i << " ";
            }
        }
        cout << '\n';
    }
    return 0;
}
#endif