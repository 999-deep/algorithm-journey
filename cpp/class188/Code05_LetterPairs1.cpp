// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code05_LetterPairs1
// 题目：无序字母对 · 洛谷 P1341
//   给定 m 个字母对（字母为 A~Z、a~z，大小写敏感，对内无序），
//   构造长度 m+1 的字符串，使每个字母对的两个字母在串中相邻出现，
//   输出字典序最小的方案，无解输出 No Solution。
//   1 <= m <= 1326
// 题目链接：https://www.luogu.com.cn/problem/P1341
// 原文件  ：src/class188/Code05_LetterPairs1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_LetterPairs1.cpp -o Code05_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_LetterPairs1 {

    static constexpr int MAXN = 53;
    static constexpr int MAXM = 2001;

    // 52 个字符当点：A~Z 编号 1~26，a~z 编号 27~52
    inline static int n = 52, m;
    inline static char arr[MAXM][2];

    // 邻接矩阵，graph[u][v] 表示 u-v 之间还有几条没用过的边
    inline static int graph[MAXN][MAXN];
    inline static int deg[MAXN];
    inline static int cur[MAXN];

    inline static int path[MAXM];
    inline static int cntp;

    static int getInt(char c) {
        return c <= 'Z' ? (c - 'A' + 1) : (c - 'a' + 27);
    }

    static char getChar(int v) {
        return (char)(v <= 26 ? ('A' + v - 1) : ('a' + v - 27));
    }

    static void connect() {
        for (int i = 1, u, v; i <= m; i++) {
            u = getInt(arr[i][0]);
            v = getInt(arr[i][1]);
            graph[u][v]++;
            graph[v][u]++;
            deg[u]++;
            deg[v]++;
        }
        for (int i = 1; i <= n; i++) {
            cur[i] = 1;
        }
    }

    static int undirectedStart() {
        int odd = 0;
        for (int i = 1; i <= n; i++) {
            if ((deg[i] & 1) == 1) {
                odd++;
            }
        }
        if (odd != 0 && odd != 2) {
            return -1;
        }
        for (int i = 1; i <= n; i++) {
            if (odd == 0 && deg[i] > 0) {
                return i;
            }
            if (odd == 2 && (deg[i] & 1) == 1) {
                return i;
            }
        }
        return -1;
    }

    // 邻接矩阵版的 Hierholzer：cur[u] 是下一个要试的邻居，单调右移，总代价 O(n^2)
    static void euler(int u) {
        for (int v = cur[u]; v <= n; v = cur[u]) {
            cur[u]++;
            if (graph[u][v] > 0) {
                graph[u][v]--;
                graph[v][u]--;
                euler(v);
            }
        }
        path[++cntp] = u;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_LetterPairs1;
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::arr[i][0] >> C::arr[i][1];
    }
    C::connect();
    int start = C::undirectedStart();
    if (start == -1) {
        cout << "No Solution\n";
    } else {
        C::euler(start);
        if (C::cntp != C::m + 1) {
            cout << "No Solution\n";
        } else {
            for (int i = C::cntp; i >= 1; i--) {
                cout << C::getChar(C::path[i]);
            }
            cout << "\n";
        }
    }
    return 0;
}
#endif