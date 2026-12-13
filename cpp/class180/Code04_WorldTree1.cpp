// ============================================================
// 第 180 集 虚树的原理和相关题目 · Code04_WorldTree1
// 题目：世界树（P3233）· 虚树 + 上下两遍 dp + 未被纳入节点的归属修正
//   给定一棵树。每个点归它最近的管理点管，距离相同取编号小的管理点，
//   每次查询给 k 个管理点，打印每个管理点管了多少个点。
//   1 <= n、q <= 3*10^5，1 <= 所有查询给出的点的总数 <= 3*10^5
// 题目链接：https://www.luogu.com.cn/problem/P3233
// 原文件  ：src/class180/Code04_WorldTree1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_WorldTree1.cpp -o Code04_WorldTree1
//           链状数据要加 "-Wl,--stack,268435456"（dfs / dp1 / dp2 / dp3 都是递归的）
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           原 java 文件注释里作者说明了：本题递归函数太多，java 版不改迭代会爆栈，
//           java 版就保持递归不打算过了，能过的是 Code04_WorldTree2 的 C++ 版。
//           这里照 java 源码逐行转写（保持递归，与 java 版一行对一行）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 世界树
// 一共有n个节点，给定n-1条无向边，所有节点组成一棵树
// 一共有q条查询，每条查询格式如下
// 查询 k a1 a2 ... ak : 给出了k个不同的管理点，树上每个点都找最近的管理点来管理自己
//                       如果某个节点的最近管理点有多个，选择编号最小的管理点
//                       打印每个管理点，管理的节点数量
// 1 <= n、q <= 3 * 10^5
// 1 <= 所有查询给出的点的总数 <= 3 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3233

// 保留原 java 类名
struct Code04_WorldTree1 {

    static const int MAXN = 300001;

    static const int MAXP = 20;

    inline static int n, q, k;

    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    inline static int headv[MAXN];
    inline static int nextv[MAXN];
    inline static int tov[MAXN];
    inline static int cntv;

    inline static int dep[MAXN];
    // 注意siz[u]表示在原树里，子树u有几个节点
    inline static int siz[MAXN];
    inline static int dfn[MAXN];
    inline static int stjump[MAXN][MAXP];
    inline static int cntd;

    inline static int order[MAXN];
    inline static int arr[MAXN];
    inline static bool isKey[MAXN];
    inline static int tmp[MAXN << 1];

    // manager[u]表示u节点找到的最近管理点
    inline static int manager[MAXN];
    // dist[u]表示u节点到最近管理点的距离
    inline static int dist[MAXN];
    // ans[i]表示i这个管理点，管理了几个点
    inline static int ans[MAXN];

    static void addEdgeG(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static void addEdgeV(int u, int v) {
        nextv[++cntv] = headv[u];
        tov[cntv] = v;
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

    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        siz[u] = 1;
        dfn[u] = ++cntd;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            int v = tog[e];
            if (v != fa) {
                dfs(v, u);
                siz[u] += siz[v];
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

    static int buildVirtualTree() {
        sortByDfn(arr, 1, k);
        // 一定要加入1号点
        // 因为题目问的是所有节点的归属问题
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
            addEdgeV(getLca(tmp[i], tmp[i + 1]), tmp[i + 1]);
        }
        return tmp[1];
    }

    // 下方找最近管理点，节点u根据孩子的管理点，找到离u最近的管理点
    static void dp1(int u) {
        dist[u] = 1000000001;
        for (int e = headv[u]; e > 0; e = nextv[e]) {
            int v = tov[e];
            dp1(v);
            int w = dep[v] - dep[u];
            if (dist[v] + w < dist[u] || (dist[v] + w == dist[u] && manager[v] < manager[u])) {
                dist[u] = dist[v] + w;
                manager[u] = manager[v];
            }
        }
        if (isKey[u]) {
            dist[u] = 0;
            manager[u] = u;
        }
    }

    // 上方找最近管理点，根据u找到的最近管理点，更新每个孩子节点v的最近管理点
    static void dp2(int u) {
        for (int e = headv[u]; e > 0; e = nextv[e]) {
            int v = tov[e];
            int w = dep[v] - dep[u];
            if (dist[u] + w < dist[v] || (dist[u] + w == dist[v] && manager[u] < manager[v])) {
                dist[v] = dist[u] + w;
                manager[v] = manager[u];
            }
            dp2(v);
        }
    }

    // 已知u一定是v的祖先节点，u到v之间的大量节点没有被纳入到虚树
    // 这部分节点之前都分配给了manager[u]，现在根据最近距离做重新分配
    // 可能若干节点会重新分配给manager[v]，修正相关的计数
    static void amend(int u, int v) {
        if (manager[u] == manager[v]) {
            return;
        }
        int x = v;
        for (int p = MAXP - 1; p >= 0; p--) {
            int jump = stjump[x][p];
            if (dep[u] < dep[jump]) {
                int tou = dep[jump] - dep[u] + dist[u];
                int tov = dep[v] - dep[jump] + dist[v];
                if (tov < tou || (tov == tou && manager[v] < manager[u])) {
                    x = jump;
                }
            }
        }
        int delta = siz[x] - siz[v];
        ans[manager[u]] -= delta;
        ans[manager[v]] += delta;
    }

    // 每个点都有了最近的管理点，更新相关管理点的管理节点计数
    static void dp3(int u) {
        // u的管理节点，先获得原树里子树u的所有节点
        // 然后经历修正的过程，把管理节点的数量更新正确
        ans[manager[u]] += siz[u];
        for (int e = headv[u]; e > 0; e = nextv[e]) {
            int v = tov[e];
            // 修正的过程
            amend(u, v);
            // 马上要执行dp3(v)，所以子树v的节点现在扣除
            ans[manager[u]] -= siz[v];
            // 子树v怎么分配节点，那是后续dp3(v)的事情
            dp3(v);
        }
    }

    static void compute() {
        for (int i = 1; i <= k; i++) {
            arr[i] = order[i];
        }
        for (int i = 1; i <= k; i++) {
            isKey[arr[i]] = true;
            ans[arr[i]] = 0;
        }
        int tree = buildVirtualTree();
        dp1(tree);
        dp2(tree);
        dp3(tree);
        for (int i = 1; i <= k; i++) {
            isKey[arr[i]] = false;
        }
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
    using C = Code04_WorldTree1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdgeG(u, v);
        C::addEdgeG(v, u);
    }
    C::dfs(1, 0);
    C::q = in.nextInt();
    for (int t = 1; t <= C::q; t++) {
        C::k = in.nextInt();
        for (int i = 1; i <= C::k; i++) {
            C::order[i] = in.nextInt();
        }
        C::compute();
        for (int i = 1; i <= C::k; i++) {
            printf("%d ", C::ans[C::order[i]]);
        }
        printf("\n");
    }
    return 0;
}
#endif
