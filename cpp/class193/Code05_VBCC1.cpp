// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code05_VBCC1
// 题目：点双连通分量模版题2 · 洛谷 B3610 [图论与代数结构 801] 无向图的点双连通分量
//   给定 n 个点、m 条边的无向图，忽略所有孤立点。
//   输出点双连通分量个数，每个分量的节点编号按从小到大输出，
//   分量之间按编号序列的字典序从小到大输出。
// 题目链接：https://www.luogu.com.cn/problem/B3610
// 原文件  ：src/class193/Code05_VBCC1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_VBCC1.cpp -o Code05_1
// 说明    ：ACM 模式，提交时类名改 Main。main 调迭代版 tarjan2。
//           与 Code04 的区别：这里收点双的条件是 low[v] == dfn[u]，
//           而且每个分量最后要排序再整体排序。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_VBCC1 {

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

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    // 对应 java 的 VbccCmp：先逐位比，都相等时短的排前面
    struct VbccCmp {
        bool operator()(const vector<int>& o1, const vector<int>& o2) const {
            int size = (int) min(o1.size(), o2.size());
            for (int i = 0; i < size; i++) {
                if (o1[i] != o2[i]) {
                    return o1[i] < o2[i];
                }
            }
            return o1.size() < o2.size();
        }
    };

    static void push(int u, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = status;
        stack[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        status = stack[stacksize][1];
        e = stack[stacksize][2];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，Tarjan算法求解点双连通分量
    // 收点双的条件是 low[v] == dfn[u]，也就是 u 是 v 子树的祖先入口，
    // 把 sta 里从 v 开始的一段弹出来，加上 u 就是一个点双。
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v);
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

    // 迭代版，Tarjan算法求解点双连通分量
    // status = -1 刚进点；status = 0 子树回来；status = 1 处理过的返祖边
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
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
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_VBCC1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        // 孤立点（head[i] == 0）不产生点双，直接跳过
        if (C::dfn[i] == 0 && C::head[i] > 0) {
            // tarjan1(i);
            C::tarjan2(i);
        }
    }
    cout << C::vbccArr.size() << "\n";
    for (size_t i = 0; i < C::vbccArr.size(); i++) {
        sort(C::vbccArr[i].begin(), C::vbccArr[i].end());
    }
    sort(C::vbccArr.begin(), C::vbccArr.end(), C::VbccCmp());
    for (size_t i = 0; i < C::vbccArr.size(); i++) {
        for (int node : C::vbccArr[i]) {
            cout << node << " ";
        }
        cout << "\n";
    }
    return 0;
}
#endif