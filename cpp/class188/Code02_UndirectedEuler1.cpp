// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code02_UndirectedEuler1
// 题目：无向图的欧拉路径（字典序最小）· 洛谷 P2731 [USACO3.3] 骑马修栅栏
//   给定 m 条无向边，点编号 [1, 500]，若存在欧拉路径，输出字典序最小的一条，
//   否则输出 No。
//   1 <= m <= 1024
// 题目链接：https://www.luogu.com.cn/problem/P2731
// 原文件  ：src/class188/Code02_UndirectedEuler1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_UndirectedEuler1.cpp -o Code02_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_UndirectedEuler1 {

    struct EdgeCmp {
        bool operator()(const array<int, 3>& e1, const array<int, 3>& e2) const {
            if (e1[0] != e2[0]) {
                return e1[0] < e2[0];
            }
            return e1[1] < e2[1];
        }
    };

    static const int MAXN = 501;
    static const int MAXM = 2001;
    inline static int n = 500, m, k;
    // 无向边拆成两条有向边存，每条带原边编号 id
    inline static array<int, 3> edgeArr[MAXM << 1];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int eid[MAXM << 1];
    inline static int cntg;

    inline static int cur[MAXN];
    inline static int deg[MAXN];
    inline static bool vis[MAXM];

    inline static int path[MAXM];
    inline static int cntp;

    static void addEdge(int u, int v, int id) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        eid[cntg] = id;
        head[u] = cntg;
    }

    static void connect() {
        sort(edgeArr + 1, edgeArr + k + 1, EdgeCmp());
        for (int l = 1, r = 1; l <= k; l = ++r) {
            while (r + 1 <= k && edgeArr[l][0] == edgeArr[r + 1][0]) {
                r++;
            }
            for (int i = r, u, v, id; i >= l; i--) {
                u = edgeArr[i][0];
                v = edgeArr[i][1];
                id = edgeArr[i][2];
                deg[u]++;
                addEdge(u, v, id);
            }
        }
        for (int i = 1; i <= n; i++) {
            cur[i] = head[i];
        }
    }

    // 无向图中找到一个起点，去生成欧拉回路 或者 欧拉路径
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

    // Hierholzer 算法递归版
    static void euler1(int u) {
        for (int e = cur[u]; e > 0; e = cur[u]) {
            cur[u] = nxt[e];
            if (!vis[eid[e]]) {
                vis[eid[e]] = true;
                euler1(to[e]);
            }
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
                if (!vis[eid[e]]) {
                    vis[eid[e]] = true;
                    sta[++top] = u;
                    sta[++top] = to[e];
                } else {
                    // 这条无向边已经被反方向走过了，把 u 重新压回去继续找下一条
                    sta[++top] = u;
                }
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
    using C = Code02_UndirectedEuler1;
    cin >> C::m;
    C::k = 0;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::edgeArr[++C::k] = { u, v, i };
        C::edgeArr[++C::k] = { v, u, i };
    }
    C::connect();
    int start = C::undirectedStart();
    if (start == -1) {
        cout << "No\n";
    } else {
        // C::euler1(start);
        C::euler2(start);
        if (C::cntp != C::m + 1) {
            cout << "No\n";
        } else {
            for (int i = C::cntp; i >= 1; i--) {
                cout << C::path[i] << "\n";
            }
        }
    }
    return 0;
}
#endif