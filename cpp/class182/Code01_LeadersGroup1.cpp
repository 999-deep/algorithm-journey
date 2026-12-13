// ============================================================
// 第 182 集 线段树的合并与分裂-下 · Code01_LeadersGroup1
// 题目：P4577 领导集团问题（树型 dp + 线段树合并，java 版对照）
//   一共有 n 个节点，给定每个点的点权，所有节点组成一棵树
//   1 号节点是整棵树的头，其他节点的父亲都会给出
//   选了 u、v 两点且 u 是 v 的祖先，要求 点权[u] <= 点权[v]
//   打印最多能在树上选几个点
//   1 <= n <= 2 * 10^5，1 <= 点权 <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P4577
// 原文件  ：src/class182/Code01_LeadersGroup1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LeadersGroup1.cpp -o Code01_LeadersGroup1
// 说明    ：ACM 模式；链状数据递归深度 2*10^5，需要 -Wl,--stack,268435456。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code01_LeadersGroup1 {

    static const int MAXN = 200001;
    static const int MAXT = MAXN * 20;

    inline static int n;
    inline static int arr[MAXN];
    inline static int sorted_[MAXN];
    inline static int cntv;

    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int cntg;

    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int maxv[MAXT];
    inline static int addLazy[MAXT];
    inline static int cntt;

    // 第一个 >= num 的下标（原 java 里叫 sorted，这里避开 std::sorted 的混淆叫 sorted_）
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

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void up(int i) {
        maxv[i] = max(maxv[ls[i]], maxv[rs[i]]);
    }

    static void lazy(int i, int v) {
        if (i != 0) {
            maxv[i] += v;
            addLazy[i] += v;
        }
    }

    static void down(int i) {
        if (addLazy[i] > 0) {
            lazy(ls[i], addLazy[i]);
            lazy(rs[i], addLazy[i]);
            addLazy[i] = 0;
        }
    }

    // jobi 来了个新值 jobv，如果比之前获得的值更大就更新，否则不更新
    static int update(int jobi, int jobv, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = ++cntt;
        }
        if (l == r) {
            maxv[rt] = max(maxv[rt], jobv);
        } else {
            down(rt);
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
            } else {
                rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
            }
            up(rt);
        }
        return rt;
    }

    // 查询 [jobl..jobr] 范围上的最大值
    static int query(int jobl, int jobr, int l, int r, int i) {
        if (i == 0) {
            return 0;
        }
        if (jobl <= l && r <= jobr) {
            return maxv[i];
        }
        down(i);
        int mid = (l + r) >> 1;
        int ans = 0;
        if (jobl <= mid) {
            ans = max(ans, query(jobl, jobr, l, mid, ls[i]));
        }
        if (jobr > mid) {
            ans = max(ans, query(jobl, jobr, mid + 1, r, rs[i]));
        }
        return ans;
    }

    // 线段树合并
    // max1 代表 dp[u][r+1...] 的最大值，max2 代表 dp[v][r+1...] 的最大值
    static int merge(int l, int r, int t1, int t2, int max1, int max2) {
        if (t1 == 0 || t2 == 0) {
            if (t1 != 0) {
                lazy(t1, max2);
            }
            if (t2 != 0) {
                lazy(t2, max1);
            }
            return t1 + t2;
        }
        if (l == r) {
            maxv[t1] += max(maxv[t2], max2);
        } else {
            down(t1);
            down(t2);
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2], max(max1, maxv[rs[t1]]), max(max2, maxv[rs[t2]]));
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2], max1, max2);
            up(t1);
        }
        return t1;
    }

    static void dp(int u) {
        int sum = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            dp(v);
            sum += query(arr[u], cntv, 1, cntv, root[v]);
            // 不选 u 的情况，每棵子树合并一遍
            root[u] = merge(1, cntv, root[u], root[v], 0, 0);
        }
        // 选 u 的情况，最后 sum 需要加 1
        root[u] = update(arr[u], sum + 1, 1, cntv, root[u]);
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted_[++cntv] = arr[i];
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
            arr[i] = kth(arr[i]);
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_LeadersGroup1;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 2, fa; i <= C::n; i++) {
        cin >> fa;
        C::addEdge(fa, i);
    }
    C::prepare();
    C::dp(1);
    cout << C::query(1, C::cntv, 1, C::cntv, C::root[1]) << '\n';
    return 0;
}
#endif
