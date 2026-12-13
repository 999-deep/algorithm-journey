// ============================================================
// 第 197 集【挺难】2-SAT与优化建图的更多题目  ·  Code03_BinaryCode1
// 题目：编码（洛谷 P6965 [NEERC2016] Binary Code）
//    n 个 01 串，每个串里最多一个 '?'，'?' 必须填 0 或 1。
//    要求填完后任意一个串都不是另一个串的前缀；输出任一方案，无解输出 NO。
// 题目链接：https://www.luogu.com.cn/problem/P6965
// 原文件  ：src/class197/Code03_BinaryCode1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_BinaryCode1.cpp -o Code03
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//          第 i 个串填 '0' 记作变量 i 为真、填 '1' 记作 i+n 为真（2-SAT）。
//          「不能互为前缀」用前缀树（Trie）优化建图：
//          每个 Trie 点挂两条链 up/down，把「同一点的所有串至多留一个」压成 O(1) 条边。
//          原 java 里同时给了 tarjan 的递归版 tarjan1 和迭代版 tarjan2，
//          main 里调用的是迭代版（tarjan1 被注释掉），这里两版都保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_BinaryCode1 {

    static const int MAXN = 500001;
    static const int MAXP = 1000002;
    static const int MAXT = 5000001;
    static const int MAXE = 10000001;

    inline static int n, cntt;

    // 每个字符串，有两个决定，所以得到两个决定串
    inline static string arr[MAXN << 1];

    // 2-SAT 建图
    inline static int headg[MAXT];
    inline static int nextg[MAXE];
    inline static int tog[MAXE];
    inline static int cntg;

    // 前缀树优化建图
    inline static int tree[MAXP][2];
    inline static int fa[MAXP];
    inline static int up[MAXP];
    inline static int down[MAXP];
    inline static int cntp;

    // 前缀树的节点 x，拥有哪些决定串，用链式前向星实现
    inline static int headx[MAXP];
    inline static int nextx[MAXP];
    inline static int tox[MAXP];
    inline static int cntx;

    // 相同的决定串构成一组，进行前后缀优化建图
    inline static int group[MAXN];
    inline static int gsiz;

    inline static int dfn[MAXT];
    inline static int low[MAXT];
    inline static int cntd;

    inline static int sta[MAXT];
    inline static int top;

    inline static int belong[MAXT];
    inline static int sccCnt;

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stau[MAXT];
    inline static int stas[MAXT];
    inline static int stae[MAXT];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int u, int status, int e) {
        stau[stacksize] = u;
        stas[stacksize] = status;
        stae[stacksize] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stau[stacksize];
        status = stas[stacksize];
        e = stae[stacksize];
    }

    static void addEdge(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    // 递归版：边数上千万、链可以很长，递归深度最坏 O(点数)，
    // 在 Windows 上容易爆栈，所以 main 用的是下面的迭代版。
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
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

    // 迭代版：用显式栈模拟，status=-1 表示「刚进入 u」，
    // 0 表示「从子节点 v 回溯」、1 表示「碰到一条已访问过的边」
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = headg[u];
            } else {
                v = tog[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                }
                if (status == 1 && belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nextg[e];
            }
            if (e != 0) {
                v = tog[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    int pop;
                    do {
                        pop = sta[top--];
                        belong[pop] = sccCnt;
                    } while (pop != u);
                }
            }
        }
    }

    static int other(int x) {
        return x <= n ? x + n : x - n;
    }

    static void addGroup(int u, int x) {
        nextx[++cntx] = headx[u];
        tox[cntx] = x;
        headx[u] = cntx;
    }

    // 把决定串 x 插进 Trie，并在 Trie 上挂 2-SAT 边
    static void insert(int x) {
        string str = arr[x];
        int cur = 1;
        for (int si = 0; si < (int)str.length(); si++) {
            int path = str[si] == '0' ? 0 : 1;
            if (tree[cur][path] == 0) {
                tree[cur][path] = ++cntp;
                fa[cntp] = cur;
                up[cntp] = ++cntt;
                down[cntp] = ++cntt;
                addEdge(up[cntp], up[cur]);
                addEdge(down[cur], down[cntp]);
            }
            cur = tree[cur][path];
        }
        // 若 x 成立：祖先链上的串都必须被替换掉（取反），自己这一支也不能再留别的串
        addEdge(x, up[fa[cur]]);
        addEdge(up[cur], other(x));
        addEdge(x, down[cur]);
        addEdge(down[fa[cur]], other(x));
        addGroup(cur, x);
    }

    static void groupLink() {
        if (gsiz > 1) {
            cntt++;
            addEdge(cntt, other(group[1]));
            for (int i = 2; i <= gsiz; i++) {
                cntt++;
                addEdge(cntt, other(group[i]));
                addEdge(group[i], cntt - 1);
                addEdge(cntt, cntt - 1);
            }
            cntt++;
            addEdge(cntt, other(group[gsiz]));
            for (int i = gsiz - 1; i >= 1; i--) {
                cntt++;
                addEdge(cntt, other(group[i]));
                addEdge(group[i], cntt - 1);
                addEdge(cntt, cntt - 1);
            }
        }
    }

    static void buildGraph() {
        cntt = n << 1;
        cntp = 1;
        up[1] = ++cntt;
        down[1] = ++cntt;
        for (int x = 1; x <= n << 1; x++) {
            insert(x);
        }
        for (int u = 1; u <= cntp; u++) {
            gsiz = 0;
            for (int e = headx[u]; e > 0; e = nextx[e]) {
                group[++gsiz] = tox[e];
            }
            groupLink();
        }
    }

    // 把原串变成两个决定串，同时处理「没有 '?'」的强制选择
    static void addString(int i, string s) {
        int mark = -1;
        for (int si = 0; si < (int)s.length(); si++) {
            if (s[si] == '?') {
                mark = si;
                break;
            }
        }
        if (mark == -1) {
            // 已经确定：若首字符是 '0'，说明 i 必真，边 i+n -> i（选 1 就矛盾）
            if (s[0] == '0') {
                addEdge(i + n, i);
            } else {
                addEdge(i, i + n);
            }
            mark = 0;
        }
        s[mark] = '0';
        arr[i] = s;
        s[mark] = '1';
        arr[i + n] = s;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_BinaryCode1;
    cin >> C::n;
    string s;
    for (int i = 1; i <= C::n; i++) {
        cin >> s;
        C::addString(i, s);
    }
    C::buildGraph();
    for (int i = 1; i <= C::n << 1; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);
            C::tarjan2(i);
        }
    }
    bool check = true;
    for (int i = 1; i <= C::n; i++) {
        if (C::belong[i] == C::belong[i + C::n]) {
            check = false;
            break;
        }
    }
    if (check) {
        cout << "YES" << "\n";
        for (int i = 1; i <= C::n; i++) {
            if (C::belong[i] < C::belong[i + C::n]) {
                cout << C::arr[i] << "\n";
            } else {
                cout << C::arr[i + C::n] << "\n";
            }
        }
    } else {
        cout << "NO" << "\n";
    }
    return 0;
}
#endif