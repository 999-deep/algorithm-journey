// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code03_CactusLongestRoute2
// 题目：仙人掌最长路线 · 洛谷 P6335
// 与 Code03_CactusLongestRoute1 同题同算法（原 java 两版逻辑完全一样），
// 这一份是全局数组的函数式写法，就是原 java 注释里给出的 C++ 参考实现。
// 关键：f[u] 是「回到 u」的最大边数，g[u] = f[u] + delta 是「停在下面」的，
//       环上要枚举从哪一侧绕、最后从哪个点拐下去。
// 题目链接：https://www.luogu.com.cn/problem/P6335
// 原文件  ：src/class200/Code03_CactusLongestRoute2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CactusLongestRoute2.cpp -o Code03_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10001;
const int MAXM = 20001;
int n, m;

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;
int sta[MAXN];
int top;

int cycle[MAXN];
int f[MAXN];
int g[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

int dpOnCycle(int u, int v) {
    int siz = 0;
    int pop;
    do {
        pop = sta[top--];
        cycle[++siz] = pop;
    } while (pop != v);
    int best = 0;
    int sum = 1;
    // 正着绕：环顶 u -> 第一个点 ... -> cycle[i]，再拐进 cycle[i] 的子树
    for (int i = 1; i <= siz; i++) {
        best = max(best, sum + g[cycle[i]]);
        sum += f[cycle[i]] + 1;
    }
    f[u] += sum;
    // 反着绕：otherSide 是剩下的那一侧长度，配合同一个点也能拐下去
    int otherSide = sum;
    for (int i = 1; i <= siz; i++) {
        otherSide -= f[cycle[i]] + 1;
        best = max(best, otherSide + g[cycle[i]]);
    }
    return best - sum;
}

void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    int delta = 0;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) {
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            if (low[v] < dfn[u]) {
                low[u] = min(low[u], low[v]);
            } else if (low[v] > dfn[u]) {
                top--;
                delta = max(delta, g[v] + 1);
            } else {
                delta = max(delta, dpOnCycle(u, v));
            }
        } else if (dfn[v] < dfn[u]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    g[u] = f[u] + delta;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    cntg = 1;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    tarjan(1, 0);
    cout << g[1] << "\n";
    return 0;
}