// ============================================================
// 第 205 集【挺难】K-D树  ·  Code07_3DPartialOrder1
// 题目：三维偏序（K-D树解法，非正解，正解是 CDQ 分治）
//   n 个三元组，对每个点求「三维都 <= 它」的点数，输出 n 个数：
//   个数为 0 的有几个、为 1 的有几个 ……（从 0 到 n-1 各一行）
//   1<=n<=10^5，1<=a、b、c<=k<=2*10^5
// 题目链接：https://www.luogu.com.cn/problem/P3810
// 原文件  ：src/class205/Code07_3DPartialOrder1.java（java 版，替罪羊式重建）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_3DPartialOrder1.cpp -o Code07
// 说明    ：本题卡空间/卡常数，java 实现过不去，思路以 C++ 版为准。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct ABC {
    int a, b, c;
};

// 只按第一维排序
struct ACmp {
    bool operator()(const ABC& x, const ABC& y) const {
        return x.a < y.a;
    }
};

struct Code07_3DPartialOrder1 {

    inline static const int MAXN = 100001;
    inline static const int INF = 1 << 30;
    inline static int n, k;

    inline static ABC abc[MAXN];

    // K-D 树只建在第二维、第三维上
    inline static int b[MAXN];
    inline static int c[MAXN];

    inline static int cntkdt;
    inline static int root;
    inline static int siz[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int bmin[MAXN];
    inline static int bmax[MAXN];
    inline static int cmin[MAXN];
    inline static int cmax[MAXN];

    inline static const double ALPHA = 0.7;
    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;

    inline static int arr[MAXN];
    inline static int treeSiz;

    // 答案是「有几个点被恰好 fi 个点偏序」
    inline static int ans[MAXN];

    inline static mt19937 rng{(unsigned) chrono::steady_clock::now().time_since_epoch().count()};

    static int init(int qb, int qc) {
        cntkdt++;
        b[cntkdt] = qb;
        c[cntkdt] = qc;
        ls[cntkdt] = rs[cntkdt] = 0;
        siz[cntkdt] = 1;
        bmin[cntkdt] = bmax[cntkdt] = qb;
        cmin[cntkdt] = cmax[cntkdt] = qc;
        return cntkdt;
    }

    static void maintain(int i) {
        siz[i] = siz[ls[i]] + siz[rs[i]] + 1;
        bmin[i] = min(b[i], min(bmin[ls[i]], bmin[rs[i]]));
        bmax[i] = max(b[i], max(bmax[ls[i]], bmax[rs[i]]));
        cmin[i] = min(c[i], min(cmin[ls[i]], cmin[rs[i]]));
        cmax[i] = max(c[i], max(cmax[ls[i]], cmax[rs[i]]));
    }

    static int compareNode(int i, int j, int dimension) {
        int v1 = dimension == 0 ? b[i] : c[i];
        int v2 = dimension == 0 ? b[j] : c[j];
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

    // 查询 <= qb 并且 <= qc 点的数量
    static int query(int qb, int qc, int i) {
        if (i == 0) {
            return 0;
        }
        if (bmin[i] > qb || cmin[i] > qc) {
            return 0;
        }
        if (bmax[i] <= qb && cmax[i] <= qc) {
            return siz[i];
        }
        int ans = 0;
        if (b[i] <= qb && c[i] <= qc) {
            ans++;
        }
        ans += query(qb, qc, ls[i]);
        ans += query(qb, qc, rs[i]);
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code07_3DPartialOrder1;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::k;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::abc[i].a >> C::abc[i].b >> C::abc[i].c;
    }
    sort(C::abc + 1, C::abc + C::n + 1, ACmp());
    C::bmin[0] = C::cmin[0] = C::INF;
    C::bmax[0] = C::cmax[0] = -C::INF;
    // 第一维相同的点必须一起加、一起查，才能保证不把自己算进去也不漏掉同组
    for (int l = 1, r = 1; l <= C::n; l = ++r) {
        while (r + 1 <= C::n && C::abc[r + 1].a == C::abc[l].a) {
            r++;
        }
        for (int i = l; i <= r; i++) {
            C::add(C::abc[i].b, C::abc[i].c);
        }
        for (int i = l; i <= r; i++) {
            int fi = C::query(C::abc[i].b, C::abc[i].c, C::root) - 1;
            C::ans[fi]++;
        }
    }
    for (int d = 0; d < C::n; d++) {
        cout << C::ans[d] << "\n";
    }
    return 0;
}
#endif