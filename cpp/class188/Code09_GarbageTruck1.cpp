// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code09_GarbageTruck1
// 题目：垃圾车 · 洛谷 P3520 [POI2006] 垃圾车
//   n 个点 m 条无向边（不保证连通），每条边有初始状态 s 和最终状态 t（0/1），
//   车每经过一条边状态翻转。每辆车从一个起点出发回到起点，路上其他点不重复
//   经过（即拆成若干个简单环）。求最少需要几辆车，并给出任一方案。
//   有解输出：车数，然后每行「边数 依次经过的点」；无解输出 NIE。
//   1 <= n <= 10^5，1 <= m <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P3520
// 原文件  ：src/class188/Code09_GarbageTruck1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_GarbageTruck1.cpp -o Code09_1
// 说明    ：ACM 模式。只有 s != t 的边才需要走（走偶数次等于没走，所以只走一次）。
//           popCircle 负责把欧拉路径上形成的环切出来。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code09_GarbageTruck1 {

    static constexpr int MAXN = 100001;
    static constexpr int MAXM = 2000001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int eid[MAXM];
    inline static int cntg;

    inline static int deg[MAXN];
    inline static int cur[MAXN];

    // 区分多个连通区
    inline static bool visNode[MAXN];

    // 标记无向边是否已经使用
    inline static bool visEdge[MAXM];

    inline static bool inpath[MAXN];
    inline static int path[MAXM];
    inline static int cntp;

    inline static int ansArr[MAXM];
    inline static int ansl[MAXM];
    inline static int ansr[MAXM];
    inline static int idx;
    inline static int cnta;

    static void addEdge(int u, int v, int id) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        eid[cntg] = id;
        head[u] = cntg;
    }

    // 沿着 path 往回弹，直到弹出 u，中间那一段就是一个简单环
    static void popCircle(int u) {
        cnta++;
        ansArr[++idx] = u;
        ansl[cnta] = idx;
        for (int pop = path[cntp--]; pop != u; pop = path[cntp--]) {
            inpath[pop] = false;
            ansArr[++idx] = pop;
        }
        inpath[u] = false;
        ansArr[++idx] = u;
        ansr[cnta] = idx;
    }

    // 递归版：深度可达边数级别，n=1e5 时在 C++ 里也有爆栈风险
    static void euler1(int u) {
        visNode[u] = true;
        for (int e = cur[u]; e > 0; e = cur[u]) {
            cur[u] = nxt[e];
            if (!visEdge[eid[e]]) {
                visEdge[eid[e]] = true;
                euler1(to[e]);
            }
        }
        if (inpath[u]) {
            popCircle(u);
        }
        inpath[u] = true;
        path[++cntp] = u;
    }

    inline static int sta[MAXM];
    inline static int top;

    // 迭代版：main 默认用这个
    static void euler2(int node) {
        top = 0;
        sta[++top] = node;
        while (top > 0) {
            int u = sta[top--];
            visNode[u] = true;
            int e = cur[u];
            if (e != 0) {
                cur[u] = nxt[e];
                if (!visEdge[eid[e]]) {
                    visEdge[eid[e]] = true;
                    sta[++top] = u;
                    sta[++top] = to[e];
                } else {
                    sta[++top] = u;
                }
            } else {
                if (inpath[u]) {
                    popCircle(u);
                }
                inpath[u] = true;
                path[++cntp] = u;
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code09_GarbageTruck1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v, s, t; i <= C::m; i++) {
        cin >> u >> v >> s >> t;
        if (s != t) {
            C::deg[u]++;
            C::deg[v]++;
            C::addEdge(u, v, i);
            C::addEdge(v, u, i);
        }
    }
    for (int i = 1; i <= C::n; i++) {
        C::cur[i] = C::head[i];
    }
    bool check = true;
    for (int i = 1; i <= C::n; i++) {
        if ((C::deg[i] & 1) == 1) {
            check = false;
            break;
        }
    }
    if (!check) {
        cout << "NIE\n";
    } else {
        for (int i = 1; i <= C::n; i++) {
            if (!C::visNode[i]) {
                // C::euler1(i);
                C::euler2(i);
            }
        }
        cout << C::cnta << "\n";
        for (int i = 1; i <= C::cnta; i++) {
            cout << (C::ansr[i] - C::ansl[i]) << " ";
            for (int j = C::ansl[i]; j <= C::ansr[i]; j++) {
                cout << C::ansArr[j] << " ";
            }
            cout << "\n";
        }
    }
    return 0;
}
#endif