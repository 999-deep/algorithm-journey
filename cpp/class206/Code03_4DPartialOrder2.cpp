// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code03_4DPartialOrder2
// 题目：四维偏序最长链 · 洛谷 P3769
//   一共 n 个点，每个点有四维坐标 (a, b, c, d)；可以任意选择点的排列顺序，
//   每个点最多使用一次；x 的后面能放 y 当且仅当 x 每一维都 <= y 对应维，
//   求最多能选几个点。1 <= n <= 5 * 10^4，坐标绝对值 <= 10^9。
// 题目链接：https://www.luogu.com.cn/problem/P3769
// 原文件  ：src/class206/Code03_4DPartialOrder2.java
//           （原文件整份是注释掉的 C++ 版，这里恢复成可编译的 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_4DPartialOrder2.cpp -o Code03_2
// 说明    ：C++ 版和 java 版逻辑完全一样：排序后做 b 的一维偏序（树状数组），
//           树状数组每个节点挂一棵 (c, d) 的 K-D 树，维护 dp 与子树最大 dp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct ABCD {
    int a, b, c, d;
};

bool ABCDCmp(ABCD x, ABCD y) {
    if (x.a != y.a) return x.a < y.a;
    if (x.b != y.b) return x.b < y.b;
    if (x.c != y.c) return x.c < y.c;
    return x.d < y.d;
}

struct BI {
    int b, i;
};

bool BICmp(BI x, BI y) {
    if (x.b != y.b) return x.b < y.b;
    return x.i < y.i;
}

const int MAXN = 50001;
const int MAXT = 500001;
const int INF = 1 << 30;
int n;

ABCD abcd[MAXN];

BI bi[MAXN];

int ranking[MAXN];

int c[MAXT];
int d[MAXT];
int cntkdt;

int rootkdt[MAXN];
int ls[MAXT];
int rs[MAXT];
int siz[MAXT];
int cmin[MAXT];
int cmax[MAXT];
int dmin[MAXT];
int dmax[MAXT];

int dp[MAXT];
int maxdp[MAXT];

double ALPHA = 0.7;
int top;
int topFather;
int topSide;
int topDimension;
int arr[MAXN];
int treeSiz;

int init(int qc, int qd, int qv) {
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

void maintain(int i) {
    siz[i] = 1 + siz[ls[i]] + siz[rs[i]];
    cmin[i] = min(c[i], min(cmin[ls[i]], cmin[rs[i]]));
    cmax[i] = max(c[i], max(cmax[ls[i]], cmax[rs[i]]));
    dmin[i] = min(d[i], min(dmin[ls[i]], dmin[rs[i]]));
    dmax[i] = max(d[i], max(dmax[ls[i]], dmax[rs[i]]));
    maxdp[i] = max(dp[i], max(maxdp[ls[i]], maxdp[rs[i]]));
}

int compareNode(int i, int j, int dimension) {
    int v1 = dimension == 0 ? c[i] : d[i];
    int v2 = dimension == 0 ? c[j] : d[j];
    return v1 == v2 ? 0 : v1 < v2 ? -1 : 1;
}

struct Cmp {
    int dimension;

    bool operator()(int a, int b) const {
        return compareNode(a, b, dimension) < 0;
    }
};

int build(int l, int r, int dimension) {
    if (l > r) {
        return 0;
    }
    int mid = (l + r) >> 1;
    nth_element(arr + l, arr + mid, arr + r + 1, Cmp{dimension});
    int rt = arr[mid];
    ls[rt] = build(l, mid - 1, dimension ^ 1);
    rs[rt] = build(mid + 1, r, dimension ^ 1);
    maintain(rt);
    return rt;
}

bool balance(int i) {
    return ALPHA * siz[i] >= max(siz[ls[i]], siz[rs[i]]);
}

void dfs(int i) {
    if (i != 0) {
        arr[++treeSiz] = i;
        dfs(ls[i]);
        dfs(rs[i]);
    }
}

void rebuild(int version) {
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

int addKdt(int insertNode, int u, int fa, int side, int dimension) {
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

void addKdt(int version, int qx, int qy, int qv) {
    top = topFather = topSide = topDimension = 0;
    int insertNode = init(qx, qy, qv);
    rootkdt[version] = addKdt(insertNode, rootkdt[version], 0, 0, 0);
    rebuild(version);
}

int lowbit(int i) {
    return i & -i;
}

void add(int rank, int qc, int qd, int qv) {
    for (int i = rank; i <= n; i += lowbit(i)) {
        addKdt(i, qc, qd, qv);
    }
}

int queryAns;

void updateAns(int qc, int qd, int i) {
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

int query(int rank, int qc, int qd) {
    queryAns = 0;
    for (int i = rank; i > 0; i -= lowbit(i)) {
        updateAns(qc, qd, rootkdt[i]);
    }
    return queryAns;
}

void prepare() {
    sort(abcd + 1, abcd + n + 1, ABCDCmp);
    for (int i = 1; i <= n; i++) {
        bi[i].b = abcd[i].b;
        bi[i].i = i;
    }
    sort(bi + 1, bi + n + 1, BICmp);
    for (int i = 1; i <= n; i++) {
        ranking[bi[i].i] = i;
    }
    cmin[0] = dmin[0] = INF;
    cmax[0] = dmax[0] = -INF;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> abcd[i].a >> abcd[i].b >> abcd[i].c >> abcd[i].d;
    }
    prepare();
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        int cur = query(ranking[i], abcd[i].c, abcd[i].d) + 1;
        ans = max(ans, cur);
        add(ranking[i], abcd[i].c, abcd[i].d, cur);
    }
    cout << ans << "\n";
    return 0;
}
#endif