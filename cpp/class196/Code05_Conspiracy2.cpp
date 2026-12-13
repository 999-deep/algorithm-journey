// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code05_Conspiracy2
// 题目：同谋者 · 洛谷 P3513 [POI2011] KON-Conspiracy / LOJ 2155
//   同一道题的 C++ 版（原 java 文件里是注释掉的 C++，这里整理成合法 cpp）。
//   交流队两两认识、保密队两两不认识、两队非空，求方案数；无解输出 0。
// 题目链接：https://www.luogu.com.cn/problem/P3513
// 原文件  ：src/class196/Code05_Conspiracy2.java（内容为注释掉的 C++）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Conspiracy2.cpp -o Code05_Conspiracy2
// 说明    ：本题空间限制很紧，只有 C++ 这份能过；递归 tarjan，2n 最多 10000 层。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 5001;
const int MAXT = MAXN << 1;
const int MAXM = MAXN * MAXN;
int n, k, x;
bool know[MAXN][MAXN];

int head[MAXT];
int nxt[MAXM];
int to[MAXM];
int cntg;

int dfn[MAXT];
int low[MAXT];
int cntd;

int sta[MAXT];
int top;

int belong[MAXT];
int sccCnt;

int team1[MAXN];
int team2[MAXN];
int cnt1, cnt2;

int other[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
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

int compute() {
    for (int i = 1; i <= n; i++) {
        if (belong[i] == belong[i + n]) {
            return 0;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (belong[i] < belong[i + n]) {
            team1[++cnt1] = i;
        } else {
            team2[++cnt2] = i;
        }
    }
    int ans = cnt1 > 0 && cnt2 > 0 ? 1 : 0;
    for (int i = 1, a, b; i <= cnt1; i++) {
        a = team1[i];
        for (int j = 1; j <= cnt2; j++) {
            b = team2[j];
            if (know[a][b]) {
                other[a] = other[a] == 0 ? b : -1;
            } else {
                other[b] = other[b] == 0 ? a : -1;
            }
        }
    }
    if (cnt1 > 1) {
        for (int i = 1; i <= cnt1; i++) {
            if (other[team1[i]] == 0) {
                ans++;
            }
        }
    }
    if (cnt2 > 1) {
        for (int i = 1; i <= cnt2; i++) {
            if (other[team2[i]] == 0) {
                ans++;
            }
        }
    }
    for (int i = 1, a, b; i <= cnt1; i++) {
        a = team1[i];
        for (int j = 1; j <= cnt2; j++) {
            b = team2[j];
            if (know[a][b]) {
                if (other[a] == b && other[b] == 0) {
                    ans++;
                }
            } else {
                if (other[b] == a && other[a] == 0) {
                    ans++;
                }
            }
        }
    }
    return ans;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> k;
        for (int j = 1; j <= k; j++) {
            cin >> x;
            know[i][x] = true;
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (know[i][j]) {
                addEdge(i + n, j);
                addEdge(j + n, i);
            } else {
                addEdge(i, j + n);
                addEdge(j, i + n);
            }
        }
    }
    for (int i = 1; i <= (n << 1); i++) {
        if (dfn[i] == 0) {
            tarjan(i);
        }
    }
    int ans = compute();
    cout << ans << "\n";
    return 0;
}
#endif