// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code08_RadioStations1
// 题目：电台 · Codeforces 1215F / 洛谷 CF1215F
//   频率范围 [1, f] 上选一个固定频率 ansx；p 个电台，第 i 个只能覆盖 [l[i], r[i]]，
//   只有区间包含 ansx 的电台才能签约。另有 n 条「u 或 v 至少签一个」、
//   m 条「u 和 v 不能同时签」。求任意方案：先输出签约数量与 ansx，再输出所有签约电台。
//   无解输出 -1。
// 题目链接：https://codeforces.com/problemset/problem/1215/F
// 原文件  ：src/class196/Code08_RadioStations1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_RadioStations1.cpp -o Code08_RadioStations1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           频率 ansx 用前后缀辅助点编码，区间"包含 ansx"拆成 O(1) 条蕴含边。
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

struct Code08_RadioStations1 {

    static const int MAXN = 400001;
    static const int MAXT = 2000001;
    static const int MAXM = 4000001;

    static inline int n, p, f, m, cntt;

    static inline int l[MAXN];
    static inline int r[MAXN];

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

    static inline int pre[MAXN];
    static inline int suf[MAXN];

    static inline int ansx;
    static inline int pick[MAXN];
    static inline int siz;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void link() {
        // pre[i] : ansx >= i；suf[i] : ansx <= i
        pre[1] = ++cntt;
        for (int i = 2; i <= f; i++) {
            pre[i] = ++cntt;
            addEdge(pre[i - 1], pre[i]);
        }
        suf[f] = ++cntt;
        for (int i = f - 1; i >= 1; i--) {
            suf[i] = ++cntt;
            addEdge(suf[i + 1], suf[i]);
        }
        for (int i = 1; i <= p; i++) {
            addEdge(i, pre[r[i]]);
            addEdge(i, suf[l[i]]);
            if (l[i] - 1 >= 1) {
                addEdge(pre[l[i] - 1], i + p);
            }
            if (r[i] + 1 <= f) {
                addEdge(suf[r[i] + 1], i + p);
            }
        }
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

    static bool compute() {
        bool check = true;
        for (int i = 1; i <= p; i++) {
            if (belong[i] == belong[i + p]) {
                check = false;
                break;
            } else if (belong[i] < belong[i + p]) {
                ansx = max(ansx, l[i]);
                pick[++siz] = i;
            }
        }
        return check;
    }

    static void solve() {
        FastReader in;
        n = in.nextInt();
        p = in.nextInt();
        f = in.nextInt();
        m = in.nextInt();
        cntt = p << 1;
        // 节点 i : 电台 i 签约；节点 i + p : 电台 i 不签约
        // 要求 u 或 v：u 不签 -> v 签
        for (int i = 1, u, v; i <= n; i++) {
            u = in.nextInt();
            v = in.nextInt();
            addEdge(u + p, v);
            addEdge(v + p, u);
        }
        for (int i = 1; i <= p; i++) {
            l[i] = in.nextInt();
            r[i] = in.nextInt();
        }
        link();
        // 限制 u、v 不能同签：u 签 -> v 不签
        for (int i = 1, u, v; i <= m; i++) {
            u = in.nextInt();
            v = in.nextInt();
            addEdge(u, v + p);
            addEdge(v, u + p);
        }
        for (int i = 1; i <= cntt; i++) {
            if (dfn[i] == 0) {
                tarjan(i);
            }
        }
        bool check = compute();
        if (check) {
            cout << siz << " " << ansx << "\n";
            for (int i = 1; i <= siz; i++) {
                cout << pick[i] << " ";
            }
        } else {
            cout << -1 << "\n";
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code08_RadioStations1::solve();
    return 0;
}
#endif