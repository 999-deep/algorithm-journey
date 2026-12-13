// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code01_PromotionCounting2
// 题目：晋升者计数（求每个点为根的子树里，能力值严格大于它的点数）· 洛谷 P3605
//   1 <= n <= 10^5，1 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P3605
// 原文件  ：src/class181/Code01_PromotionCounting2.java（作者 C++ 版，整段以注释形式保存）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PromotionCounting2.cpp -o Code01_PromotionCounting2
// 说明    ：与 1 号文件逻辑完全一样，只是自底向上那一步用递归 calc（作者原版写法）。
//           n = 10^5 的链在 Windows 1MB 栈上会爆，编译请加 "-Wl,--stack,268435456"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code01_PromotionCounting2 {

    static const int MAXN = 100001;

    static const int MAXT = MAXN * 40;

    inline static int n;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int arr[MAXN];
    inline static int sorted[MAXN];
    inline static int cntv;

    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int siz[MAXT];
    inline static int cntt;

    inline static int ans[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static int kth(int num) {
        int left = 1, right = cntv, mid, ret = 0;
        while (left <= right) {
            mid = (left + right) >> 1;
            if (sorted[mid] <= num) {
                ret = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return ret;
    }

    static void up(int i) {
        siz[i] = siz[ls[i]] + siz[rs[i]];
    }

    static int add(int jobi, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = ++cntt;
        }
        if (l == r) {
            siz[rt]++;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = add(jobi, l, mid, ls[rt]);
            } else {
                rs[rt] = add(jobi, mid + 1, r, rs[rt]);
            }
            up(rt);
        }
        return rt;
    }

    static int merge(int l, int r, int t1, int t2) {
        if (t1 == 0 || t2 == 0) {
            return t1 + t2;
        }
        if (l == r) {
            siz[t1] += siz[t2];
        } else {
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2]);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2]);
            up(t1);
        }
        return t1;
    }

    static int query(int jobl, int jobr, int l, int r, int i) {
        if (jobl > jobr || i == 0) {
            return 0;
        }
        if (jobl <= l && r <= jobr) {
            return siz[i];
        }
        int mid = (l + r) >> 1;
        int ret = 0;
        if (jobl <= mid) {
            ret += query(jobl, jobr, l, mid, ls[i]);
        }
        if (jobr > mid) {
            ret += query(jobl, jobr, mid + 1, r, rs[i]);
        }
        return ret;
    }

    // 递归版：先并完所有儿子，再算自己
    static void calc(int u, int fa) {
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                calc(v, u);
                root[u] = merge(1, cntv, root[u], root[v]);
            }
        }
        ans[u] = query(arr[u] + 1, cntv, 1, cntv, root[u]);
    }

    static void compute() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = arr[i];
        }
        sort(sorted + 1, sorted + n + 1);
        cntv = 1;
        for (int i = 2; i <= n; i++) {
            if (sorted[cntv] != sorted[i]) {
                sorted[++cntv] = sorted[i];
            }
        }
        for (int i = 1; i <= n; i++) {
            arr[i] = kth(arr[i]);
        }
        for (int i = 1; i <= n; i++) {
            root[i] = add(arr[i], 1, cntv, root[i]);
        }
        calc(1, 0);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code01_PromotionCounting2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 2, fa; i <= C::n; i++) {
        cin >> fa;
        C::addEdge(fa, i);
        C::addEdge(i, fa);
    }
    C::compute();
    for (int i = 1; i <= C::n; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
