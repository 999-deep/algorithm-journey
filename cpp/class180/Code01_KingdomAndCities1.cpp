// ============================================================
// 第 180 集 虚树的原理和相关题目 · Code01_KingdomAndCities1
// 题目：王国和城市（CF613D）· 虚树 + 树型 dp
//   给定一棵 n 个节点的树，每次查询给 k 个不同的重要点，其他点都是非重要点。
//   可以攻占非重要点，被攻占的点不可通行，要让重要点两两之间不再连通，
//   打印最少攻占几个非重要点；如果攻占非重要点也做不到，打印 -1。
//   1 <= n、q <= 10^5，1 <= 所有查询给出的点的总数 <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/CF613D
//           https://codeforces.com/problemset/problem/613/D
// 原文件  ：src/class180/Code01_KingdomAndCities1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_KingdomAndCities1.cpp -o Code01_KingdomAndCities1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           与 java 版逐行一致：手写按 dfn 排序、二次排序 + LCA 连边建虚树、
//           dp 里用 siz（0/1）和 cost（攻占数）两个数组。
//           dfs 是递归的，链状数据请加 "-Wl,--stack,268435456"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 王国和城市
// 一共有n个节点，给定n-1条无向边，所有节点组成一棵树
// 一共有q条查询，每条查询格式如下
// 查询 k a1 a2 ... ak : 给出了k个不同的重要点，其他点是非重要点
//                       你可以攻占非重要点，被攻占的点无法通行
//                       要让重要点两两之间不再连通，打印至少需要攻占几个非重要点
//                       如果攻占非重要点无法达成目标，打印-1
// 1 <= n、q <= 10^5
// 1 <= 所有查询给出的点的总数 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF613D
// 测试链接 : https://codeforces.com/problemset/problem/613/D

// 保留原 java 类名
struct Code01_KingdomAndCities1 {

    static const int MAXN = 100001;

    static const int MAXP = 20;

    inline static int n, q, k;

    // 原始树
    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    // 虚树
    inline static int headv[MAXN];
    inline static int nextv[MAXN];
    inline static int tov[MAXN];
    inline static int cntv;

    // 树上倍增求LCA + 生成dfn序
    inline static int dep[MAXN];
    inline static int dfn[MAXN];
    inline static int stjump[MAXN][MAXP];
    inline static int cntd;

    // 关键点数组
    inline static int arr[MAXN];
    // 标记节点是否是关键点
    inline static bool isKey[MAXN];

    // 第一种建树方式
    inline static int tmp[MAXN << 1];
    // 第二种建树方式
    inline static int stk[MAXN];

    // 动态规划相关
    // siz[u]，还有几个重要点没和u断开，值为0或者1
    // cost[u]，表示节点u的子树中，做到不违规，至少需要攻占几个非重要点
    inline static int siz[MAXN];
    inline static int cost[MAXN];

    // 原始树连边
    static void addEdgeG(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    // 虚树连边
    static void addEdgeV(int u, int v) {
        nextv[++cntv] = headv[u];
        tov[cntv] = v;
        headv[u] = cntv;
    }

    // nums中的数，根据dfn的大小排序，手撸双指针快排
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

    // 树上倍增的dfs过程
    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        dfn[u] = ++cntd;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            if (tog[e] != fa) {
                dfs(tog[e], u);
            }
        }
    }

    // 返回a和b的最低公共祖先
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

    // 树型dp的过程
    static void dp(int u) {
        cost[u] = siz[u] = 0;
        for (int e = headv[u]; e > 0; e = nextv[e]) {
            int v = tov[e];
            dp(v);
            cost[u] += cost[v];
            siz[u] += siz[v];
        }
        if (isKey[u]) {
            cost[u] += siz[u];
            siz[u] = 1;
        } else if (siz[u] > 1) {
            cost[u]++;
            siz[u] = 0;
        }
    }

    static int compute() {
        // 节点标记关键点信息
        for (int i = 1; i <= k; i++) {
            isKey[arr[i]] = true;
        }
        bool check = true;
        for (int i = 1; i <= k; i++) {
            // 只能通过攻占非关键点的方式，来隔开关键点
            // 所以如果 a 和 a的父节点 都是关键点，这是怎么也隔不开的
            // 直接返回-1即可
            if (isKey[stjump[arr[i]][0]]) {
                check = false;
                break;
            }
        }
        int ans = -1;
        if (check) {
            int tree = buildVirtualTree1();
            // int tree = buildVirtualTree2();
            dp(tree);
            ans = cost[tree];
        }
        // 节点撤销关键点信息
        for (int i = 1; i <= k; i++) {
            isKey[arr[i]] = false;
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
    using C = Code01_KingdomAndCities1;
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
            C::arr[i] = in.nextInt();
        }
        printf("%d\n", C::compute());
    }
    return 0;
}
#endif
