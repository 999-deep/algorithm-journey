// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code05_Conspiracy1
// 题目：同谋者 · 洛谷 P3513 [POI2011] KON-Conspiracy / LOJ 2155
//   n 个人分成两队：交流队内部两两都认识，保密队内部两两都不认识，
//   两队都不能为空。给定认识关系（对称），求分组方案数；无方案输出 0。
// 题目链接：https://www.luogu.com.cn/problem/P3513
// 原文件  ：src/class196/Code05_Conspiracy1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Conspiracy1.cpp -o Code05_Conspiracy1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           原 java 注释说 java 版过不了（空间限制很紧），C++ 版才能过；
//           这里照原逻辑转，邻接矩阵 + 链式前向星，静态区约 230MB。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct FastReader {
    static const int BUFSZ = 1 << 16;
    char buffer[BUFSZ];
    int ptr = 0, len = 0;

    int readByte() {
        if (ptr >= len) {
            len = (int)fread(buffer, 1, BUFSZ, stdin);
            ptr = 0;
            if (len <= 0) {
                return -1;
            }
        }
        return (unsigned char)buffer[ptr++];
    }

    int nextInt() {
        int c;
        do {
            c = readByte();
        } while (c <= ' ' && c != -1);
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        int val = 0;
        while (c > ' ' && c != -1) {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    }
};

struct Code05_Conspiracy1 {

    static const int MAXN = 5001;
    static const int MAXT = MAXN << 1;
    static const int MAXM = MAXN * MAXN;

    static inline int n, k, x;
    static inline bool know[MAXN][MAXN];

    static inline int head[MAXT];
    static inline int nxt[MAXM];
    static inline int to[MAXM];
    static inline int cntg;

    static inline int dfn[MAXT];
    static inline int low[MAXT];
    static inline int cntd;

    static inline int sta[MAXT];
    static inline int top;

    static inline int belong[MAXT];
    static inline int sccCnt;

    static inline int team1[MAXN];
    static inline int team2[MAXN];
    static inline int cnt1, cnt2;

    // 如果i在交流队
    // other[i] >= 1，表示i认识保密队中的人的编号
    // other[i] == 0，表示i不认识保密队中的所有人
    // other[i] == -1，表示i认识保密队中的人数，不止一个
    //
    // 如果i在保密队
    // other[i] >= 1，表示i不认识交流队中的人的编号
    // other[i] == 0，表示i认识交流队中的所有人
    // other[i] == -1，表示i不认识交流队中的人数，不止一个
    static inline int other[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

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

    static int compute() {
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

    static void solve() {
        FastReader in;
        n = in.nextInt();
        for (int i = 1; i <= n; i++) {
            k = in.nextInt();
            for (int j = 1; j <= k; j++) {
                x = in.nextInt();
                know[i][x] = true;
            }
        }
        // 节点 i：i 在交流队；节点 i + n：i 在保密队
        // 认识 (i, j)：两人不能在保密队同为「不认识」，用 2-SAT 的两条蕴含表达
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
        cout << compute() << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code05_Conspiracy1::solve();
    return 0;
}
#endif