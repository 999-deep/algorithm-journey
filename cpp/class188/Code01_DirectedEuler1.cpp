// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code01_DirectedEuler1
// 题目：有向图的欧拉路径（字典序最小）· 洛谷 P7771 【模板】欧拉路径
//   图中有 n 个点、m 条有向边，若存在欧拉路径，输出字典序最小的一条，
//   否则输出 No。
//   1 <= n <= 10^5，1 <= m <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P7771
// 原文件  ：src/class188/Code01_DirectedEuler1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DirectedEuler1.cpp -o Code01_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code01_DirectedEuler1 {

    // 边按 (起点, 终点) 升序排，和 java 的 Comparator<int[]> 等价
    struct EdgeCmp {
        bool operator()(const array<int, 2>& e1, const array<int, 2>& e2) const {
            if (e1[0] != e2[0]) {
                return e1[0] < e2[0];
            }
            return e1[1] < e2[1];
        }
    };

    static const int MAXN = 100001;
    static const int MAXM = 200002;

    inline static int n, m;
    // 原 java 的 int[][] edgeArr = new int[MAXM][2]，C++ 用 std::array 才能 swap/sort
    inline static array<int, 2> edgeArr[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    inline static int cur[MAXN];
    inline static int outDeg[MAXN];
    inline static int inDeg[MAXN];

    inline static int path[MAXM];
    inline static int cntp;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void connect() {
        sort(edgeArr + 1, edgeArr + m + 1, EdgeCmp());
        for (int l = 1, r = 1; l <= m; l = ++r) {
            while (r + 1 <= m && edgeArr[l][0] == edgeArr[r + 1][0]) {
                r++;
            }
            // 倒着插入链式前向星，出边反而变成升序，保证 Hierholzer 得到字典序最小
            for (int i = r, u, v; i >= l; i--) {
                u = edgeArr[i][0];
                v = edgeArr[i][1];
                outDeg[u]++;
                inDeg[v]++;
                addEdge(u, v);
            }
        }
        for (int i = 1; i <= n; i++) {
            cur[i] = head[i];
        }
    }

    // 有向图中找到一个起点，去生成欧拉回路 或者 欧拉路径
    static int directedStart() {
        int start = -1, end = -1;
        for (int i = 1; i <= n; i++) {
            int v = outDeg[i] - inDeg[i];
            if (v < -1 || v > 1 || (v == 1 && start != -1) || (v == -1 && end != -1)) {
                return -1;
            }
            if (v == 1) {
                start = i;
            }
            if (v == -1) {
                end = i;
            }
        }
        if ((start == -1) ^ (end == -1)) {
            return -1;
        }
        if (start != -1) {
            return start;
        }
        for (int i = 1; i <= n; i++) {
            if (outDeg[i] > 0) {
                return i;
            }
        }
        return -1;
    }

    // Hierholzer 算法递归版，java 会爆栈，C++ 可以通过
    static void euler1(int u) {
        for (int e = cur[u]; e > 0; e = cur[u]) {
            cur[u] = nxt[e];
            euler1(to[e]);
        }
        path[++cntp] = u;
    }

    // Hierholzer 算法迭代版
    inline static int sta[MAXM];
    inline static int top;

    static void euler2(int node) {
        top = 0;
        sta[++top] = node;
        while (top > 0) {
            int u = sta[top--];
            int e = cur[u];
            if (e != 0) {
                cur[u] = nxt[e];
                sta[++top] = u;
                sta[++top] = to[e];
            } else {
                path[++cntp] = u;
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_DirectedEuler1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::edgeArr[i][0] >> C::edgeArr[i][1];
    }
    C::connect();
    int start = C::directedStart();
    if (start == -1) {
        cout << "No\n";
    } else {
        // C::euler1(start);
        C::euler2(start);
        if (C::cntp != C::m + 1) {
            cout << "No\n";
        } else {
            // 递归/迭代收集的路径是反的，倒序输出
            for (int i = C::cntp; i >= 1; i--) {
                cout << C::path[i] << " ";
            }
            cout << "\n";
        }
    }
    return 0;
}
#endif