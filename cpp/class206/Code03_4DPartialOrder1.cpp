// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code03_4DPartialOrder1
// 题目：四维偏序最长链 · 洛谷 P3769
//   n 个点，每个点四维坐标 (a, b, c, d)，可以任意排列，
//   点 x 后面能接点 y 当且仅当 x 每个维度都 <= y 对应维度，
//   每个点最多用一次，问最多能选几个点。
// 题目链接：https://www.luogu.com.cn/problem/P3769
// 原文件  ：src/class206/Code03_4DPartialOrder1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_4DPartialOrder1.cpp -o Code03_1
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 四维偏序最长链，java 版翻译
// 先按 (a, b, c, d) 字典序排序，这样 a 维天然有序；
// 再按 b 值离散出排名，外层用「树状数组套动态 K-D 树」：
//   树状数组下标 = b 的排名，每个下标背后一棵维护 (c, d) 的 K-D 树，
//   K-D 树上存 dp 值、维护 (c, d) 包围盒和子树 maxdp。
struct Code03_4DPartialOrder1 {

    static const int MAXN = 50001;
    static const int MAXT = 500001;
    static const int INF = 1 << 30;
    inline static int n;

    inline static int abcd[MAXN][4];

    // b值、点的编号
    inline static int bi[MAXN][2];

    // (b值，点编号)的排名
    inline static int ranking[MAXN];

    // K-D树维护c、d坐标
    inline static int c[MAXT];
    inline static int d[MAXT];
    inline static int cntkdt;

    // 每个树状数组的下标，背后是一棵动态kdt
    inline static int rootkdt[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int siz[MAXT];
    inline static int cmin[MAXT];
    inline static int cmax[MAXT];
    inline static int dmin[MAXT];
    inline static int dmax[MAXT];

    // 单点结尾时的最长偏序链的长度
    inline static int dp[MAXT];
    // 区域的最大dp值
    inline static int maxdp[MAXT];

    static constexpr double ALPHA = 0.7;
    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;

    inline static int arr[MAXN];
    inline static int treeSiz;

    // 原 java 用 Math.random()，这里换成固定种子的 mt19937
    inline static mt19937 rng{206};

    static int init(int qc, int qd, int qv) {
        cntkdt++;
        c[cntkdt] = qc;
        d[cntkdt] = qd;
        ls[cntkdt] = rs[cntkdt] = 0;
        siz[cntkdt] = 1;
        cmin[cntkdt] = cmax[cntkdt] = qc;
        dmin[cntkdt] = dmax[cntkdt] = qd;
        dp[cntkdt] = maxdp[cntkdt] = qv;
        return cntkdt;
    }

    static void maintain(int i) {
        siz[i] = 1 + siz[ls[i]] + siz[rs[i]];
        cmin[i] = min(c[i], min(cmin[ls[i]], cmin[rs[i]]));
        cmax[i] = max(c[i], max(cmax[ls[i]], cmax[rs[i]]));
        dmin[i] = min(d[i], min(dmin[ls[i]], dmin[rs[i]]));
        dmax[i] = max(d[i], max(dmax[ls[i]], dmax[rs[i]]));
        maxdp[i] = max(dp[i], max(maxdp[ls[i]], maxdp[rs[i]]));
    }

    static int compareNode(int i, int j, int dimension) {
        int v1 = dimension == 0 ? c[i] : d[i];
        int v2 = dimension == 0 ? c[j] : d[j];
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

    static void addKdt(int version, int qx, int qy, int qv) {
        top = topFather = topSide = topDimension = 0;
        int insertNode = init(qx, qy, qv);
        rootkdt[version] = addKdt(insertNode, rootkdt[version], 0, 0, 0);
        rebuild(version);
    }

    static int lowbit(int i) {
        return i & -i;
    }

    // 新增一个状态，b排名为rank，二维坐标为(qc, qd)，dp值为qv
    static void add(int rank, int qc, int qd, int qv) {
        for (int i = rank; i <= n; i += lowbit(i)) {
            addKdt(i, qc, qd, qv);
        }
    }

    inline static int queryAns;

    // 一棵KDT中查询，c坐标 <= qc，d坐标 <= qd，最大的dp值
    static void updateAns(int qc, int qd, int i) {
        if (i == 0) {
            return;
        }
        if (cmin[i] > qc || dmin[i] > qd) {
            return;
        }
        if (maxdp[i] <= queryAns) {
            return;
        }
        if (cmax[i] <= qc && dmax[i] <= qd) {
            queryAns = max(queryAns, maxdp[i]);
            return;
        }
        if (c[i] <= qc && d[i] <= qd) {
            queryAns = max(queryAns, dp[i]);
        }
        updateAns(qc, qd, ls[i]);
        updateAns(qc, qd, rs[i]);
    }

    // 查询b排名 <= rank，c坐标 <= qc，d坐标 <= qd，最大的dp值
    static int query(int rank, int qc, int qd) {
        queryAns = 0;
        for (int i = rank; i > 0; i -= lowbit(i)) {
            updateAns(qc, qd, rootkdt[i]);
        }
        return queryAns;
    }

    // 四维字典序
    // std::sort 排不了 int[4] 这种数组元素（数组不可赋值），所以用 qsort 整行搬
    static int cmpABCD(const void *a, const void *b) {
        const int *p = (const int *) a;
        const int *q = (const int *) b;
        for (int i = 0; i < 4; i++) {
            if (p[i] != q[i]) {
                return p[i] < q[i] ? -1 : 1;
            }
        }
        return 0;
    }

    // (b值, 排好序后的下标)
    static int cmpBI(const void *a, const void *b) {
        const int *p = (const int *) a;
        const int *q = (const int *) b;
        if (p[0] != q[0]) {
            return p[0] < q[0] ? -1 : 1;
        }
        return p[1] < q[1] ? -1 : (p[1] > q[1] ? 1 : 0);
    }

    static void prepare() {
        // 按四维字典序排序，a 维就固定下来了
        qsort(abcd + 1, n, sizeof(abcd[0]), cmpABCD);
        for (int i = 1; i <= n; i++) {
            bi[i][0] = abcd[i][1];
            bi[i][1] = i;
        }
        // 按 b 值离散化，b 相同则按排好序后的下标
        qsort(bi + 1, n, sizeof(bi[0]), cmpBI);
        for (int i = 1; i <= n; i++) {
            ranking[bi[i][1]] = i;
        }
        cmin[0] = dmin[0] = INF;
        cmax[0] = dmax[0] = -INF;
    }

    // 原 java 的 FastReader 在这里用关同步的 cin 代替
    static void solve() {
        cin >> n;
        for (int i = 1; i <= n; i++) {
            cin >> abcd[i][0] >> abcd[i][1] >> abcd[i][2] >> abcd[i][3];
        }
        prepare();
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            int cur = query(ranking[i], abcd[i][2], abcd[i][3]) + 1;
            ans = max(ans, cur);
            add(ranking[i], abcd[i][2], abcd[i][3], cur);
        }
        cout << ans << '\n';
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code03_4DPartialOrder1::solve();
    return 0;
}
#endif