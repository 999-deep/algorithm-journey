// ============================================================
// 第 180 集 虚树的原理和相关题目 · Code03_War1
// 题目：消耗战（P2495）· 虚树 + 路径最小边权 + 树型 dp
//   给定一棵带边权的树。每次查询给 k 个关键点（保证不含 1 号点），
//   可以切断任意边、代价就是边权，要让所有关键点都到不了 1 号点，
//   打印最小总代价。
//   1 <= n、q <= 5*10^5，1 <= 所有查询给出的点的总数 <= 5*10^5
// 题目链接：https://www.luogu.com.cn/problem/P2495
// 原文件  ：src/class180/Code03_War1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_War1.cpp -o Code03_War1
//           链状数据要加 "-Wl,--stack,268435456"（dfs 是递归的）
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           与 java 版逐行一致。和题目 1 的区别：虚树边权 = 两点路径上的最小边权，
//           用 mindist 倍增表 O(log n) 拿到；dp 里判断 cost[v] 和边权取 min。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 消耗战
// 一共有n个节点，给定n-1条无向边，每条边有边权，所有节点组成一棵树
// 一共有q条查询，每条查询格式如下
// 查询 k a1 a2 ... ak : 给出了k个不同的关键节点，并且一定不包含1号节点
//                       你可以随意选择边进行切断，切断的代价就是边权
//                       目的是让所有关键点都无法到达1号节点，打印最小总代价
// 1 <= n、q <= 5 * 10^5
// 1 <= 所有查询给出的点的总数 <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P2495

// 保留原 java 类名
struct Code03_War1 {

    static const int MAXN = 500001;

    static const int MAXP = 20;

    inline static int n, q, k;

    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int weightg[MAXN << 1];
    inline static int cntg;

    inline static int headv[MAXN];
    inline static int nextv[MAXN];
    inline static int tov[MAXN];
    inline static int weightv[MAXN];
    inline static int cntv;

    inline static int dep[MAXN];
    inline static int dfn[MAXN];
    inline static int stjump[MAXN][MAXP];
    // 上方最小距离的倍增表
    inline static int mindist[MAXN][MAXP];
    inline static int cntd;

    inline static int arr[MAXN];
    inline static bool isKey[MAXN];
    inline static int tmp[MAXN << 1];
    inline static int stk[MAXN];

    // cost[u]表示虚树中，u下方的所有关键节点，都连不上u的话，最小总代价
    inline static long long cost[MAXN];

    static void addEdgeG(int u, int v, int w) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        weightg[cntg] = w;
        headg[u] = cntg;
    }

    static void addEdgeV(int u, int v, int w) {
        nextv[++cntv] = headv[u];
        tov[cntv] = v;
        weightv[cntv] = w;
        headv[u] = cntv;
    }

    static void sortByDfn(int nums[], int l, int r) {
        if (l >= r) return;
        int i = l, j = r;
        int pivot = nums[(l + r) >> 1];
        while (i <= j) {
            while (dfn[nums[i]] < dfn[pivot]) i++;
            while (dfn[nums[j]] > dfn[pivot]) j--;
            if (i <= j) {
                int tmp = nums[i]; nums[i] = nums[j]; nums[j] = tmp;
                i++; j--;
            }
        }
        sortByDfn(nums, l, j);
        sortByDfn(nums, i, r);
    }

    static void dfs(int u, int fa, int w) {
        dep[u] = dep[fa] + 1;
        dfn[u] = ++cntd;
        stjump[u][0] = fa;
        mindist[u][0] = w;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
            mindist[u][p] = min(mindist[u][p - 1], mindist[stjump[u][p - 1]][p - 1]);
        }
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            if (tog[e] != fa) {
                dfs(tog[e], u, weightg[e]);
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            int tmp = a; a = b; b = tmp;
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

    // 已知u一定是v的祖先节点，返回u到v路径上的最小边权
    static int getDist(int u, int v) {
        int dist = 100000001;
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[v][p]] >= dep[u]) {
                dist = min(dist, mindist[v][p]);
                v = stjump[v][p];
            }
        }
        return dist;
    }

    // 二次排序 + LCA连边的方式建立虚树
    static int buildVirtualTree1() {
        sortByDfn(arr, 1, k);
        // 因为题目是让所有关键点不能和1号点连通
        // 所以一定要让1号点加入
        int len = 0;
        tmp[++len] = 1;
        for (int i = 1; i < k; i++) {
            tmp[++len] = arr[i];
            tmp[++len] = getLca(arr[i], arr[i + 1]);
        }
        tmp[++len] = arr[k];
        sortByDfn(tmp, 1, len);
        int unique = 1;
        for (int i = 2; i <= len; i++) {
            if (tmp[unique] != tmp[i]) {
                tmp[++unique] = tmp[i];
            }
        }
        cntv = 0;
        for (int i = 1; i <= unique; i++) {
            headv[tmp[i]] = 0;
        }
        for (int i = 1; i < unique; i++) {
            int lca = getLca(tmp[i], tmp[i + 1]);
            addEdgeV(lca, tmp[i + 1], getDist(lca, tmp[i + 1]));
        }
        return tmp[1];
    }

    // 单调栈的方式建立虚树
    static int buildVirtualTree2() {
        sortByDfn(arr, 1, k);
        // 因为题目是让所有关键点不能和1号点连通
        // 所以一定要让1号点加入
        cntv = 0;
        headv[1] = 0;
        int top = 0;
        stk[++top] = 1;
        for (int i = 1; i <= k; i++) {
            int x = arr[i];
            int y = stk[top];
            int lca = getLca(x, y);
            while (top > 1 && dfn[stk[top - 1]] >= dfn[lca]) {
                addEdgeV(stk[top - 1], stk[top], getDist(stk[top - 1], stk[top]));
                top--;
            }
            if (lca != stk[top]) {
                headv[lca] = 0;
                addEdgeV(lca, stk[top], getDist(lca, stk[top]));
                stk[top] = lca;
            }
            headv[x] = 0;
            stk[++top] = x;
        }
        while (top > 1) {
            addEdgeV(stk[top - 1], stk[top], getDist(stk[top - 1], stk[top]));
            top--;
        }
        return stk[1];
    }

    static void dp(int u) {
        for (int e = headv[u]; e > 0; e = nextv[e]) {
            dp(tov[e]);
        }
        cost[u] = 0;
        for (int e = headv[u], v, w; e > 0; e = nextv[e]) {
            v = tov[e];
            w = weightv[e];
            if (isKey[v]) {
                cost[u] += w;
            } else {
                cost[u] += min(cost[v], (long long) w);
            }
        }
    }

    static long long compute() {
        for (int i = 1; i <= k; i++) {
            isKey[arr[i]] = true;
        }
        int tree = buildVirtualTree1();
        // int tree = buildVirtualTree2();
        dp(tree);
        for (int i = 1; i <= k; i++) {
            isKey[arr[i]] = false;
        }
        return cost[tree];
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
    using C = Code03_War1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1, u, v, w; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        w = in.nextInt();
        C::addEdgeG(u, v, w);
        C::addEdgeG(v, u, w);
    }
    C::dfs(1, 0, 0);
    C::q = in.nextInt();
    for (int t = 1; t <= C::q; t++) {
        C::k = in.nextInt();
        for (int i = 1; i <= C::k; i++) {
            C::arr[i] = in.nextInt();
        }
        printf("%lld\n", C::compute());
    }
    return 0;
}
#endif
