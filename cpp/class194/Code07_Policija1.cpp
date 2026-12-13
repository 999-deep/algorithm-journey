// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code07_Policija1
// 题目：警察 · 洛谷 P4334 [COCI2009-2010#7] POLICIJA
//   无向连通图、无重边，q 次查询：
//     查询 1 a b c d：已知 c、d 之间有边，删掉这条边后 a 和 b 是否连通
//     查询 2 a b c  ：删掉点 c 之后 a 和 b 是否连通
//   连通输出 yes，断连输出 no。
//   1 <= n <= 1e5，1 <= m <= 5e5，1 <= q <= 3e5
// 题目链接：https://www.luogu.com.cn/problem/P4334
// 原文件  ：src/class194/Code07_Policija1.java（java 版，含迭代写法）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Policija1.cpp -o Code07_Policija1
// 说明    ：建圆方树 + 树链剖分。删边查询把边映射到它的方点，删点查询直接用圆点。
//           判据统一成 mustPass(a,b,k)：k 是否在 a-b 的树上路径上。
//           原题卡常，java 过不去，本文件 CJ 版只为对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code07_Policija1 {

    static const int MAXN = 100001;
    static const int MAXM = 500001;

    inline static int n, m, q, cntn;

    inline static int head1[MAXN];
    inline static int next1[MAXM << 1];
    inline static int to1[MAXM << 1];
    inline static int cnt1;

    inline static int head2[MAXN << 1];
    inline static int next2[MAXM << 2];
    inline static int to2[MAXM << 2];
    inline static int cnt2;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int cnts;

    // 边 -> 它所在的方点。java 用 HashMap<Long,Integer>，见 addCut/getCut
    inline static unordered_map<long long, int> cutMap;

    inline static int fa[MAXN << 1];
    inline static int dep[MAXN << 1];
    inline static int siz[MAXN << 1];
    inline static int son[MAXN << 1];
    inline static int top[MAXN << 1];

    static void addEdge1(int u, int v) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        head2[u] = cnt2;
    }

    static void addCut(int x, int y, int cut) {
        int a = min(x, y);
        int b = max(x, y);
        cutMap[((long long)a << 32) | b] = cut;
    }

    static int getCut(int x, int y) {
        int a = min(x, y);
        int b = max(x, y);
        auto it = cutMap.find(((long long)a << 32) | b);
        return it == cutMap.end() ? 0 : it->second;
    }

    // e^1 是 e 的反向边，preEdge 是进来的那条边，不能原路返回
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++cnts] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to1[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    cntn++;
                    // 只有割边（low[v] > dfn[u]）才记进 cutMap
                    if (low[v] > dfn[u]) {
                        addCut(u, v, cntn);
                    }
                    addEdge2(cntn, u);
                    addEdge2(u, cntn);
                    int pop_;
                    do {
                        pop_ = sta[cnts--];
                        addEdge2(cntn, pop_);
                        addEdge2(pop_, cntn);
                    } while (pop_ != v);
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    static void dfs1(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head2[u], v; e > 0; e = next2[e]) {
            v = to2[e];
            if (v != f) {
                dfs1(v, u);
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    static void dfs2(int u, int t) {
        top[u] = t;
        if (son[u] == 0) {
            return;
        }
        dfs2(son[u], t);
        for (int e = head2[u], v; e > 0; e = next2[e]) {
            v = to2[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    // c 是否一定出现在 a 到 b 的圆方树路径上（树剖一段一段跳）
    static bool mustPass(int a, int b, int c) {
        while (top[a] != top[b]) {
            if (dep[top[a]] < dep[top[b]]) {
                swap(a, b);
            }
            if (top[c] == top[a] && dep[c] <= dep[a]) {
                return true;
            }
            a = fa[top[a]];
        }
        if (dep[a] < dep[b]) {
            swap(a, b);
        }
        return top[a] == top[c] && dep[b] <= dep[c] && dep[c] <= dep[a];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Policija1;
    cin >> C::n >> C::m;
    C::cntn = C::n;
    C::cnt1 = 1;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    C::tarjan(1, 0);
    C::dfs1(1, 0);
    C::dfs2(1, 1);
    cin >> C::q;
    for (int i = 1, op, a, b, c, d; i <= C::q; i++) {
        cin >> op;
        if (op == 1) {
            cin >> a >> b >> c >> d;
            int cut = C::getCut(c, d);
            if (cut == 0) {
                // 不是割边，删了不影响连通性
                cout << "yes\n";
            } else {
                cout << (C::mustPass(a, b, cut) ? "no" : "yes") << "\n";
            }
        } else {
            cin >> a >> b >> c;
            cout << (C::mustPass(a, b, c) ? "no" : "yes") << "\n";
        }
    }
    return 0;
}
#endif