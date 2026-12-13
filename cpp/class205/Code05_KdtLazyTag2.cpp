// ============================================================
// 第 205 集【挺难】K-D树  ·  Code05_KdtLazyTag2
// 题目：k 维 K-D 树 + 懒更新（1 加点 / 2 区域点权整体加 / 3 区域点权求和，强制在线）
//   2<=k<=3，1<=m<=10^5
// 题目链接：https://www.luogu.com.cn/problem/P14312
// 原文件  ：src/class205/Code05_KdtLazyTag2.java（课程自带 C++ 版，替罪羊 + nth_element）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_KdtLazyTag2.cpp -o Code05b
// 说明    ：与 Code05_KdtLazyTag1 逻辑完全一样，只把「手写随机选择」换成 std::nth_element。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_KdtLazyTag2 {

    inline static const int MAXN = 200001;
    inline static const int MAXK = 3;
    inline static const long long INF = 1LL << 60;
    inline static int k, m;

    inline static long long pos[MAXN][MAXK];
    inline static long long val[MAXN];

    inline static long long qx[MAXK];
    inline static long long qy[MAXK];
    inline static long long qv;

    inline static int cntkdt;
    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int siz[MAXN];
    inline static long long sum[MAXN];

    inline static long long minv[MAXN][MAXK];
    inline static long long maxv[MAXN][MAXK];

    inline static long long addTag[MAXN];

    inline static const double ALPHA = 0.7;
    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;
    inline static int arr[MAXN];
    inline static int treeSiz;

    static int init() {
        cntkdt++;
        for (int d = 0; d < k; d++) {
            pos[cntkdt][d] = qx[d];
            minv[cntkdt][d] = maxv[cntkdt][d] = qx[d];
        }
        val[cntkdt] = qv;
        ls[cntkdt] = rs[cntkdt] = 0;
        siz[cntkdt] = 1;
        sum[cntkdt] = qv;
        addTag[cntkdt] = 0;
        return cntkdt;
    }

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

    struct Cmp {
        int dimension;

        bool operator()(int a, int b) const {
            return compareNode(a, b, dimension) < 0;
        }
    };

    static int build(int l, int r, int dimension) {
        if (l > r) {
            return 0;
        }
        int mid = (l + r) >> 1;
        nth_element(arr + l, arr + mid, arr + r + 1, Cmp{dimension});
        int rt = arr[mid];
        ls[rt] = build(l, mid - 1, (dimension + 1) % k);
        rs[rt] = build(mid + 1, r, (dimension + 1) % k);
        maintain(rt);
        return rt;
    }

    static bool balance(int i) {
        return ALPHA * siz[i] >= (double) max(siz[ls[i]], siz[rs[i]]);
    }

    static void dfs(int i) {
        if (i != 0) {
            down(i);
            arr[++treeSiz] = i;
            dfs(ls[i]);
            dfs(rs[i]);
        }
    }

    static void rebuild() {
        if (top != 0) {
            treeSiz = 0;
            dfs(top);
            int newRoot = build(1, treeSiz, topDimension);
            if (topFather == 0) {
                root = newRoot;
            } else if (topSide == 1) {
                ls[topFather] = newRoot;
            } else {
                rs[topFather] = newRoot;
            }
        }
    }

    static int add(int insertNode, int u, int fa, int side, int dimension) {
        if (u == 0) {
            return insertNode;
        }
        down(u);
        if (compareNode(insertNode, u, dimension) <= 0) {
            ls[u] = add(insertNode, ls[u], u, 1, (dimension + 1) % k);
        } else {
            rs[u] = add(insertNode, rs[u], u, 2, (dimension + 1) % k);
        }
        maintain(u);
        if (!balance(u)) {
            top = u;
            topFather = fa;
            topSide = side;
            topDimension = dimension;
        }
        return u;
    }

    static void addNode() {
        top = topFather = topSide = topDimension = 0;
        int insertNode = init();
        root = add(insertNode, root, 0, 0, 0);
        rebuild();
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

};

#ifndef NO_MAIN
int main() {
    using C = Code05_KdtLazyTag2;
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
                C::addValue(C::root);
            } else {
                lastAns = C::querySum(C::root);
                cout << lastAns << "\n";
            }
        }
    }
    return 0;
}
#endif