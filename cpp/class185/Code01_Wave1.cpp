// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code01_Wave1
// 题目：震波（洛谷 P6329，强制在线）
//   树上 n 个点，点权，n-1 条边边权为 1。
//   操作 0 x y：打印「到 x 距离 <= y」的所有点的点权之和
//   操作 1 x y：把 x 的点权改成 y
//   1 <= n、m <= 10^5，1 <= 点权 <= 10^4
// 题目链接：https://www.luogu.com.cn/problem/P6329
// 原文件  ：src/class185/Code01_Wave1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Wave1.cpp -o Code01_Wave1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           主流程用迭代 dfs3/dfs4（原 java 的选择，避免爆栈），
//           递归版 dfs1/dfs2 原样留在类里对照。
//           需要时加 "-Wl,--stack,268435456"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 点分树（动态点分治）的套路：
// 1）先对原树做点分治，得到一棵「重心树」：每个点往它的上级重心连一条边，
//    树高 O(log n)，于是任何一个点往上跳 O(log n) 次就到根。
// 2）每个重心开一棵「以距离为下标」的动态开点线段树：
//    addTree[u] 记「u 的重心子树里所有点，到 u 的距离 -> 点权和」
//    minusTree[u] 记「u 的重心子树里所有点，到 u 的上级重心 centfa[u] 的距离 -> 点权和」
//    （减掉这部分是为了容斥：算 fa 的答案时，u 这棵子树被重复算了一次）
// 3）查询 x 距离 <= k：先拿 addTree[x] 里 [0, k] 的和；
//    再沿途对每个祖先 fa：加上 addTree[fa] 里 [0, k - dist(x,fa)]，
//    减掉 minusTree[cur] 里同样的区间。
// 因为边权都是 1，dist 直接用 LCA 算（重链剖分）。
struct Code01_Wave1 {

    static const int MAXN = 100001;
    static const int MAXT = 10000001;

    inline static int n, m;
    inline static int arr[MAXN];

    // 链式前向星
    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    // 重链剖分
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];

    // 点分治
    inline static bool vis[MAXN];
    inline static int centfa[MAXN];

    // 两棵动态开点线段树
    inline static int addTree[MAXN];
    inline static int minusTree[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int sum[MAXT];
    inline static int cntt;

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack[MAXN][4];
    inline static int u, f, t, e;
    inline static int stacksize;

    static void push(int u, int f, int t, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = f;
        stack[stacksize][2] = t;
        stack[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack[stacksize][0];
        f = stack[stacksize][1];
        t = stack[stacksize][2];
        e = stack[stacksize][3];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 重链剖分收集信息递归版，java 会爆栈，C++ 不会
    static void dfs1(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head[u], v; e > 0; e = nxt[e]) {
            v = to[e];
            if (v != f) {
                dfs1(v, u);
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
    static void dfs3(int cur, int father) {
        stacksize = 0;
        push(cur, father, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                fa[u] = f;
                dep[u] = dep[f] + 1;
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, e);
                int v = to[e];
                if (v != f) {
                    push(v, u, 0, -1);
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
        push(cur, 0, tag, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                top[u] = t;
                if (son[u] == 0) {
                    continue;
                }
                push(u, 0, t, -2);
                push(son[u], 0, t, -1);
                continue;
            } else if (e == -2) {
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, 0, t, e);
                int v = to[e];
                if (v != fa[u] && v != son[u]) {
                    push(v, 0, v, -1);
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
        return dep[x] + dep[y] - (dep[getLca(x, y)] << 1);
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
        push(cur, fa, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, -1);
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
                centroidTree(getCentroid(v, u), u);
            }
        }
    }

    static int add(int jobi, int jobv, int l, int r, int i) {
        if (i == 0) {
            i = ++cntt;
        }
        if (l == r) {
            sum[i] += jobv;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[i] = add(jobi, jobv, l, mid, ls[i]);
            } else {
                rs[i] = add(jobi, jobv, mid + 1, r, rs[i]);
            }
            sum[i] = sum[ls[i]] + sum[rs[i]];
        }
        return i;
    }

    static int query(int jobl, int jobr, int l, int r, int i) {
        if (i == 0) {
            return 0;
        }
        if (jobl <= l && r <= jobr) {
            return sum[i];
        }
        int mid = (l + r) >> 1;
        int ans = 0;
        if (jobl <= mid) {
            ans += query(jobl, jobr, l, mid, ls[i]);
        }
        if (jobr > mid) {
            ans += query(jobl, jobr, mid + 1, r, rs[i]);
        }
        return ans;
    }

    static void add(int x, int v) {
        addTree[x] = add(0, v, 0, n - 1, addTree[x]);
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            addTree[fa] = add(dist, v, 0, n - 1, addTree[fa]);
            minusTree[cur] = add(dist, v, 0, n - 1, minusTree[cur]);
        }
    }

    static int query(int x, int k) {
        int ans = query(0, k, 0, n - 1, addTree[x]);
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            if (k - dist >= 0) {
                ans += query(0, k - dist, 0, n - 1, addTree[fa]);
                ans -= query(0, k - dist, 0, n - 1, minusTree[cur]);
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
    using C = Code01_Wave1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    // C::dfs1(1, 0);
    // C::dfs2(1, 1);
    C::dfs3(1, 0);
    C::dfs4(1, 1);
    C::centroidTree(C::getCentroid(1, 0), 0);
    for (int i = 1; i <= C::n; i++) {
        C::add(i, C::arr[i]);
    }
    int lastAns = 0;
    for (int i = 1, op, x, y; i <= C::m; i++) {
        op = in.nextInt();
        x = in.nextInt();
        y = in.nextInt();
        x ^= lastAns;
        y ^= lastAns;
        if (op == 0) {
            lastAns = C::query(x, y);
            printf("%d\n", lastAns);
        } else {
            C::add(x, y - C::arr[x]);
            C::arr[x] = y;
        }
    }
    return 0;
}
#endif
