// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code02_Game1
// 题目：烁烁的游戏（洛谷 P10603）
//   树上 n 个点，边权为 1。初始每个点点权为 0。
//   操作 M x k v：把所有「到 x 距离 <= k」的点的点权加上 v
//   操作 Q x    ：打印 x 的点权
//   1 <= n、m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P10603
// 原文件  ：src/class185/Code02_Game1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Game1.cpp -o Code02_Game1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           主流程用迭代 dfs2/getSize2（原 java 的选择，避免爆栈），
//           递归版 dfs1/getSize1 原样留在类里对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 和 Code01 的区别：这次是「区间加、单点查」，所以线段树下标是距离，
// 每个重心维护两棵「以距离为下标」的线段树，每次修改相当于往
// addTree / minusTree 里做「前缀区间加」——但这里不是懒标记，
// 而是把区间加拆成两次「单点加 + 查询时求后缀和」：
//   add 时：对 addTree[x] 的 k 位置 +v（表示「距离 x 恰好 k 以内的点都 +v」
//           用「后缀求和」实现，所以每次在 k 处打点）
//   query 时：累加所有 >= dist 的位置之和，就是「距离条件满足的部分」
// 这样依然 O(log n) × O(log n) 层。
struct Code02_Game1 {

    static const int MAXN = 100001;
    static const int MAXP = 18;
    static const int MAXT = 20000001;

    inline static int n, m;

    // 链式前向星
    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    // 树上倍增
    inline static int dep[MAXN];
    inline static int stjump[MAXN][MAXP];

    // 点分治
    inline static bool vis[MAXN];
    inline static int siz[MAXN];
    inline static int centfa[MAXN];

    // 两棵动态开点线段树
    inline static int addTree[MAXN];
    inline static int minusTree[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int sum[MAXT];
    inline static int cntt;

    // 讲解118，递归函数改成迭代所需要的栈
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
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 树上倍增收集信息递归版，java 会爆栈，C++ 不会
    static void dfs1(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs1(v, u);
            }
        }
    }

    // dfs1 的迭代版
    static void dfs2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[f] + 1;
                stjump[u][0] = f;
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, e);
                int v = to[e];
                if (v != f) {
                    push(v, u, -1);
                }
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[a][p]] >= dep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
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
        push(cur, fa, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, -1);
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

    static void add(int x, int k, int v) {
        addTree[x] = add(k, v, 0, n - 1, addTree[x]);
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            if (k - dist >= 0) {
                addTree[fa] = add(k - dist, v, 0, n - 1, addTree[fa]);
                minusTree[cur] = add(k - dist, v, 0, n - 1, minusTree[cur]);
            }
        }
    }

    static int query(int x) {
        int ans = query(0, n - 1, 0, n - 1, addTree[x]);
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            ans += query(dist, n - 1, 0, n - 1, addTree[fa]);
            ans -= query(dist, n - 1, 0, n - 1, minusTree[cur]);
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

        char nextChar() {
            int c;
            do {
                c = readByte();
                if (c == -1) {
                    return 0;
                }
            } while (c <= ' ');
            char ans = 0;
            while (c != -1 && c > ' ') {
                ans = (char) c;
                c = readByte();
            }
            return ans;
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code02_Game1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    // C::dfs1(1, 0);
    C::dfs2(1, 0);
    C::centroidTree(C::getCentroid(1, 0), 0);
    char op;
    int x, k, v;
    for (int i = 1; i <= C::m; i++) {
        op = in.nextChar();
        if (op == 'M') {
            x = in.nextInt();
            k = in.nextInt();
            v = in.nextInt();
            C::add(x, k, v);
        } else {
            x = in.nextInt();
            printf("%d\n", C::query(x));
        }
    }
    return 0;
}
#endif
