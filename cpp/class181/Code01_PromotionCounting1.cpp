// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code01_PromotionCounting1
// 题目：晋升者计数（求每个点为根的子树里，能力值严格大于它的点数）· 洛谷 P3605
//   一共有 n 个人，给定每个人的能力值 arr[i]，所有人组成一棵树，代表公司的组织
//   1 号人是整个公司的老板，从 2 号人开始，给定每个人的上司编号 fa[i]
//   打印第 i 号人为头的子树中，有多少个人的能力值 > 第 i 号人的能力值，一共 n 条打印
//   1 <= n <= 10^5，1 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P3605
// 原文件  ：src/class181/Code01_PromotionCounting1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PromotionCounting1.cpp -o Code01_PromotionCounting1
// 说明    ：ACM 模式，提交时把类名改成 Main。原 java 里递归 calc1 会爆栈，主流程走
//           迭代 calc2，与 java main 一致；递归版见 Code01_PromotionCounting2.cpp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 晋升者计数
// 权值线段树合并：每个点先建一棵只含自己 arr[i] 的权值线段树，
// 自底向上把儿子的树并进父亲，并完父亲这棵树里就是整棵子树的权值分布，
// 再查 (arr[u], cntv] 的个数即可。
struct Code01_PromotionCounting1 {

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

    // 找 <= num 的最后一个下标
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

    // 在 i 号树上加入一个 jobi，返回新的根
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

    // 把 t2 并进 t1，返回合并后的根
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

    // 查 [jobl, jobr] 里的总词频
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

    // 递归版，java 会爆栈，C++ 可以通过
    static void calc1(int u, int fa) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                calc1(v, u);
                root[u] = merge(1, cntv, root[u], root[v]);
            }
        }
        ans[u] = query(arr[u] + 1, cntv, 1, cntv, root[u]);
    }

    // 递归函数改迭代需要的栈，不会改去看讲解 118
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

    // calc1 改迭代
    static void calc2() {
        stacksize = 0;
        push(1, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            } else {
                // 所有儿子都并完了，再算自己的答案
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f) {
                        root[u] = merge(1, cntv, root[u], root[v]);
                    }
                }
                ans[u] = query(arr[u] + 1, cntv, 1, cntv, root[u]);
            }
        }
    }

    static void compute() {
        // 离散化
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
        // 每个点自己开一棵树
        for (int i = 1; i <= n; i++) {
            root[i] = add(arr[i], 1, cntv, root[i]);
        }
        // calc1(1, 0);
        calc2();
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
    using C = Code01_PromotionCounting1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    for (int i = 2, fa; i <= C::n; i++) {
        fa = in.nextInt();
        C::addEdge(fa, i);
        C::addEdge(i, fa);
    }
    C::compute();
    for (int i = 1; i <= C::n; i++) {
        printf("%d\n", C::ans[i]);
    }
    return 0;
}
#endif
