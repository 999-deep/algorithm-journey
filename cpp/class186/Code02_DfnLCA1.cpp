// ============================================================
// 第 186 集 dfn 序求 LCA · Code02_DfnLCA1
// 题目：最近公共祖先（LCA）· 洛谷 P3379
//   n 个点、n-1 条边的树，给定树头 root；m 次询问 u v，输出 u 和 v 的最近公共祖先。
//   1 <= n, m <= 5 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3379
// 原文件  ：src/class186/Code02_DfnLCA1.java（dfn 序 + ST 表，java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DfnLCA1.cpp -o Code02_DfnLCA1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           和欧拉序版相比只省了「回退时再记一次」，欧拉序长 2n-1，dfn 序只长 n。
//           n = 5 * 10^5 的链上 java 必爆栈，原码同样改成了手写栈迭代 dfs（dfs2）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// dfn序求LCA模版（洛谷）
// 一共有n个节点，给定n-1条边，所有节点组成一棵树，给定树头root
// 一共有m条查询，格式 u v : 打印u和v的最低公共祖先
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3379
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code02_DfnLCA1 {

    static const int MAXN = 500001;

    static const int MAXP = 20;

    inline static int n, m, root;

    // 链式前向星建图
    inline static int headg[MAXN];

    inline static int nextg[MAXN << 1];

    inline static int tog[MAXN << 1];

    inline static int cntg;

    // dfn 序 + ST 表
    // dfn[u] : u 的先序编号
    inline static int dfn[MAXN];

    inline static int lg2[MAXN];

    // rmq[i][j] : dfn 区间 [i, i + 2^j - 1] 里 dfn 最小的节点的「父亲」
    inline static int rmq[MAXN][MAXP];

    inline static int cntDfn;

    // 讲解118，递归函数改成迭代所需要的栈，每项是 {节点, 父亲, 当前边}
    inline static int stack[MAXN][3];

    inline static int u, f, e;

    inline static int stacksize;

    static void push(int u, int f, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = f;
        stack[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack[stacksize][0];
        f = stack[stacksize][1];
        e = stack[stacksize][2];
    }

    static void addEdge(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static int getUp(int x, int y) {
        return dfn[x] < dfn[y] ? x : y;
    }

    // dfn序递归版，java会爆栈，C++可以通过（深链上 C++ 也可能爆，所以实际用 dfs2）
    // 注意这里记的是父亲 fa，不是自己
    static void dfs1(int u, int fa) {
        dfn[u] = ++cntDfn;
        rmq[dfn[u]][0] = fa;
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa) {
                dfs1(v, u);
            }
        }
    }

    // dfs1迭代版：e == -1 表示刚进这个点，还没遍历边
    static void dfs2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dfn[u] = ++cntDfn;
                rmq[dfn[u]][0] = f;
                e = headg[u];
            } else {
                e = nextg[e];
            }
            if (e != 0) {
                push(u, f, e);
                int v = tog[e];
                if (v != f) {
                    push(v, u, -1);
                }
            }
        }
    }

    static void buildRmq() {
        // dfs1(root, 0);
        dfs2(root, 0);
        for (int i = 2; i <= n; i++) {
            lg2[i] = lg2[i >> 1] + 1;
        }
        for (int pre = 0, cur = 1; cur <= lg2[n]; pre++, cur++) {
            for (int i = 1; i + (1 << cur) - 1 <= n; i++) {
                rmq[i][cur] = getUp(rmq[i][pre], rmq[i + (1 << pre)][pre]);
            }
        }
    }

    static int getLCA(int x, int y) {
        if (x == y) {
            return x;
        }
        x = dfn[x];
        y = dfn[y];
        if (x > y) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        // 掐掉左端点，区间变成 (dfn[x], dfn[y]]，取里面 dfn 最小的节点的父亲
        x++;
        int k = lg2[y - x + 1];
        return getUp(rmq[x][k], rmq[y - (1 << k) + 1][k]);
    }

};

// 读写工具类：照搬原 java 的 FastReader，fread 版比 cin 快一截
struct FastReader {
    static const int BUFSIZE = 1 << 16;
    char buffer[BUFSIZE];
    int ptr = 0, len = 0;

    int readByte() {
        if (ptr >= len) {
            len = (int) fread(buffer, 1, BUFSIZE, stdin);
            ptr = 0;
            if (len <= 0) {
                return -1;
            }
        }
        return (unsigned char) buffer[ptr++];
    }

    int nextInt() {
        int c;
        do {
            c = readByte();
        } while (c != -1 && c <= ' ');
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        int val = 0;
        while (c != -1 && c > ' ') {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code02_DfnLCA1;
    FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::root = in.nextInt();
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    C::buildRmq();
    for (int i = 1, u, v; i <= C::m; i++) {
        u = in.nextInt();
        v = in.nextInt();
        cout << C::getLCA(u, v) << '\n';
    }
    return 0;
}
#endif