// ============================================================
// 第 182 集 线段树的合并与分裂-下 · Code02_Minimax2
// 题目：P5298 [PKUWC2018] Minimax（作者课上 C++ 版）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里原样还原成可编译的 .cpp。
//   逻辑与 Code02_Minimax1 完全一样，区别只在于 dp 用递归版（Java 栈会爆，C++ 不会）。
//   1 <= n <= 3 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P5298
// 原文件  ：src/class182/Code02_Minimax2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Minimax2.cpp -o Code02_Minimax2
// 说明    ：ACM 模式；链状数据递归深度 3*10^5，需要 -Wl,--stack,268435456。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_Minimax2 {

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

    static long long power(long long x, int p) {
        long long ans = 1;
        while (p) {
            if (p & 1) {
                ans = ans * x % MOD;
            }
            x = x * x % MOD;
            p >>= 1;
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
        if (i) {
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

    static int merge(int l, int r, int t1, int t2, int p, long long sum1, long long sum2) {
        if (t1 == 0 || t2 == 0) {
            if (t1) {
                lazy(t1, sum2);
            }
            if (t2) {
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

    static void dp(int u) {
        if (sonCnt[u] == 0) {
            root[u] = insert(arr[u], 1, cntv, root[u]);
        } else if (sonCnt[u] == 1) {
            dp(son[u][0]);
            root[u] = root[son[u][0]];
        } else {
            dp(son[u][0]);
            dp(son[u][1]);
            root[u] = merge(1, cntv, root[son[u][0]], root[son[u][1]], arr[u], 0, 0);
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
    using C = Code02_Minimax2;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::fa[i];
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    C::prepare();
    C::dp(1);
    C::getd(1, C::cntv, C::root[1]);
    long long ans = 0;
    for (int i = 1; i <= C::cntv; i++) {
        ans = (ans + (1LL * i * C::sorted_[i]) % C::MOD * C::D[i] % C::MOD * C::D[i] % C::MOD) % C::MOD;
    }
    cout << ans << '\n';
    return 0;
}
#endif
