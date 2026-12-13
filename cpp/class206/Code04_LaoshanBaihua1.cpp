// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code04_LaoshanBaihua1
// 题目：崂山白花蛇草水 · LOJ 6016 / 洛谷 P4848
//   网格 n*n，q 条操作：
//     1 a b v     : 在 (a, b) 加一个权值为 v 的点
//     2 a b c d k : 查询左下 (a, b)、右上 (c, d) 矩形内第 k 大的点权
//   点不够 k 个输出 NAIVE!ORZzyz.
//   强制在线：所有参数要和 lastAns 异或后再用。
// 题目链接：https://loj.ac/p/6016
//          https://www.luogu.com.cn/problem/P4848
// 原文件  ：src/class206/Code04_LaoshanBaihua1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LaoshanBaihua1.cpp -o Code04_1
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
//           原题推荐交 LOJ，洛谷的测试是卡常竞赛。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 崂山白花蛇草水，java 版翻译
// 外层权值线段树（值域 1..1e9，动态开点），每个权值节点背后挂一棵
// 维护坐标 (x, y) 的 K-D 树。查询第 k 大 = 从右儿子往左走，
// 先数右半边矩形里有几个点，够 k 就往右、否则 k 减去再往左。
struct Code04_LaoshanBaihua1 {

    static const int MAXN = 100001;
    static const int MAXT = 3100001;
    static const int MAXV = 1000000000;
    static const int INF = 1 << 30;
    inline static int n, q;

    // 权值线段树节点计数
    inline static int cntseg;
    // K-D树的节点计数
    inline static int cntkdt;

    // 外层是权值线段树，开点的设计
    inline static int rootseg;
    inline static int lseg[MAXT];
    inline static int rseg[MAXT];

    // 每个权值线段树的节点，背后是一棵动态kdt
    inline static int rootkdt[MAXT];

    inline static int x[MAXT];
    inline static int y[MAXT];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int siz[MAXT];
    inline static int xmin[MAXT];
    inline static int xmax[MAXT];
    inline static int ymin[MAXT];
    inline static int ymax[MAXT];

    static constexpr double ALPHA = 0.7;
    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;

    inline static int arr[MAXN];
    inline static int treeSiz;

    // 原 java 用 Math.random()，这里换成固定种子的 mt19937
    inline static mt19937 rng{206};

    static int init(int qx, int qy) {
        cntkdt++;
        x[cntkdt] = qx;
        y[cntkdt] = qy;
        ls[cntkdt] = rs[cntkdt] = 0;
        siz[cntkdt] = 1;
        xmin[cntkdt] = xmax[cntkdt] = qx;
        ymin[cntkdt] = ymax[cntkdt] = qy;
        return cntkdt;
    }

    static void maintain(int i) {
        siz[i] = 1 + siz[ls[i]] + siz[rs[i]];
        xmin[i] = min(x[i], min(xmin[ls[i]], xmin[rs[i]]));
        xmax[i] = max(x[i], max(xmax[ls[i]], xmax[rs[i]]));
        ymin[i] = min(y[i], min(ymin[ls[i]], ymin[rs[i]]));
        ymax[i] = max(y[i], max(ymax[ls[i]], ymax[rs[i]]));
    }

    static int compareNode(int i, int j, int dimension) {
        int v1 = dimension == 0 ? x[i] : y[i];
        int v2 = dimension == 0 ? x[j] : y[j];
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
        ls[rt] = build(l, mid - 1, dimension ^ 1);
        rs[rt] = build(mid + 1, r, dimension ^ 1);
        maintain(rt);
        return rt;
    }

    static bool balance(int i) {
        return ALPHA * siz[i] >= max(siz[ls[i]], siz[rs[i]]);
    }

    static void dfs(int i) {
        if (i != 0) {
            arr[++treeSiz] = i;
            dfs(ls[i]);
            dfs(rs[i]);
        }
    }

    static void rebuild(int version) {
        if (top != 0) {
            treeSiz = 0;
            dfs(top);
            int newRoot = build(1, treeSiz, topDimension);
            if (topFather == 0) {
                rootkdt[version] = newRoot;
            } else if (topSide == 1) {
                ls[topFather] = newRoot;
            } else {
                rs[topFather] = newRoot;
            }
        }
    }

    static int addKdt(int insertNode, int u, int fa, int side, int dimension) {
        if (u == 0) {
            return insertNode;
        }
        if (compareNode(insertNode, u, dimension) <= 0) {
            ls[u] = addKdt(insertNode, ls[u], u, 1, dimension ^ 1);
        } else {
            rs[u] = addKdt(insertNode, rs[u], u, 2, dimension ^ 1);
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

    static void addKdt(int version, int qx, int qy) {
        top = topFather = topSide = topDimension = 0;
        int insertNode = init(qx, qy);
        rootkdt[version] = addKdt(insertNode, rootkdt[version], 0, 0, 0);
        rebuild(version);
    }

    // 权值线段树上增加点，沿路径上的每个节点都往自己的 K-D 树里插一个点
    static int add(int qx, int qy, int qv, int l, int r, int i) {
        if (i == 0) {
            i = ++cntseg;
        }
        addKdt(i, qx, qy);
        if (l < r) {
            int mid = (l + r) >> 1;
            if (qv <= mid) {
                lseg[i] = add(qx, qy, qv, l, mid, lseg[i]);
            } else {
                rseg[i] = add(qx, qy, qv, mid + 1, r, rseg[i]);
            }
        }
        return i;
    }

    // 查询一棵KDT中，矩形内有多少个点
    static int queryCount(int a, int b, int c, int d, int i) {
        if (i == 0) {
            return 0;
        }
        if (xmax[i] < a || c < xmin[i] || ymax[i] < b || d < ymin[i]) {
            return 0;
        }
        if (a <= xmin[i] && xmax[i] <= c && b <= ymin[i] && ymax[i] <= d) {
            return siz[i];
        }
        int ans = 0;
        if (a <= x[i] && x[i] <= c && b <= y[i] && y[i] <= d) {
            ans = 1;
        }
        ans += queryCount(a, b, c, d, ls[i]);
        ans += queryCount(a, b, c, d, rs[i]);
        return ans;
    }

    // 查询权值线段树中，矩形内第k大的点权，确定存在
    static int query(int a, int b, int c, int d, int k, int l, int r, int i) {
        if (l == r) {
            return l;
        }
        int mid = (l + r) >> 1;
        int cnt = queryCount(a, b, c, d, rootkdt[rseg[i]]);
        if (cnt >= k) {
            return query(a, b, c, d, k, mid + 1, r, rseg[i]);
        } else {
            return query(a, b, c, d, k - cnt, l, mid, lseg[i]);
        }
    }

    // 原 java 的 FastReader 在这里用关同步的 cin 代替
    static void solve() {
        cin >> n >> q;
        xmin[0] = ymin[0] = INF;
        xmax[0] = ymax[0] = -INF;
        int op, a, b, c, d, v, k, lastAns = 0;
        for (int i = 1; i <= q; i++) {
            cin >> op;
            if (op == 1) {
                cin >> a >> b >> v;
                a ^= lastAns;
                b ^= lastAns;
                v ^= lastAns;
                rootseg = add(a, b, v, 1, MAXV, rootseg);
            } else {
                cin >> a >> b >> c >> d >> k;
                a ^= lastAns;
                b ^= lastAns;
                c ^= lastAns;
                d ^= lastAns;
                k ^= lastAns;
                if (queryCount(a, b, c, d, rootkdt[rootseg]) >= k) {
                    lastAns = query(a, b, c, d, k, 1, MAXV, rootseg);
                } else {
                    lastAns = 0;
                }
                if (lastAns == 0) {
                    cout << "NAIVE!ORZzyz.\n";
                } else {
                    cout << lastAns << '\n';
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code04_LaoshanBaihua1::solve();
    return 0;
}
#endif