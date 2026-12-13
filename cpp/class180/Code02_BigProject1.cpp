// ============================================================
// 第 180 集 虚树的原理和相关题目 · Code02_BigProject1
// 题目：大工程（P4103）· 虚树 + 换根式合并的树型 dp
//   给定一棵 n 个节点的树。每次查询给 k 个不同的点，任意两点之间建新通道，
//   代价是两点在树上的距离，打印所有新通道的代价和 / 最小值 / 最大值。
//   n <= 10^6，q <= 5*10^4，所有查询给出的点总数 <= 2n
// 题目链接：https://www.luogu.com.cn/problem/P4103
// 原文件  ：src/class180/Code02_BigProject1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_BigProject1.cpp -o Code02_BigProject1
//           大盘数据建议 "-Wl,--stack,268435456"（本文件走迭代版 dfs2 / dp2，不用也稳）
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           与 java 版逐行一致：java 版为了不爆栈把 dfs 和 dp 都写成迭代版，
//           这里两份都留着（dfs1 / dp1 递归版、dfs2 / dp2 迭代版），main 里调用迭代版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 大工程
// 一共有n个节点，给定n-1条无向边，所有节点组成一棵树
// 如果在节点a和节点b之间建立新通道，那么代价是两个节点在树上的距离
// 一共有q条查询，每条查询格式如下
// 查询 k a1 a2 ... ak : 给出了k个不同的节点，任意两个节点之间都会建立新通道
//                       打印新通道的代价和、新通道中代价最小的值、新通道中代价最大的值
// 1 <= n <= 10^6
// 1 <= q <= 5 * 10^4
// 1 <= 所有查询给出的点的总数 <= 2 * n
// 测试链接 : https://www.luogu.com.cn/problem/P4103

// 保留原 java 类名
struct Code02_BigProject1 {

    static const int MAXN = 1000001;

    static const int MAXP = 20;

    static const long long INF = 1LL << 60;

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
    inline static int dfn[MAXN];
    inline static int stjump[MAXN][MAXP];
    inline static int cntd;

    inline static int arr[MAXN];
    inline static bool isKey[MAXN];

    inline static int tmp[MAXN << 1];
    inline static int stk[MAXN];

    // siz[u]表示子树u上，关键点的数量
    // sum[u]表示子树u上，所有关键点到u的总距离
    // near[u]表示子树u上，到u最近关键点的距离
    // far[u]表示子树u上，到u最远关键点的距离
    inline static int siz[MAXN];
    inline static long long sum[MAXN];
    inline static long long near[MAXN];
    inline static long long far[MAXN];

    // 新通道的代价和、新通道中代价最小的值、新通道中代价最大的值
    inline static long long costSum, costMin, costMax;

    // dfs过程和dp过程，C++同学可以使用递归版
    // 但是java同学必须改迭代版否则会爆栈
    // ufe不仅用于dfs改迭代，也用于dp改迭代
    inline static int ufe[MAXN][3];

    inline static int stacksize, u, f, e;

    static void push(int u, int f, int e) {
        ufe[stacksize][0] = u;
        ufe[stacksize][1] = f;
        ufe[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = ufe[stacksize][0];
        f = ufe[stacksize][1];
        e = ufe[stacksize][2];
    }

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

    // dfs递归版，java会爆栈，C++可以通过
    static void dfs1(int u, int fa) {
        dep[u] = dep[fa] + 1;
        dfn[u] = ++cntd;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            if (tog[e] != fa) {
                dfs1(tog[e], u);
            }
        }
    }

    // dfs1的迭代版
    static void dfs2() {
        stacksize = 0;
        push(1, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[f] + 1;
                dfn[u] = ++cntd;
                stjump[u][0] = f;
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = headg[u];
            } else {
                e = nextg[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (tog[e] != f) {
                    push(tog[e], u, -1);
                }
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

    // 二次排序 + LCA连边的方式建立虚树
    static int buildVirtualTree1() {
        sortByDfn(arr, 1, k);
        int len = 0;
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

    // 单调栈的方式建立虚树
    static int buildVirtualTree2() {
        sortByDfn(arr, 1, k);
        cntv = 0;
        headv[arr[1]] = 0;
        int top = 0;
        stk[++top] = arr[1];
        for (int i = 2; i <= k; i++) {
            int x = arr[i];
            int y = stk[top];
            int lca = getLca(x, y);
            while (top > 1 && dfn[stk[top - 1]] >= dfn[lca]) {
                addEdgeV(stk[top - 1], stk[top]);
                top--;
            }
            if (lca != stk[top]) {
                headv[lca] = 0;
                addEdgeV(lca, stk[top]);
                stk[top] = lca;
            }
            headv[x] = 0;
            stk[++top] = x;
        }
        while (top > 1) {
            addEdgeV(stk[top - 1], stk[top]);
            top--;
        }
        return stk[1];
    }

    // dp递归版，java会爆栈，C++可以通过
    static void dp1(int u) {
        siz[u] = isKey[u] ? 1 : 0;
        sum[u] = 0;
        if (isKey[u]) {
            far[u] = near[u] = 0;
        } else {
            near[u] = INF;
            far[u] = -INF;
        }
        for (int e = headv[u]; e > 0; e = nextv[e]) {
            dp1(tov[e]);
        }
        for (int e = headv[u]; e > 0; e = nextv[e]) {
            int v = tov[e];
            long long len = dep[v] - dep[u];
            costSum += (sum[u] + 1LL * siz[u] * len) * siz[v] + sum[v] * siz[u];
            siz[u] += siz[v];
            sum[u] += sum[v] + len * siz[v];
            costMin = min(costMin, near[u] + near[v] + len);
            costMax = max(costMax, far[u] + far[v] + len);
            near[u] = min(near[u], near[v] + len);
            far[u] = max(far[u], far[v] + len);
        }
    }

    // dp1的迭代版
    static void dp2(int tree) {
        stacksize = 0;
        push(tree, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = isKey[u] ? 1 : 0;
                sum[u] = 0;
                if (isKey[u]) {
                    far[u] = near[u] = 0;
                } else {
                    near[u] = INF;
                    far[u] = -INF;
                }
                e = headv[u];
            } else {
                e = nextv[e];
            }
            if (e != 0) {
                push(u, 0, e);
                push(tov[e], 0, -1);
            } else {
                for (int ei = headv[u]; ei > 0; ei = nextv[ei]) {
                    int v = tov[ei];
                    long long len = dep[v] - dep[u];
                    costSum += (sum[u] + 1LL * siz[u] * len) * siz[v] + sum[v] * siz[u];
                    siz[u] += siz[v];
                    sum[u] += sum[v] + len * siz[v];
                    costMin = min(costMin, near[u] + near[v] + len);
                    costMax = max(costMax, far[u] + far[v] + len);
                    near[u] = min(near[u], near[v] + len);
                    far[u] = max(far[u], far[v] + len);
                }
            }
        }
    }

    static void compute() {
        for (int i = 1; i <= k; i++) {
            isKey[arr[i]] = true;
        }
        int tree = buildVirtualTree1();
        // int tree = buildVirtualTree2();
        costSum = 0;
        costMin = INF;
        costMax = -INF;
        // dp1(tree);
        dp2(tree);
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
    using C = Code02_BigProject1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdgeG(u, v);
        C::addEdgeG(v, u);
    }
    // C::dfs1(1, 0);
    C::dfs2();
    C::q = in.nextInt();
    for (int t = 1; t <= C::q; t++) {
        C::k = in.nextInt();
        for (int i = 1; i <= C::k; i++) {
            C::arr[i] = in.nextInt();
        }
        C::compute();
        printf("%lld %lld %lld\n", C::costSum, C::costMin, C::costMax);
    }
    return 0;
}
#endif
