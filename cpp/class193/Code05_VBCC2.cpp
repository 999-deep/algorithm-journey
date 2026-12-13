// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code05_VBCC2
// 题目：点双连通分量模版题2 · 洛谷 B3610
//   与 Code05_VBCC1 同一题，这里用递归版 Tarjan。
// 题目链接：https://www.luogu.com.cn/problem/B3610
// 原文件  ：src/class193/Code05_VBCC2.java
//           （原文件是注释掉的 C++ 版，这里还原并补上 main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_VBCC2.cpp -o Code05_2
// 说明    ：ACM 模式，提交时类名改 Main。
//           递归深度 = DFS 树深度，上限 n = 5*10^4，
//           这个规模在 C++ 里递归安全（约几 MB 栈）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_VBCC2 {

    static const int MAXN = 50001;

    static const int MAXM = 300001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static vector<vector<int>> vbccArr;

    // 对应 java 的 VbccCmp：字典序比较
    static bool VbccCmp(const vector<int>& o1, const vector<int>& o2) {
        int size = (int) min(o1.size(), o2.size());
        for (int i = 0; i < size; i++) {
            if (o1[i] != o2[i]) {
                return o1[i] < o2[i];
            }
        }
        return o1.size() < o2.size();
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，Tarjan算法求解点双连通分量
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
                if (low[v] == dfn[u]) {
                    vector<int> list;
                    list.push_back(u);
                    int pv;
                    do {
                        pv = sta[top--];
                        list.push_back(pv);
                    } while (pv != v);
                    vbccArr.push_back(list);
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_VBCC2;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0 && C::head[i] > 0) {
            C::tarjan(i);
        }
    }
    cout << C::vbccArr.size() << "\n";
    for (size_t i = 0; i < C::vbccArr.size(); i++) {
        sort(C::vbccArr[i].begin(), C::vbccArr[i].end());
    }
    sort(C::vbccArr.begin(), C::vbccArr.end(), C::VbccCmp);
    for (size_t i = 0; i < C::vbccArr.size(); i++) {
        for (int node : C::vbccArr[i]) {
            cout << node << " ";
        }
        cout << "\n";
    }
    return 0;
}
#endif