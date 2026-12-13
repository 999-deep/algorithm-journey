// ============================================================
// 第 182 集 线段树的合并与分裂-下 · Code03_Fate2
// 题目：洛谷 P6773「命运」（作者课上 C++ 版）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里原样还原成可编译的 .cpp。
//   逻辑与 Code03_Fate1 完全一样，区别只在于 dfs / dp 用递归版（Java 栈会爆，C++ 不会）。
//   1 <= n、m <= 5 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P6773
// 原文件  ：src/class182/Code03_Fate2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Fate2.cpp -o Code03_Fate2 "-Wl,--stack,268435456"
// 说明    ：ACM 模式；5*10^5 的链在这种写法下递归深度 5*10^5，必须加 --stack。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_Fate2 {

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
            ans = query(jobl, jobr, l, mid, ls[i]) % MOD;
        }
        if (jobr > mid) {
            ans = (ans + query(jobl, jobr, mid + 1, r, rs[i])) % MOD;
        }
        return ans;
    }

    static int Merge(int l, int r, int t1, int t2, long long sum1, long long sum2) {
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
            ls[t1] = Merge(l, mid, ls[t1], ls[t2], sum1, sum2);
            rs[t1] = Merge(mid + 1, r, rs[t1], rs[t2], sum1 + tmp1, sum2 + tmp2);
            up(t1);
        }
        return t1;
    }

    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }

    static void dp(int u, int fa) {
        root[u] = insert(maxdep[u], 0, n, root[u]);
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dp(v, u);
                root[u] = Merge(0, n, root[u], root[v], 0, query(0, dep[u], 0, n, root[v]));
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_Fate2;
    cin >> C::n;
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    C::dfs(1, 0);
    cin >> C::m;
    for (int i = 1, x, y; i <= C::m; i++) {
        cin >> x >> y;
        if (C::dep[x] > C::maxdep[y]) {
            C::maxdep[y] = C::dep[x];
        }
    }
    C::dp(1, 0);
    long long ans = C::query(0, 0, 0, C::n, C::root[1]) % C::MOD;
    cout << ans << '\n';
    return 0;
}
#endif
