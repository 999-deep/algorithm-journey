// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code10_SafeMarriage1
// 题目：稳定婚姻 · 洛谷 P1407 [国家集训队] 稳定婚姻
//   n 对夫妻、m 对暧昧关系（女方名, 男方名），名字只含字母。
//   夫妻连 女→男 的边，暧昧连 男→女 的边；一对夫妻不稳定
//   ⇔ 两人的边在同一个强连通分量里（能绕一圈换回来）。
//   每对夫妻输出 Unsafe / Safe。
// 题目链接：https://www.luogu.com.cn/problem/P1407
// 原文件  ：src/class189/Code10_SafeMarriage1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code10_SafeMarriage1.cpp -o Code10_SafeMarriage1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 稳定婚姻
// 1 <= n <= 4000    0 <= m <= 20000
// 测试链接 : https://www.luogu.com.cn/problem/P1407

struct Code10_SafeMarriage1 {

    // 2n 个名字最多 8000 个点
    static const int MAXN = 10001;

    static const int MAXM = 30001;

    inline static int n, m;

    // a[i]、b[i]：第 i 对夫妻里女方、男方的点编号
    inline static int a[MAXN];
    inline static int b[MAXN];
    inline static int cntn;

    // java 的 HashMap<String, Integer> → unordered_map<string, int>
    inline static unordered_map<string, int> nameId;

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccCnt;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，点数最多 8000，栈够用
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
            } while (pop != u);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code10_SafeMarriage1;
    cin >> C::n;
    string girl, boy;
    for (int i = 1; i <= C::n; i++) {
        cin >> girl >> boy;
        C::a[i] = ++C::cntn;
        C::b[i] = ++C::cntn;
        C::nameId[girl] = C::a[i];
        C::nameId[boy] = C::b[i];
        // 夫妻：女 → 男
        C::addEdge(C::a[i], C::b[i]);
    }
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> girl >> boy;
        // 暧昧：男 → 女（就能和夫妻边组成环）
        C::addEdge(C::nameId[boy], C::nameId[girl]);
    }
    for (int i = 1; i <= C::cntn; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::belong[C::a[i]] == C::belong[C::b[i]]) {
            cout << "Unsafe" << '\n';
        } else {
            cout << "Safe" << '\n';
        }
    }
    return 0;
}
#endif