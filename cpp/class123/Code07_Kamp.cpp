// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  Code07_Kamp
// 题目：聚会后送每个人回家最短用时
//   给定一棵 n 个点的树（边权 = 通过时间），以及 k 个人所在的节点；
//   所有人先到聚会点集合，聚会后同乘一辆车把每个人送回家，
//   送完最后一个人车不用回聚会点；对 i=1..n 打印以 i 为聚会点的最短用时
// 题目链接：https://www.luogu.com.cn/problem/P6419
// 原文件  ：src/class123/Code07_Kamp.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Kamp.cpp -o Code07_Kamp
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
//           深链上递归 dfs 需要大栈，见 md 的移植要点。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_Kamp {

    static const int MAXN = 500001;

    inline static int n;

    inline static int k;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    // people[i]: i内部，有多少乘客要送
    inline static int people[MAXN];

    // incost[i]: i内部，从i出发送完所有乘客回到i的最少代价
    inline static long long incost[MAXN];

    // inner1[i]: i内部，从i出发送乘客的最长链
    inline static long long inner1[MAXN];

    // inner2[i]: i内部，从i出发送乘客的次长链
    inline static long long inner2[MAXN];

    // 注意 : inner1[i]和inner2[i]所代表的链，一定要来自i的不同儿子

    // choose[i]: 送乘客的最长链来自i的哪个儿子
    inline static int choose[MAXN];

    // outcost[i]: i外部，从i出发送完所有乘客回到i的最少代价
    inline static long long outcost[MAXN];

    // outer[i]: i外部，从i出发送乘客的最长链
    inline static long long outer[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(people + 1, people + n + 1, 0);
        fill(incost + 1, incost + n + 1, 0);
        fill(inner1 + 1, inner1 + n + 1, 0);
        fill(inner2 + 1, inner2 + n + 1, 0);
        fill(choose + 1, choose + n + 1, 0);
        fill(outcost + 1, outcost + n + 1, 0);
        fill(outer + 1, outer + n + 1, 0);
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
                people[u] += people[v];
                if (people[v] > 0) {
                    incost[u] += incost[v] + (long long) w * 2;
                    if (inner1[u] < inner1[v] + w) {
                        choose[u] = v;
                        inner2[u] = inner1[u];
                        inner1[u] = inner1[v] + w;
                    } else if (inner2[u] < inner1[v] + w) {
                        inner2[u] = inner1[v] + w;
                    }
                }
            }
        }
    }

    static void dfs2(int u, int f) {
        for (int e = head[u], v, w; e != 0; e = next[e]) {
            v = to[e];
            w = weight[e];
            if (v != f) {
                if (k - people[v] > 0) {
                    if (people[v] == 0) {
                        outcost[v] = outcost[u] + incost[u] + (long long) w * 2;
                    } else {
                        outcost[v] = outcost[u] + incost[u] - incost[v];
                    }
                    if (v != choose[u]) {
                        outer[v] = max(outer[u], inner1[u]) + w;
                    } else {
                        outer[v] = max(outer[u], inner2[u]) + w;
                    }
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
    cin >> Code07_Kamp::n;
    Code07_Kamp::build();
    cin >> Code07_Kamp::k;
    for (int i = 1, u, v, w; i < Code07_Kamp::n; i++) {
        cin >> u >> v >> w;
        Code07_Kamp::addEdge(u, v, w);
        Code07_Kamp::addEdge(v, u, w);
    }
    for (int i = 1, u; i <= Code07_Kamp::k; i++) {
        cin >> u;
        Code07_Kamp::people[u]++;
    }
    Code07_Kamp::dfs1(1, 0);
    Code07_Kamp::dfs2(1, 0);
    for (int i = 1; i <= Code07_Kamp::n; i++) {
        cout << Code07_Kamp::incost[i] + Code07_Kamp::outcost[i]
                    - max(Code07_Kamp::inner1[i], Code07_Kamp::outer[i])
             << '\n';
    }
    return 0;
}
#endif