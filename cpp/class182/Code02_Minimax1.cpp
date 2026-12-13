// ============================================================
// 第 182 集 线段树的合并与分裂-下 · Code02_Minimax1
// 题目：P5298 [PKUWC2018] Minimax（树型 dp + 线段树合并，java 版对照）
//   n 个节点组成二叉树，1 号是根
//   叶子节点 arr[x] 是点权（所有叶子点权互不相同）
//   非叶节点最多两个孩子，arr[x] ∈ [1,9999] 表示概率 p = arr[x]/10000
//     以 p 的概率取所有儿子点权的最大值，以 1-p 的概率取最小值
//   设根节点权值有 m 种可能，第 i 小的权值是 Vi、概率 Di
//   求 Σ i * Vi * Di^2，对 998244353 取模
//   1 <= n <= 3 * 10^5，1 <= 叶权值 <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P5298
// 原文件  ：src/class182/Code02_Minimax1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Minimax1.cpp -o Code02_Minimax1
// 说明    ：ACM 模式；本文件保留 java 的 dp1（递归）/ dp2（迭代）两版，
//           main 按原 java 调用 dp2()，两者结果一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_Minimax1 {

    static const int MAXN = 300001;
    static const int MAXT = MAXN * 40;
    static const int MOD = 998244353;

    inline static int n;

    inline static int fa[MAXN];
    inline static int arr[MAXN];
    inline static int sorted_[MAXN];
    inline static int cntv;

    inline static int sonCnt[MAXN];
    inline static int son[MAXN][2];

    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static long long sum[MAXT];
    inline static long long mulLazy[MAXT];
    inline static int cntt;

    inline static long long D[MAXN];

    // 迭代版 dp 用的栈（原 java 里叫 stack，C++ 里避开 std::stack）
    inline static int stk[MAXN + 2][2];

    static long long power(long long x, int p) {
        long long ans = 1;
        while (p != 0) {
            if ((p & 1) != 0) {
                ans = ans * x % MOD;
            }
            p >>= 1;
            x = x * x % MOD;
        }
        return ans;
    }

    static int kth(int num) {
        int left = 1, right = cntv, ret = 0;
        while (left <= right) {
            int mid = (left + right) >> 1;
            if (sorted_[mid] <= num) {
                ret = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return ret;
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

    // sum1 是 t1 在当前区间左侧的概率和，sum2 是 t2 的
    static int merge(int l, int r, int t1, int t2, int p, long long sum1, long long sum2) {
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
            sum[t1] = (sum[t1] * sum2 % MOD + sum[t2] * sum1 % MOD) % MOD;
        } else {
            down(t1);
            down(t2);
            int mid = (l + r) >> 1;
            long long lsum1 = (sum1 + sum[rs[t1]] * (1 - p + MOD)) % MOD;
            long long lsum2 = (sum2 + sum[rs[t2]] * (1 - p + MOD)) % MOD;
            long long rsum1 = (sum1 + sum[ls[t1]] * p) % MOD;
            long long rsum2 = (sum2 + sum[ls[t2]] * p) % MOD;
            ls[t1] = merge(l, mid, ls[t1], ls[t2], p, lsum1, lsum2);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2], p, rsum1, rsum2);
            up(t1);
        }
        return t1;
    }

    // 递归版，java 会爆栈，C++ 可以通过
    static void dp1(int u) {
        if (sonCnt[u] == 0) {
            root[u] = insert(arr[u], 1, cntv, root[u]);
        } else if (sonCnt[u] == 1) {
            dp1(son[u][0]);
            root[u] = root[son[u][0]];
        } else {
            dp1(son[u][0]);
            dp1(son[u][1]);
            root[u] = merge(1, cntv, root[son[u][0]], root[son[u][1]], arr[u], 0, 0);
        }
    }

    // dp1 改成迭代版
    static void dp2() {
        int siz = 0;
        stk[++siz][0] = 1;
        stk[siz][1] = 0;
        while (siz > 0) {
            int u = stk[siz][0];
            int s = stk[siz--][1];
            if (sonCnt[u] == 0) {
                root[u] = insert(arr[u], 1, cntv, root[u]);
            } else if (sonCnt[u] == 1) {
                if (s == 0) {
                    stk[++siz][0] = u;
                    stk[siz][1] = 1;
                    stk[++siz][0] = son[u][0];
                    stk[siz][1] = 0;
                } else {
                    root[u] = root[son[u][0]];
                }
            } else {
                if (s == 0) {
                    stk[++siz][0] = u;
                    stk[siz][1] = 1;
                    stk[++siz][0] = son[u][1];
                    stk[siz][1] = 0;
                    stk[++siz][0] = son[u][0];
                    stk[siz][1] = 0;
                } else {
                    root[u] = merge(1, cntv, root[son[u][0]], root[son[u][1]], arr[u], 0, 0);
                }
            }
        }
    }

    static void getd(int l, int r, int i) {
        if (i == 0) {
            return;
        }
        if (l == r) {
            D[l] = sum[i] % MOD;
        } else {
            down(i);
            int mid = (l + r) >> 1;
            getd(l, mid, ls[i]);
            getd(mid + 1, r, rs[i]);
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            if (fa[i] != 0) {
                son[fa[i]][sonCnt[fa[i]]++] = i;
            }
        }
        long long inv = power(10000, MOD - 2);
        for (int i = 1; i <= n; i++) {
            if (sonCnt[i] == 0) {
                sorted_[++cntv] = arr[i];
            } else {
                arr[i] = (int) (inv * arr[i] % MOD);
            }
        }
        sort(sorted_ + 1, sorted_ + cntv + 1);
        int len = 1;
        for (int i = 2; i <= cntv; i++) {
            if (sorted_[len] != sorted_[i]) {
                sorted_[++len] = sorted_[i];
            }
        }
        cntv = len;
        for (int i = 1; i <= n; i++) {
            if (sonCnt[i] == 0) {
                arr[i] = kth(arr[i]);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Minimax1;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::fa[i];
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    C::prepare();
    // C::dp1(1);
    C::dp2();
    C::getd(1, C::cntv, C::root[1]);
    long long ans = 0;
    for (int i = 1; i <= C::cntv; i++) {
        ans = (ans + 1LL * i * C::sorted_[i] % C::MOD * C::D[i] % C::MOD * C::D[i]) % C::MOD;
    }
    cout << ans << '\n';
    return 0;
}
#endif
