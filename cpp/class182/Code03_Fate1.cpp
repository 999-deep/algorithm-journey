// ============================================================
// 第 182 集 线段树的合并与分裂-下 · Code03_Fate1
// 题目：洛谷 P6773「命运」（树型 dp + 线段树合并，java 版对照）
//   一共有 n 个节点，给定 n-1 条边，所有节点组成一棵树，规定 1 号节点是树头
//   给定 m 个点对，每个点对 (x, y)，x 是 y 的祖先节点，路径由从上到下的边组成
//   树上的每条边都要涂上白色或者黑色，完全由你决定
//   但是请保证每个点对的路径中，至少有一条黑色的边存在
//   打印给树涂色的方法数，答案对 998244353 取模
//   1 <= n、m <= 5 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P6773
// 原文件  ：src/class182/Code03_Fate1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Fate1.cpp -o Code03_Fate1 "-Wl,--stack,268435456"
// 说明    ：ACM 模式；本文件保留 java 的 dfs1/dp1（递归，java 会爆栈）与
//           dfs2/dp2（手动栈迭代）两版，main 按原 java 调用 dfs2() / dp2()。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_Fate1 {

    static const int MAXN = 500001;
    static const int MAXT = MAXN * 40;
    static const int MOD = 998244353;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static long long sum[MAXT];
    inline static long long mulLazy[MAXT];
    inline static int cntt;

    inline static int dep[MAXN];
    inline static int maxdep[MAXN];

    // 讲解118，递归改迭代需要的栈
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

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void up(int i) {
        sum[i] = (sum[ls[i]] + sum[rs[i]]) % MOD;
    }

    static void lazy(int i, long long v) {
        if (i != 0) {
            sum[i] = sum[i] * v % MOD;
            mulLazy[i] = mulLazy[i] * v % MOD;
        }
    }

    static void down(int i) {
        if (mulLazy[i] != 1) {
            lazy(ls[i], mulLazy[i]);
            lazy(rs[i], mulLazy[i]);
            mulLazy[i] = 1;
        }
    }

    static int insert(int jobi, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = ++cntt;
            mulLazy[rt] = 1;
        }
        if (l == r) {
            sum[rt] = 1;
        } else {
            down(rt);
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = insert(jobi, l, mid, ls[rt]);
            } else {
                rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
            }
            up(rt);
        }
        return rt;
    }

    static long long query(int jobl, int jobr, int l, int r, int i) {
        if (i == 0) {
            return 0;
        }
        if (jobl <= l && r <= jobr) {
            return sum[i] % MOD;
        }
        down(i);
        int mid = (l + r) >> 1;
        long long ans = 0;
        if (jobl <= mid) {
            ans = query(jobl, jobr, l, mid, ls[i]);
        }
        if (jobr > mid) {
            ans = (ans + query(jobl, jobr, mid + 1, r, rs[i])) % MOD;
        }
        return ans;
    }

    static int merge(int l, int r, int t1, int t2, long long sum1, long long sum2) {
        if (t1 == 0 || t2 == 0) {
            if (t1 != 0) {
                lazy(t1, sum2);
            }
            if (t2 != 0) {
                lazy(t2, sum1);
            }
            return t1 + t2;
        }
        if (l == r) {
            sum[t1] = ((sum[t1] * (sum2 + sum[t2])) % MOD + (sum[t2] * sum1) % MOD) % MOD;
        } else {
            down(t1);
            down(t2);
            int mid = (l + r) >> 1;
            long long tmp1 = sum[ls[t1]];
            long long tmp2 = sum[ls[t2]];
            ls[t1] = merge(l, mid, ls[t1], ls[t2], sum1, sum2);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2], sum1 + tmp1, sum2 + tmp2);
            up(t1);
        }
        return t1;
    }

    // 递归版，java 会爆栈，C++ 可以通过
    static void dfs1(int u, int fa) {
        dep[u] = dep[fa] + 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs1(v, u);
            }
        }
    }

    // dfs1 的迭代版
    static void dfs2() {
        stacksize = 0;
        push(1, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[f] + 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            }
        }
    }

    // 递归版，java 会爆栈，C++ 可以通过
    static void dp1(int u, int fa) {
        root[u] = insert(maxdep[u], 0, n, root[u]);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dp1(v, u);
                root[u] = merge(0, n, root[u], root[v], 0, query(0, dep[u], 0, n, root[v]));
            }
        }
    }

    // dp1 的迭代版
    static void dp2() {
        stacksize = 0;
        push(1, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                root[u] = insert(maxdep[u], 0, n, root[u]);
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
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f) {
                        root[u] = merge(0, n, root[u], root[v], 0, query(0, dep[u], 0, n, root[v]));
                    }
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_Fate1;
    cin >> C::n;
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    // C::dfs1(1, 0);
    C::dfs2();
    cin >> C::m;
    for (int i = 1, x, y; i <= C::m; i++) {
        cin >> x >> y;
        C::maxdep[y] = max(C::maxdep[y], C::dep[x]);
    }
    // C::dp1(1, 0);
    C::dp2();
    long long ans = C::query(0, 0, 0, C::n, C::root[1]) % C::MOD;
    cout << ans << '\n';
    return 0;
}
#endif
