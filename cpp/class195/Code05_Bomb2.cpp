// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code05_Bomb2
// 题目：炸弹（洛谷 P5025）—— 原作者给的 C++ 版
//   原 java 文件 Code05_Bomb2.java 里整段是注释掉的 C++，
//   这里原样整理成合法 cpp，逻辑与 Code05_Bomb1 一致，
//   区别是这一版直接用递归 tarjan（链状图 n 大时有爆栈风险）。
// 题目链接：https://www.luogu.com.cn/problem/P5025
// 原文件  ：src/class195/Code05_Bomb2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Bomb2.cpp -o Code05_2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 500001;
const int MAXT = MAXN * 5;
const int MAXE = MAXN * 20;
const int INF = 1 << 30;
const int MOD = 1000000007;
int n;
ll location[MAXN];
ll radius[MAXN];

int a[MAXE];
int b[MAXE];
int cnte;

int head[MAXT];
int nxt[MAXE];
int to[MAXE];
int cntg;

int rangel[MAXT];
int ranger[MAXT];
int ls[MAXT];
int rs[MAXT];
int root;
int cntt;

int dfn[MAXT];
int low[MAXT];
int cntd;
int sta[MAXT];
int top;

int belong[MAXT];
int mostl[MAXT];
int mostr[MAXT];
int sccCnt;

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

void saveEdge(int u, int v) {
    a[++cnte] = u;
    b[cnte] = v;
}

int lower(ll num) {
    int l = 1, r = n, mid, ans = n + 1;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (location[mid] >= num) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

int build(int l, int r) {
    int rt;
    if (l == r) {
        rt = l;
    } else {
        rt = ++cntt;
        int mid = (l + r) >> 1;
        ls[rt] = build(l, mid);
        rs[rt] = build(mid + 1, r);
        addEdge(ls[rt], rt);
        addEdge(rs[rt], rt);
        saveEdge(ls[rt], rt);
        saveEdge(rs[rt], rt);
    }
    rangel[rt] = l;
    ranger[rt] = r;
    return rt;
}

void rangeToX(int jobl, int jobr, int jobx, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(i, jobx);
        saveEdge(i, jobx);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            rangeToX(jobl, jobr, jobx, l, mid, ls[i]);
        }
        if (jobr > mid) {
            rangeToX(jobl, jobr, jobx, mid + 1, r, rs[i]);
        }
    }
}

// 递归 tarjan：原 C++ 版就是这么写的，链状图上深度可达 O(n)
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
        mostl[sccCnt] = INF;
        mostr[sccCnt] = -INF;
        int pop;
        do {
            pop = sta[top--];
            belong[pop] = sccCnt;
            mostl[sccCnt] = min(mostl[sccCnt], rangel[pop]);
            mostr[sccCnt] = max(mostr[sccCnt], ranger[pop]);
        } while (pop != u);
    }
}

void condense() {
    cntg = 0;
    for (int i = 1; i <= sccCnt; i++) {
        head[i] = 0;
    }
    for (int i = 1; i <= cnte; i++) {
        int scc1 = belong[a[i]];
        int scc2 = belong[b[i]];
        if (scc1 != scc2) {
            addEdge(scc1, scc2);
        }
    }
}

void dpOnDAG() {
    for (int u = sccCnt; u > 0; u--) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            mostl[v] = min(mostl[v], mostl[u]);
            mostr[v] = max(mostr[v], mostr[u]);
        }
    }
}

int query(int u) {
    int scc = belong[u];
    int num = mostr[scc] - mostl[scc] + 1;
    return num;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    cntt = n;
    for (int i = 1; i <= n; i++) {
        cin >> location[i] >> radius[i];
    }
    root = build(1, n);
    for (int i = 1; i <= n; i++) {
        int l = lower(location[i] - radius[i]);
        int r = lower(location[i] + radius[i] + 1) - 1;
        rangeToX(l, r, i, 1, n, root);
    }
    for (int i = 1; i <= cntt; i++) {
        if (dfn[i] == 0) {
            tarjan(i);
        }
    }
    condense();
    dpOnDAG();
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = (ans + 1LL * query(i) * i) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
#endif