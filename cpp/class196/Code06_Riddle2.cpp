// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code06_Riddle2
// 题目：谜语 · 洛谷 P6378 [PA2010] Riddle
//   同一道题的 C++ 版（原 java 文件里是注释掉的 C++，这里整理成合法 cpp）。
//   每阵营至少一个关键点 + 每条边至少一个端点关键，判可行，输出 TAK / NIE。
// 题目链接：https://www.luogu.com.cn/problem/P6378
// 原文件  ：src/class196/Code06_Riddle2.java（内容为注释掉的 C++）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Riddle2.cpp -o Code06_Riddle2
// 说明    ：ACM 模式；本版用递归 tarjan，点数到 5*10^6 时栈会爆，
//           实际提交请换 Code06_Riddle1 的迭代版（原 java 也是两版并存、调迭代版）。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 5000001;
const int MAXM = 10000001;
int n, m, k, w, cntt;
int arr[MAXN];

int head[MAXN];
int nxt[MAXM];
int to[MAXM];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sccCnt;

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

// 前后缀优化建图
void link() {
    cntt++;
    addEdge(cntt, arr[1] + n);
    for (int i = 2; i <= w; i++) {
        cntt++;
        addEdge(cntt, arr[i] + n);
        addEdge(arr[i], cntt - 1);
        addEdge(cntt, cntt - 1);
    }
    cntt++;
    addEdge(cntt, arr[w] + n);
    for (int i = w - 1; i >= 1; i--) {
        cntt++;
        addEdge(cntt, arr[i] + n);
        addEdge(arr[i], cntt - 1);
        addEdge(cntt, cntt - 1);
    }
}

void tarjan(int u) {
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

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    cntt = n << 1;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge(u + n, v);
        addEdge(v + n, u);
    }
    for (int i = 1; i <= k; i++) {
        cin >> w;
        for (int j = 1; j <= w; j++) {
            cin >> arr[j];
        }
        link();
    }
    for (int i = 1; i <= cntt; i++) {
        if (dfn[i] == 0) {
            tarjan(i);
        }
    }
    bool check = true;
    for (int i = 1; i <= n; i++) {
        if (belong[i] == belong[i + n]) {
            check = false;
            break;
        }
    }
    cout << (check ? "TAK" : "NIE") << "\n";
    return 0;
}
#endif