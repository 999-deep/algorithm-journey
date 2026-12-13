// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code01_PursuitArtifacts1
// 题目：追寻文物（java 版）· 洛谷 CF652E / Codeforces 652E
//   无向图 n 点 m 边，边上有 0/1 属性表示有没有商品；给 s、t，
//   沿途每条边最多走一次，问 s 到 t 能不能至少经过一条有商品的边。
// 题目链接：https://www.luogu.com.cn/problem/CF652E
//          https://codeforces.com/problemset/problem/652/E
// 原文件  ：src/class192/Code01_PursuitArtifacts1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PursuitArtifacts1.cpp -o Code01_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main 之外的形式也行，
//          原 java 注释要求改成 Main，C++ 直接提交 main 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 追寻文物
// 无向图边双缩点，答案只和「缩点后的树上 s 到 t 的路径」有关：
// 路径上任意一条原始边为 1、或者某个边双内部存在 1 边，就是 YES
// 1 <= n、m <= 3 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF652E
// 测试链接 : https://codeforces.com/problemset/problem/652/E

// 保留原 Java 类名
struct Code01_PursuitArtifacts1 {

    static const int MAXN = 300001;

    static const int MAXM = 300001;

    inline static int n, m, s, t;

    inline static int a[MAXM];
    inline static int b[MAXM];
    inline static int c[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int weight[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int val[MAXN];
    inline static int ebccCnt;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 递归深度最坏 3*10^5（一条链），递归本身不改迭代；
    // 本地跑大数据请加 -Wl,--stack=268435456 放大栈，判题机一般已开大栈
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            // 反向边编号 = e ^ 1，建图时 cntg 从 1 开始，正反边成对
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            ebccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = ebccCnt;
            } while (pop != u);
        }
    }

    static void condense() {
        cntg = 0;
        for (int i = 1; i <= ebccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int ebcc1 = belong[a[i]];
            int ebcc2 = belong[b[i]];
            int w = c[i];
            if (ebcc1 == ebcc2) {
                // 边双内部的边：割掉它不影响连通性，只会把商品「记在」这个点上
                if (w == 1) {
                    val[ebcc1] = 1;
                }
            } else {
                addEdge(ebcc1, ebcc2, w);
                addEdge(ebcc2, ebcc1, w);
            }
        }
    }

    // 缩点后的树是一棵树，s 到 t 的路径唯一，dfs 找这条路径
    static bool check(int u, int fa, bool ok) {
        ok |= val[u] > 0;
        if (u == t) {
            return ok;
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != fa) {
                if (check(v, u, ok || w > 0)) {
                    return true;
                }
            }
        }
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_PursuitArtifacts1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i] >> C::c[i];
        // 建图时边权先全给 0，真正的 0/1 属性留在 c[i] 里，缩点时再用
        C::addEdge(C::a[i], C::b[i], 0);
        C::addEdge(C::b[i], C::a[i], 0);
    }
    C::tarjan(1, 0);
    C::condense();
    cin >> C::s >> C::t;
    C::s = C::belong[C::s];
    C::t = C::belong[C::t];
    if (C::check(C::s, 0, false)) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
    return 0;
}
#endif