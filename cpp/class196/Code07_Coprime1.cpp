// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code07_Coprime1
// 题目：互质 · 洛谷 AT_abc210_f / AtCoder ABC210 F - Coprime Solitaire
//   n 张卡片，第 i 张有两个候选值 a、b，每张选一个；
//   要求任意两张卡片选出的值都互质。可行输出 Yes，否则 No。
// 题目链接：https://atcoder.jp/contests/abc210/tasks/abc210_f
// 原文件  ：src/class196/Code07_Coprime1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Coprime1.cpp -o Code07_Coprime1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           关键点：不互质 <=> 共享质因子；按质因子分组后，
//           "组内至多选一个" 用前后缀优化建图，把 O(值域^2) 的边压成 O(n log V)。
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

struct Code07_Coprime1 {

    static const int MAXN = 1000001;
    static const int MAXV = 2000001;
    static const int MAXM = 3000001;

    static inline int n, cntt, maxv;
    static inline int ab[MAXN];

    // 利用欧拉筛生成最小质因子表
    static inline bool vis[MAXV];
    static inline int prime[MAXV];
    static inline int minp[MAXV];
    static inline int cntp;

    // 质因子、拥有这个质因子的数字编号
    // 排序后得到每个质因子的数字编号列表
    // 原 java 是 int[cnta][2] + Arrays.sort(比较器)，这里用 std::array
    // 的字典序排序，(质因子, 编号) 的次序和原比较器完全一致
    static inline array<int, 2> arr[MAXN];
    static inline int cnta;

    static inline int head[MAXN];
    static inline int nxt[MAXM];
    static inline int to[MAXM];
    static inline int cntg;

    static inline int dfn[MAXN];
    static inline int low[MAXN];
    static inline int cntd;

    static inline int sta[MAXN];
    static inline int top;

    static inline int belong[MAXN];
    static inline int sccCnt;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static int other(int x) {
        return x <= n ? (x + n) : (x - n);
    }

    // 欧拉筛，讲解097
    // 利用欧拉筛的过程，生成最小质因子表
    static void euler() {
        for (int i = 2; i <= maxv; i++) {
            if (!vis[i]) {
                prime[++cntp] = i;
                minp[i] = i;
            }
            for (int j = 1, p, v; j <= cntp; j++) {
                p = prime[j];
                v = i * p;
                if (v > maxv) {
                    break;
                }
                vis[v] = true;
                minp[v] = p;
                if (i % p == 0) {
                    break;
                }
            }
        }
    }

    // 质因子分解
    static void decompose() {
        for (int i = 1; i <= (n << 1); i++) {
            for (int v = ab[i], p = minp[v]; v > 1; p = minp[v]) {
                arr[++cnta][0] = p;
                arr[cnta][1] = i;
                while (v % p == 0) {
                    v /= p;
                }
            }
        }
    }

    // 前后缀优化建图
    static void link() {
        sort(arr + 1, arr + cnta + 1);
        for (int l = 1, r = 1; l <= cnta; l = ++r) {
            while (r + 1 <= cnta && arr[l][0] == arr[r + 1][0]) {
                r++;
            }
            cntt++;
            addEdge(cntt, other(arr[l][1]));
            for (int i = l + 1; i <= r; i++) {
                cntt++;
                addEdge(cntt, other(arr[i][1]));
                addEdge(arr[i][1], cntt - 1);
                addEdge(cntt, cntt - 1);
            }
            cntt++;
            addEdge(cntt, other(arr[r][1]));
            for (int i = r - 1; i >= l; i--) {
                cntt++;
                addEdge(cntt, other(arr[i][1]));
                addEdge(arr[i][1], cntt - 1);
                addEdge(cntt, cntt - 1);
            }
        }
    }

    // 递归版（本题点数量级 10^6，递归有爆栈风险，仅作对照）
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v);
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

    static void solve() {
        FastReader in;
        n = in.nextInt();
        cntt = n << 1;
        for (int i = 1, a, b; i <= n; i++) {
            a = in.nextInt();
            b = in.nextInt();
            ab[i] = a;
            ab[i + n] = b;
            maxv = max(maxv, max(a, b));
        }
        euler();
        decompose();
        link();
        for (int i = 1; i <= cntt; i++) {
            if (dfn[i] == 0) {
                tarjan1(i);
            }
        }
        bool check = true;
        for (int i = 1; i <= n; i++) {
            if (belong[i] == belong[i + n]) {
                check = false;
                break;
            }
        }
        cout << (check ? "Yes" : "No") << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code07_Coprime1::solve();
    return 0;
}
#endif