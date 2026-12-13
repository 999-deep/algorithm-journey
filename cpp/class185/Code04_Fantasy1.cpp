// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code04_Fantasy1
// 题目：幻想乡战略游戏（洛谷 P3345）
//   n 个点的带权树，每个点有「兵力」。m 次操作，每次给 x 增加 v 兵力，
//   然后回答：把补给站建在哪个点，能让 sum(兵力 × 到补给站距离) 最小？
//   输出这个最小值（每次询问后都要输出）。
//   1 <= n、m <= 10^5，边权 <= 1000。
// 题目链接：https://www.luogu.com.cn/problem/P3345
// 原文件  ：src/class185/Code04_Fantasy1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Fantasy1.cpp -o Code04_Fantasy1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           主流程用迭代 dfs3/dfs4/getSize2，递归版原样留在类里对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 这题不用线段树，点分树上只存三个数：
//   sum[u]        ：u 的重心子树里的总兵力
//   addCost[u]    ：u 的重心子树里所有点到 u 的「兵力 × 距离」之和
//   minusCost[u]  ：u 的重心子树里所有点到 centfa[u] 的「兵力 × 距离」之和
// 于是 query(x) = 「所有点到 x 的带权距离和」，沿重心树容斥即可。
// 求最优点：从重心树根往下走——如果某个邻居 v 的 query(v) 更小，
// 最优解一定在 v 那一侧，而 v 所在的重心子树根是 cent[边]，直接递归过去。
// 因为重心树高 O(log n)，每次询问最多 O(log n) 步，每步 O(log n) 容斥。
struct Code04_Fantasy1 {

    static const int MAXN = 100001;
    inline static int n, m;

    // 链式前向星（cent[e]：这条边指向的那棵重心子树的根）
    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cent[MAXN << 1];
    inline static int cntg;

    // 重链剖分
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];
    inline static int dist[MAXN];

    // 点分治
    inline static bool vis[MAXN];
    inline static int centfa[MAXN];

    // 点分树上的三个统计量
    inline static long long sum[MAXN];
    inline static long long addCost[MAXN];
    inline static long long minusCost[MAXN];

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack[MAXN][5];
    inline static int u, f, a, b, e;
    inline static int stacksize;

    static void push(int u, int f, int a, int b, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = f;
        stack[stacksize][2] = a;
        stack[stacksize][3] = b;
        stack[stacksize][4] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack[stacksize][0];
        f = stack[stacksize][1];
        a = stack[stacksize][2];
        b = stack[stacksize][3];
        e = stack[stacksize][4];
    }

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 重链剖分收集信息递归版，java 会爆栈，C++ 不会
    static void dfs1(int u, int f, int dis) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        dist[u] = dis;
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != f) {
                dfs1(v, u, dis + w);
            }
        }
        for (int ei = head[u], v; ei > 0; ei = nxt[ei]) {
            v = to[ei];
            if (v != f) {
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    // 根据重儿子剖分的递归版，java 会爆栈，C++ 不会
    static void dfs2(int u, int t) {
        top[u] = t;
        if (son[u] == 0) {
            return;
        }
        dfs2(son[u], t);
        for (int e = head[u], v; e > 0; e = nxt[e]) {
            v = to[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    // dfs1 改成迭代版
    static void dfs3(int cur, int father, int distance) {
        stacksize = 0;
        push(cur, father, distance, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                fa[u] = f;
                dep[u] = dep[f] + 1;
                dist[u] = a;
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, a, 0, e);
                int v = to[e];
                int w = weight[e];
                if (v != f) {
                    push(v, u, a + w, 0, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f) {
                        siz[u] += siz[v];
                        if (son[u] == 0 || siz[son[u]] < siz[v]) {
                            son[u] = v;
                        }
                    }
                }
            }
        }
    }

    // dfs2 改成迭代版
    static void dfs4(int cur, int tag) {
        stacksize = 0;
        push(cur, 0, 0, tag, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                top[u] = b;
                if (son[u] == 0) {
                    continue;
                }
                push(u, 0, 0, b, -2);
                push(son[u], 0, 0, b, -1);
                continue;
            } else if (e == -2) {
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, 0, 0, b, e);
                int v = to[e];
                if (v != fa[u] && v != son[u]) {
                    push(v, 0, 0, v, -1);
                }
            }
        }
    }

    static int getLca(int a, int b) {
        while (top[a] != top[b]) {
            if (dep[top[a]] <= dep[top[b]]) {
                b = fa[top[b]];
            } else {
                a = fa[top[a]];
            }
        }
        return dep[a] <= dep[b] ? a : b;
    }

    static int getDist(int x, int y) {
        return dist[x] + dist[y] - (dist[getLca(x, y)] << 1);
    }

    // 找重心需要计算子树大小的递归版，java 会爆栈，C++ 不会
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // getSize1 的迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, 0, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f && !vis[v]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static int getCentroid(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    static void centroidTree(int u, int fa) {
        centfa[u] = fa;
        vis[u] = true;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                int nextCent = getCentroid(v, u);
                cent[e] = nextCent;
                centroidTree(nextCent, u);
            }
        }
    }

    static void add(int x, int v) {
        sum[x] += v;
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            sum[fa] += v;
            addCost[fa] += 1LL * v * dist;
            minusCost[cur] += 1LL * v * dist;
        }
    }

    static long long query(int x) {
        long long ans = addCost[x];
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            ans += addCost[fa];
            ans -= minusCost[cur];
            ans += (sum[fa] - sum[cur]) * dist;
        }
        return ans;
    }

    static long long compute(int u) {
        long long ans = query(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (query(v) < ans) {
                return compute(cent[e]);
            }
        }
        return ans;
    }

    // 读写工具类
    struct FastReader {
        static const int BUFFER_SIZE = 1 << 16;
        char buffer[BUFFER_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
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
};

#ifndef NO_MAIN
int main() {
    using C = Code04_Fantasy1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1, u, v, w; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        w = in.nextInt();
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    // C::dfs1(1, 0, 0);
    // C::dfs2(1, 1);
    C::dfs3(1, 0, 0);
    C::dfs4(1, 1);
    int root = C::getCentroid(1, 0);
    C::centroidTree(root, 0);
    for (int i = 1, x, v; i <= C::m; i++) {
        x = in.nextInt();
        v = in.nextInt();
        C::add(x, v);
        printf("%lld\n", C::compute(root));
    }
    return 0;
}
#endif
