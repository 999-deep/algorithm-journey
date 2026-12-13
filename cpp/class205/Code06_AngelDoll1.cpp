// ============================================================
// 第 205 集【挺难】K-D树  ·  Code06_AngelDoll1
// 题目：天使玩偶
//   操作 1 x y：加入点 (x,y)
//   操作 2 x y：询问已加入点里，和 (x,y) 曼哈顿距离最近的距离
//   1<=n、m<=3*10^5，0<=x、y<=10^6
// 题目链接：https://www.luogu.com.cn/problem/P4169
// 原文件  ：src/class205/Code06_AngelDoll1.java（java 版，替罪羊式重建）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_AngelDoll1.cpp -o Code06
// 说明    ：本题卡空间，java 实现过不去，思路以 C++ 版为准。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code06_AngelDoll1 {

    inline static const int MAXN = 1000001;
    inline static const int INF = 1 << 30;
    inline static int n, m;

    inline static int x[MAXN];
    inline static int y[MAXN];
    inline static int cntkdt;

    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int siz[MAXN];
    inline static int xmin[MAXN];
    inline static int xmax[MAXN];
    inline static int ymin[MAXN];
    inline static int ymax[MAXN];

    inline static const double ALPHA = 0.7;

    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;

    inline static int arr[MAXN];
    inline static int treeSiz;

    inline static int queryAns;

    inline static mt19937 rng{(unsigned) chrono::steady_clock::now().time_since_epoch().count()};

    static int init(int qx, int qy) {
        cntkdt++;
        x[cntkdt] = qx;
        y[cntkdt] = qy;
        ls[cntkdt] = 0;
        rs[cntkdt] = 0;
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
        return ALPHA * siz[i] >= (double) max(siz[ls[i]], siz[rs[i]]);
    }

    static void dfs(int i) {
        if (i == 0) {
            return;
        }
        arr[++treeSiz] = i;
        dfs(ls[i]);
        dfs(rs[i]);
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
        if (compareNode(insertNode, u, dimension) <= 0) {
            ls[u] = add(insertNode, ls[u], u, 1, dimension ^ 1);
        } else {
            rs[u] = add(insertNode, rs[u], u, 2, dimension ^ 1);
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

    static void add(int qx, int qy) {
        top = topFather = topSide = topDimension = 0;
        int insertNode = init(qx, qy);
        root = add(insertNode, root, 0, 0, 0);
        rebuild();
    }

    // 曼哈顿距离的估计函数：点 (qx,qy) 到 i 掌管矩形的最小曼哈顿距离
    static int guess(int qx, int qy, int i) {
        if (i == 0) {
            return INF;
        }
        int dx = qx < xmin[i] ? xmin[i] - qx : (qx > xmax[i] ? qx - xmax[i] : 0);
        int dy = qy < ymin[i] ? ymin[i] - qy : (qy > ymax[i] ? qy - ymax[i] : 0);
        return dx + dy;
    }

    static void updateAns(int qx, int qy, int i) {
        if (i == 0) {
            return;
        }
        queryAns = min(queryAns, abs(qx - x[i]) + abs(qy - y[i]));
        int gl = guess(qx, qy, ls[i]);
        int gr = guess(qx, qy, rs[i]);
        if (gl < gr) {
            if (gl < queryAns) {
                updateAns(qx, qy, ls[i]);
            }
            if (gr < queryAns) {
                updateAns(qx, qy, rs[i]);
            }
        } else {
            if (gr < queryAns) {
                updateAns(qx, qy, rs[i]);
            }
            if (gl < queryAns) {
                updateAns(qx, qy, ls[i]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code06_AngelDoll1;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    C::xmin[0] = C::ymin[0] = C::INF;
    C::xmax[0] = C::ymax[0] = -C::INF;
    for (int i = 1, qx, qy; i <= C::n; i++) {
        cin >> qx >> qy;
        C::add(qx, qy);
    }
    for (int i = 1, op, qx, qy; i <= C::m; i++) {
        cin >> op >> qx >> qy;
        if (op == 1) {
            C::add(qx, qy);
        } else {
            C::queryAns = C::INF;
            C::updateAns(qx, qy, C::root);
            cout << C::queryAns << "\n";
        }
    }
    return 0;
}
#endif