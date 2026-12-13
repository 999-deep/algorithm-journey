// ============================================================
// 第 205 集【挺难】K-D树  ·  Code05_KdtLazyTag3
// 题目：k 维 K-D 树 + 懒更新（1 加点 / 2 区域点权整体加 / 3 区域点权求和，强制在线）
//   2<=k<=3，1<=m<=10^5
// 题目链接：https://www.luogu.com.cn/problem/P14312
// 原文件  ：src/class205/Code05_KdtLazyTag3.java（java 版，二进制分组代替替罪羊重建）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_KdtLazyTag3.cpp -o Code05c
// 说明    ：本题卡空间，java 实现过不去，思路以 C++ 版为准。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_KdtLazyTag3 {

    inline static const int MAXN = 200001;
    inline static const int MAXP = 19;
    inline static const int MAXK = 3;
    inline static const long long INF = 1LL << 60;
    inline static int k, m;

    inline static long long pos[MAXN][MAXK];
    inline static long long val[MAXN];
    inline static int arr[MAXN];

    inline static long long qx[MAXK];
    inline static long long qy[MAXK];
    inline static long long qv;

    inline static int cntkdt;
    inline static int root[MAXP];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int siz[MAXN];
    inline static long long sum[MAXN];

    inline static long long minv[MAXN][MAXK];
    inline static long long maxv[MAXN][MAXK];

    inline static long long addTag[MAXN];

    inline static mt19937 rng{(unsigned) chrono::steady_clock::now().time_since_epoch().count()};

    static void maintain(int i) {
        siz[i] = 1 + siz[ls[i]] + siz[rs[i]];
        sum[i] = val[i] + sum[ls[i]] + sum[rs[i]];
        for (int d = 0; d < k; d++) {
            minv[i][d] = min(pos[i][d], min(minv[ls[i]][d], minv[rs[i]][d]));
            maxv[i][d] = max(pos[i][d], max(maxv[ls[i]][d], maxv[rs[i]][d]));
        }
    }

    static void lazy(int i, long long v) {
        if (i != 0) {
            val[i] += v;
            sum[i] += v * siz[i];
            addTag[i] += v;
        }
    }

    static void down(int i) {
        if (addTag[i] != 0) {
            lazy(ls[i], addTag[i]);
            lazy(rs[i], addTag[i]);
            addTag[i] = 0;
        }
    }

    static int compareNode(int i, int j, int dimension) {
        long long v1 = pos[i][dimension];
        long long v2 = pos[j][dimension];
        return v1 == v2 ? 0 : v1 < v2 ? -1 : 1;
    }

    static void swap(int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    inline static int first, last;

    static void partition(int l, int r, int pidx, int dimension) {
        first = l;
        last = r;
        int i = l;
        while (i <= last) {
            int cmp = compareNode(arr[i], pidx, dimension);
            if (cmp == 0) {
                i++;
            } else if (cmp < 0) {
                swap(first++, i++);
            } else {
                swap(i, last--);
            }
        }
    }

    static void randSelect(int l, int r, int i, int dimension) {
        while (l <= r) {
            int pidx = arr[l + (int) (rng() % (unsigned) (r - l + 1))];
            partition(l, r, pidx, dimension);
            if (i < first) {
                r = first - 1;
            } else if (i > last) {
                l = last + 1;
            } else {
                break;
            }
        }
    }

    static int build(int l, int r, int dimension) {
        if (l > r) {
            return 0;
        }
        int mid = (l + r) >> 1;
        randSelect(l, r, mid, dimension);
        int rt = arr[mid];
        ls[rt] = build(l, mid - 1, (dimension + 1) % k);
        rs[rt] = build(mid + 1, r, (dimension + 1) % k);
        maintain(rt);
        return rt;
    }

    // 分组的树中，懒更新全部下发到底
    static void dfs(int i) {
        if (i != 0) {
            down(i);
            dfs(ls[i]);
            dfs(rs[i]);
        }
    }

    // 二进制分组的方式加入节点
    static void addNode() {
        cntkdt++;
        for (int d = 0; d < k; d++) {
            pos[cntkdt][d] = qx[d];
        }
        val[cntkdt] = qv;
        arr[cntkdt] = cntkdt;
        int p = 0;
        while (root[p] != 0) {
            // 合并更大的分组之前，需要先处理懒更新
            dfs(root[p]);
            root[p++] = 0;
        }
        root[p] = build(cntkdt - (1 << p) + 1, cntkdt, 0);
    }

    static bool outside(int i) {
        for (int d = 0; d < k; d++) {
            if (maxv[i][d] < qx[d] || qy[d] < minv[i][d]) {
                return true;
            }
        }
        return false;
    }

    static bool covered(int i) {
        for (int d = 0; d < k; d++) {
            if (qx[d] > minv[i][d] || qy[d] < maxv[i][d]) {
                return false;
            }
        }
        return true;
    }

    static bool pointIn(int i) {
        for (int d = 0; d < k; d++) {
            if (qx[d] > pos[i][d] || qy[d] < pos[i][d]) {
                return false;
            }
        }
        return true;
    }

    static void addValue(int i) {
        if (i == 0) {
            return;
        }
        if (outside(i)) {
            return;
        }
        if (covered(i)) {
            lazy(i, qv);
            return;
        }
        if (pointIn(i)) {
            val[i] += qv;
        }
        down(i);
        addValue(ls[i]);
        addValue(rs[i]);
        maintain(i);
    }

    // 每棵分树都要修改
    static void addValue() {
        for (int p = 0; p < MAXP; p++) {
            addValue(root[p]);
        }
    }

    static long long querySum(int i) {
        if (i == 0) {
            return 0;
        }
        if (outside(i)) {
            return 0;
        }
        if (covered(i)) {
            return sum[i];
        }
        long long ans = 0;
        if (pointIn(i)) {
            ans += val[i];
        }
        down(i);
        ans += querySum(ls[i]);
        ans += querySum(rs[i]);
        return ans;
    }

    // 每棵分树都要查询
    static long long querySum() {
        long long ans = 0;
        for (int p = 0; p < MAXP; p++) {
            ans += querySum(root[p]);
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code05_KdtLazyTag3;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::k >> C::m;
    for (int d = 0; d < C::k; d++) {
        C::minv[0][d] = C::INF;
        C::maxv[0][d] = -C::INF;
    }
    long long lastAns = 0;
    for (int i = 1, op; i <= C::m; i++) {
        cin >> op;
        if (op == 1) {
            for (int d = 0; d < C::k; d++) {
                cin >> C::qx[d];
                C::qx[d] ^= lastAns;
            }
            cin >> C::qv;
            C::qv ^= lastAns;
            C::addNode();
        } else {
            for (int d = 0; d < C::k; d++) {
                cin >> C::qx[d];
                C::qx[d] ^= lastAns;
            }
            for (int d = 0; d < C::k; d++) {
                cin >> C::qy[d];
                C::qy[d] ^= lastAns;
            }
            if (op == 2) {
                cin >> C::qv;
                C::qv ^= lastAns;
                C::addValue();
            } else {
                lastAns = C::querySum();
                cout << lastAns << "\n";
            }
        }
    }
    return 0;
}
#endif