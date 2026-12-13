// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code08_CactusPathFlip1
// 题目：仙人掌路径翻转 · UOJ #158
//   仙人掌，1 号点是根，每个简单环的边数都是奇数（所以到根的最短路、最长路唯一）。
//   点初始全黑，q 个操作：
//     1 x：x 到根的最短路上所有点颜色翻转
//     2 x：x 到根的最长路上所有点颜色翻转
//     3 x：查以 x 为头的子仙人掌里黑点个数
//   1 <= n、m、q <= 5*10^4。
// 题目链接：https://uoj.ac/problem/158
// 原文件  ：src/class200/Code08_CactusPathFlip1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_CactusPathFlip1.cpp -o Code08_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           圆方树按「环顶->重儿子」定序，把点分三类，三棵线段树同时维护。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code08_CactusPathFlip1 {

    static const int MAXN = 100001;

    inline static int n, m, q, cntn;

    // 原图
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    inline static int cnt1;

    // 圆方树
    inline static int head2[MAXN];
    inline static int next2[MAXN];
    inline static int to2[MAXN];
    inline static int cnt2;

    // tarjan 算法
    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int stasiz;

    // 树链剖分
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];

    // 仙人掌中，一个节点可能是多个环的环顶，但不做环顶的话最多参与一个环
    // belongCycle[x] : 节点 x 归属的环，x 不是环顶节点
    inline static int belongCycle[MAXN];
    // 环顶节点，只对方点有意义
    inline static int cycleRoot[MAXN];

    // 圆点在环中的位置
    inline static int pos[MAXN];
    // 环的边数
    inline static int cycleSum[MAXN];

    // 除了环顶和重儿子之外，环中圆点的 dfn 编号范围，只对方点有意义
    inline static int cyclel[MAXN];
    inline static int cycler[MAXN];

    // 子树上所有后代节点的 dfn 编号范围，只对圆点有意义
    inline static int treel[MAXN];
    inline static int treer[MAXN];

    // dfnType[x] = 0：dfn 序号为 x 的节点是方点
    // dfnType[x] = 1：圆点，位于环顶到环中重儿子的短路径侧
    // dfnType[x] = 2：圆点，位于环顶到环中重儿子的长路径侧
    // dfnType[x] = 3：圆点，必经点（重儿子 / 只做环顶 / 不参与任何环）
    inline static int dfnType[MAXN];

    // 短路径线段树
    inline static int all1[MAXN << 2];
    inline static int black1[MAXN << 2];
    inline static bool lazy1[MAXN << 2];

    // 长路径线段树
    inline static int all2[MAXN << 2];
    inline static int black2[MAXN << 2];
    inline static bool lazy2[MAXN << 2];

    // 必经点线段树
    inline static int all3[MAXN << 2];
    inline static int black3[MAXN << 2];
    inline static bool lazy3[MAXN << 2];

    static void addEdge1(int u, int v) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        head2[u] = cnt2;
    }

    static void cycleLink(int u, int v) {
        cntn++;
        cycleRoot[cntn] = u;
        addEdge2(u, cntn);
        int tmp = stasiz;
        int pop;
        int cnt = 0;
        do {
            pop = sta[tmp--];
            cnt++;
        } while (pop != v);
        cycleSum[cntn] = cnt + 1;
        do {
            pop = sta[stasiz--];
            belongCycle[pop] = cntn;
            pos[pop] = cnt--;
            addEdge2(cntn, pop);
        } while (pop != v);
    }

    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++stasiz] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to1[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                if (low[v] < dfn[u]) {
                    low[u] = min(low[u], low[v]);
                } else if (low[v] > dfn[u]) {
                    stasiz--;
                    addEdge2(u, v);
                } else {
                    cycleLink(u, v);
                }
            } else if (dfn[v] < dfn[u]) {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    static void dfs1(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != f) {
                dfs1(v, u);
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    // 方点 u：把环上除了重儿子之外的圆点先排好序（短路径侧 / 长路径侧）
    static void cycleDfn(int u) {
        int h = son[u];
        bool near = pos[h] * 2 < cycleSum[u];
        cyclel[u] = cntd + 1;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa[u] && v != h) {
                dfn[v] = ++cntd;
                if ((near && pos[v] < pos[h]) || (!near && pos[v] > pos[h])) {
                    dfnType[cntd] = 1;
                } else {
                    dfnType[cntd] = 2;
                }
            }
        }
        cycler[u] = cntd;
        dfn[h] = ++cntd;
    }

    static void dfs2(int u, int t) {
        top[u] = t;
        if (dfn[u] == 0) {
            dfn[u] = ++cntd;
        }
        if (u > n) {
            cycleDfn(u);
        }
        if (u <= n) {
            treel[u] = cntd + 1;
        }
        if (son[u] != 0) {
            dfs2(son[u], t);
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
        if (u <= n) {
            treer[u] = cntd;
        }
    }

    static void up(int i) {
        all1[i] = all1[i << 1] + all1[i << 1 | 1];
        all2[i] = all2[i << 1] + all2[i << 1 | 1];
        all3[i] = all3[i << 1] + all3[i << 1 | 1];
        black1[i] = black1[i << 1] + black1[i << 1 | 1];
        black2[i] = black2[i << 1] + black2[i << 1 | 1];
        black3[i] = black3[i << 1] + black3[i << 1 | 1];
    }

    static void reverse1(int i) {
        black1[i] = all1[i] - black1[i];
        lazy1[i] = !lazy1[i];
    }

    static void reverse2(int i) {
        black2[i] = all2[i] - black2[i];
        lazy2[i] = !lazy2[i];
    }

    static void reverse3(int i) {
        black3[i] = all3[i] - black3[i];
        lazy3[i] = !lazy3[i];
    }

    static void down(int i) {
        if (lazy1[i]) {
            reverse1(i << 1);
            reverse1(i << 1 | 1);
            lazy1[i] = false;
        }
        if (lazy2[i]) {
            reverse2(i << 1);
            reverse2(i << 1 | 1);
            lazy2[i] = false;
        }
        if (lazy3[i]) {
            reverse3(i << 1);
            reverse3(i << 1 | 1);
            lazy3[i] = false;
        }
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            if (dfnType[l] == 1) {
                all1[i] = black1[i] = 1;
            }
            if (dfnType[l] == 2) {
                all2[i] = black2[i] = 1;
            }
            if (dfnType[l] == 3) {
                all3[i] = black3[i] = 1;
            }
        } else {
            int mid = (l + r) >> 1;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            up(i);
        }
    }

    // jobt : 1 只翻短路径树，2 只翻长路径树，3 三棵树都翻（必经点）
    static void reverse(int jobl, int jobr, int jobt, int l, int r, int i) {
        if (jobl > jobr) {
            return;
        }
        if (jobl <= l && r <= jobr) {
            if (jobt == 1 || jobt == 3) {
                reverse1(i);
            }
            if (jobt == 2 || jobt == 3) {
                reverse2(i);
            }
            reverse3(i);
            return;
        }
        down(i);
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            reverse(jobl, jobr, jobt, l, mid, i << 1);
        }
        if (mid < jobr) {
            reverse(jobl, jobr, jobt, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }

    static int query(int jobl, int jobr, int l, int r, int i) {
        if (jobl > jobr) {
            return 0;
        }
        if (jobl <= l && r <= jobr) {
            return black1[i] + black2[i] + black3[i];
        }
        down(i);
        int mid = (l + r) >> 1;
        int ans = 0;
        if (jobl <= mid) {
            ans += query(jobl, jobr, l, mid, i << 1);
        }
        if (mid < jobr) {
            ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
        }
        return ans;
    }

    // 在方点 u 上，把「环顶 u 到环上 x 这一段」翻转（按短/长路径选边）
    static void flipCycle(int u, int x, int op) {
        int h = son[u];
        bool near = pos[x] * 2 < cycleSum[u];
        if ((near && op == 1) || (!near && op == 2)) {
            reverse(cyclel[u], dfn[x], 3, 1, cntn, 1);
            if (pos[h] < pos[x]) {
                reverse(dfn[h], dfn[h], 3, 1, cntn, 1);
            }
        } else {
            reverse(dfn[x], cycler[u], 3, 1, cntn, 1);
            if (pos[h] > pos[x]) {
                reverse(dfn[h], dfn[h], 3, 1, cntn, 1);
            }
        }
    }

    // x 到根翻色：沿重链跳，遇到环就交给 flipCycle
    static void flip(int x, int op) {
        while (x != 0) {
            int xtop = top[x];
            if (xtop > n || belongCycle[xtop] == 0) {
                reverse(dfn[xtop], dfn[x], op, 1, cntn, 1);
                x = fa[xtop];
            } else {
                if (x != xtop) {
                    reverse(dfn[son[xtop]], dfn[x], op, 1, cntn, 1);
                    x = xtop;
                }
                flipCycle(belongCycle[x], x, op);
                x = cycleRoot[belongCycle[x]];
            }
        }
    }

    static void prepare() {
        tarjan(1, 0);
        cntd = 0;
        for (int i = 1; i <= n; i++) {
            dfn[i] = 0;
        }
        dfs1(1, 0);
        dfs2(1, 1);
        // 圆点里没被标成 1、2 的，都是 3 类（必经点）
        for (int i = 1; i <= n; i++) {
            if (dfnType[dfn[i]] == 0) {
                dfnType[dfn[i]] = 3;
            }
        }
        build(1, cntn, 1);
    }

    static void solve() {
        cin >> n >> m >> q;
        cntn = n;
        cnt1 = 1;
        for (int i = 1, u, v; i <= m; i++) {
            cin >> u >> v;
            addEdge1(u, v);
            addEdge1(v, u);
        }
        prepare();
        for (int i = 1, op, x; i <= q; i++) {
            cin >> op >> x;
            if (op == 1 || op == 2) {
                flip(x, op);
            } else {
                // 自己 + 子树里的后代，全部黑点数
                int ans = query(dfn[x], dfn[x], 1, cntn, 1);
                ans += query(treel[x], treer[x], 1, cntn, 1);
                cout << ans << '\n';
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code08_CactusPathFlip1::solve();
    return 0;
}