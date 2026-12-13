// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code03_AtmTree1
// 题目：Atm的树（洛谷 P10604）
//   n 个点的带权树，对每个点 x，问「把 x 当集合中心，
//   至少要多大的半径 r，才能让 r 范围内至少包含 k 个点」。
//   也就是「到 x 第 k 近的点的距离」（不算 x 自己）。
//   1 <= n <= 15000，1 <= k <= 5000，边权 <= 10。
// 题目链接：https://www.luogu.com.cn/problem/P10604
// 原文件  ：src/class185/Code03_AtmTree1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_AtmTree1.cpp -o Code03_AtmTree1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           n 只有 15000，原 java 全部用递归（dfs / getSize / centroidTree），
//           这里照抄；C++ 递归深度 15000 也够用，求稳就加 "-Wl,--stack,268435456"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 点分树 + 动态开点线段树做「距离计数」：
//   addTree[u]：u 的重心子树里，到 u 的距离 -> 点数
//   minusTree[u]：u 的重心子树里，到 centfa[u] 的距离 -> 点数
// 那么 count(x, limit) = 「到 x 距离 <= limit 的点数」，做法同 Code01 的容斥。
// 外层对 limit 二分，答案就是第一个让 count(x, limit) >= k 的 limit。
// 距离下标的范围是 [0, 所有边权之和 sumw]，所以线段树区间是 [0, sumw]。
struct Code03_AtmTree1 {

    static const int MAXN = 20001;
    static const int MAXP = 18;
    static const int MAXT = 1000001;

    inline static int n, k, sumw;

    // 链式前向星
    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    // 树上倍增
    inline static int dep[MAXN];
    inline static int dist[MAXN];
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

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    static void dfs(int u, int fa, int dis) {
        dep[u] = dep[fa] + 1;
        dist[u] = dis;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != fa) {
                dfs(v, u, dis + w);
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
        return dist[x] + dist[y] - (dist[getLca(x, y)] << 1);
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroid(int u, int fa) {
        getSize(u, fa);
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
        addTree[x] = add(0, v, 0, sumw, addTree[x]);
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            addTree[fa] = add(dist, v, 0, sumw, addTree[fa]);
            minusTree[cur] = add(dist, v, 0, sumw, minusTree[cur]);
        }
    }

    static int query(int x, int limit) {
        int ans = query(0, limit, 0, sumw, addTree[x]);
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            int dist = getDist(x, fa);
            if (limit - dist >= 0) {
                ans += query(0, limit - dist, 0, sumw, addTree[fa]);
                ans -= query(0, limit - dist, 0, sumw, minusTree[cur]);
            }
        }
        return ans;
    }

    // 二分「到 x 距离 <= limit 的点数」第一次 >= k 的 limit
    static int compute(int x) {
        int ans = 0;
        int l = 0, r = sumw, mid;
        while (l <= r) {
            mid = (l + r) >> 1;
            if (query(x, mid) >= k) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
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
    using C = Code03_AtmTree1;
    C::FastReader in;
    C::n = in.nextInt();
    C::k = in.nextInt() + 1;
    for (int i = 1, u, v, w; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        w = in.nextInt();
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
        C::sumw += w;
    }
    C::dfs(1, 0, 0);
    C::centroidTree(C::getCentroid(1, 0), 0);
    for (int i = 1; i <= C::n; i++) {
        C::add(i, 1);
    }
    for (int i = 1; i <= C::n; i++) {
        printf("%d\n", C::compute(i));
    }
    return 0;
}
#endif
