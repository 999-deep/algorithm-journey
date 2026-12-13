// ============================================================
// 第 186 集 欧拉序求 LCA · Code01_EulerLCA1
// 题目：最近公共祖先（LCA）· 洛谷 P3379
//   n 个点、n-1 条边的树，给定树头 root；m 次询问 u v，输出 u 和 v 的最近公共祖先。
//   1 <= n, m <= 5 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3379
// 原文件  ：src/class186/Code01_EulerLCA1.java（欧拉序 + ST 表，java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_EulerLCA1.cpp -o Code01_EulerLCA1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           n 最大 5 * 10^5，一条链上递归深度也是 5 * 10^5，java 必爆栈，
//           所以原码另写了一份手写栈的迭代 dfs（dfs2），main 里调用的就是它。
//           递归版 dfs1 保留做对照，实际不调用。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 欧拉序求LCA模版（洛谷）
// 一共有n个节点，给定n-1条边，所有节点组成一棵树，给定树头root
// 一共有m条查询，格式 u v : 打印u和v的最低公共祖先
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3379
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code01_EulerLCA1 {

    static const int MAXN = 500001;

    static const int MAXP = 20;

    inline static int n, m, root;

    // 链式前向星建图，cntg 从 1 开始，0 当「没有边」的哨兵
    inline static int headg[MAXN];

    inline static int nextg[MAXN << 1];

    inline static int tog[MAXN << 1];

    inline static int cntg;

    // 欧拉序 + ST 表
    // first[u] : u 第一次出现在欧拉序里的下标
    inline static int first[MAXN];

    // lg2[i] : log2(i) 下取整
    inline static int lg2[MAXN << 1];

    // rmq[i][j] : 欧拉序区间 [i, i + 2^j - 1] 里 first 最小的节点
    inline static int rmq[MAXN << 1][MAXP];

    inline static int cntEuler;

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

    // 谁在欧拉序里先出现，谁在树上就更靠上
    static int getUp(int x, int y) {
        return first[x] < first[y] ? x : y;
    }

    // 欧拉序递归版，java会爆栈，C++可以通过（深链上 C++ 也可能爆，所以实际用 dfs2）
    static void dfs1(int u, int fa) {
        first[u] = ++cntEuler;
        rmq[first[u]][0] = u;
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa) {
                dfs1(v, u);
                // 从孩子回来，u 再进一次欧拉序
                rmq[++cntEuler][0] = u;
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
                first[u] = ++cntEuler;
                rmq[first[u]][0] = u;
                e = headg[u];
            } else {
                // 刚从一个孩子回来，u 再进一次欧拉序
                if (tog[e] != f) {
                    rmq[++cntEuler][0] = u;
                }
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
        for (int i = 2; i <= cntEuler; i++) {
            lg2[i] = lg2[i >> 1] + 1;
        }
        for (int pre = 0, cur = 1; cur <= lg2[cntEuler]; pre++, cur++) {
            for (int i = 1; i + (1 << cur) - 1 <= cntEuler; i++) {
                rmq[i][cur] = getUp(rmq[i][pre], rmq[i + (1 << pre)][pre]);
            }
        }
    }

    static int getLCA(int x, int y) {
        x = first[x];
        y = first[y];
        if (x > y) {
            int tmp = x;
            x = y;
            y = tmp;
        }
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
    using C = Code01_EulerLCA1;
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