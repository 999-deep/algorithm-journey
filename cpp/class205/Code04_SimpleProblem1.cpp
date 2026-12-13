// ============================================================
// 第 205 集【挺难】K-D树  ·  Code04_SimpleProblem1
// 题目：简单的题（动态加点 + 矩形内点权和，强制在线）
//   n*n 的棋盘（n 只用来校验坐标合法），每次操作：
//     1 x y v  —— 在 (x,y) 加一个权值 v 的点
//     2 x1 y1 x2 y2 —— 询问矩形内所有点权值和，输出后成为 lastAns
//   x、y、v、询问全都要异或 lastAns（lastAns 初值 0），op=3 结束。
// 题目链接：https://www.luogu.com.cn/problem/P4148
// 原文件  ：src/class205/Code04_SimpleProblem1.java（java 版，替罪羊式重建）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SimpleProblem1.cpp -o Code04
// 说明    ：P4148 卡空间（20MB 左右算不过），java 版过不去，思路以 C++ 版为准。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 动态 K-D 树，替罪羊式重建
struct Code04_SimpleProblem1 {

    inline static const int MAXN = 200001;
    inline static const int INF = 1 << 30;

    inline static int x[MAXN];
    inline static int y[MAXN];
    inline static int v[MAXN];
    inline static int cntkdt;

    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int siz[MAXN];
    inline static int sum[MAXN];
    inline static int xmin[MAXN];
    inline static int xmax[MAXN];
    inline static int ymin[MAXN];
    inline static int ymax[MAXN];

    inline static const double ALPHA = 0.7;

    // 替罪羊：记录最上方的不平衡点，以及它的父亲、它是父亲哪边的孩子、按哪个维度切开
    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;

    inline static int arr[MAXN];
    inline static int treeSiz;

    inline static mt19937 rng{(unsigned) chrono::steady_clock::now().time_since_epoch().count()};

    static void init(int qx, int qy, int qv) {
        cntkdt++;
        x[cntkdt] = qx;
        y[cntkdt] = qy;
        v[cntkdt] = qv;
        ls[cntkdt] = 0;
        rs[cntkdt] = 0;
        siz[cntkdt] = 1;
        sum[cntkdt] = qv;
        xmin[cntkdt] = xmax[cntkdt] = qx;
        ymin[cntkdt] = ymax[cntkdt] = qy;
    }

    static void maintain(int i) {
        siz[i] = 1 + siz[ls[i]] + siz[rs[i]];
        sum[i] = v[i] + sum[ls[i]] + sum[rs[i]];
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

    // 用 arr 里 [l, r] 这些点建树，返回根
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

    // 检查 i 是否平衡
    static bool balance(int i) {
        return ALPHA * siz[i] >= max(siz[ls[i]], siz[rs[i]]);
    }

    // 先序遍历收集，保证最后是平衡的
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
        // 越靠近根越不平衡，所以要一直覆盖
        if (!balance(u)) {
            top = u;
            topFather = fa;
            topSide = side;
            topDimension = dimension;
        }
        return u;
    }

    static void add(int qx, int qy, int qv) {
        top = topFather = topSide = topDimension = 0;
        init(qx, qy, qv);
        root = add(cntkdt, root, 0, 0, 0);
        rebuild();
    }

    static int query(int x1, int y1, int x2, int y2, int i) {
        if (i == 0) {
            return 0;
        }
        if (xmax[i] < x1 || x2 < xmin[i] || ymax[i] < y1 || y2 < ymin[i]) {
            return 0;
        }
        if (x1 <= xmin[i] && xmax[i] <= x2 && y1 <= ymin[i] && ymax[i] <= y2) {
            return sum[i];
        }
        int ans = 0;
        if (x1 <= x[i] && x[i] <= x2 && y1 <= y[i] && y[i] <= y2) {
            ans += v[i];
        }
        ans += query(x1, y1, x2, y2, ls[i]);
        ans += query(x1, y1, x2, y2, rs[i]);
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code04_SimpleProblem1;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, op, a, b, c, d, lastAns = 0;
    cin >> n;
    C::xmin[0] = C::ymin[0] = C::INF;
    C::xmax[0] = C::ymax[0] = -C::INF;
    cin >> op;
    while (op != 3) {
        cin >> a >> b >> c;
        a ^= lastAns;
        b ^= lastAns;
        c ^= lastAns;
        if (op == 1) {
            C::add(a, b, c);
        } else {
            cin >> d;
            d ^= lastAns;
            lastAns = C::query(a, b, c, d, C::root);
            cout << lastAns << "\n";
        }
        cin >> op;
    }
    return 0;
}
#endif