// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code05_Jump1
// 题目：弹跳 · 洛谷 P5471
//   n 个点（编号 1~n，坐标 (x, y)），m 个弹跳装置，参数 p t l r d u：
//   装置在 p 号点，花 t 的时间可以跳到矩形 [l, r] × [d, u] 里的任意点。
//   从 1 号点出发，可重复起点、可重复用装置，保证能到所有点，
//   输出 1 号点分别到 2、3 ... n 号点的最短用时。
// 题目链接：https://www.luogu.com.cn/problem/P5471
// 原文件  ：src/class206/Code05_Jump1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Jump1.cpp -o Code05_1
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 弹跳，java 版翻译
// 静态 K-D 树 + 优化建图：真实点 1~n 没有出边，只挂着自己的弹跳装置；
// 虚点 n + i 代表「以 i 为根的整棵子树」，连向 i 和左右子树虚点。
// 于是「跳到某个矩形里的所有点」变成往 O(sqrt(n)) 个虚点连边，
// 再在 2n 个点上跑 Dijkstra。jumpToRectangle 边递归边收紧 dist。
struct Code05_Jump1 {

    static const int MAXN = 200001;
    static const int INF = 1 << 30;
    inline static int n, m, w, h;

    inline static int x[MAXN];
    inline static int y[MAXN];
    inline static int arr[MAXN];

    // t、l、r、d、u
    inline static int jump[MAXN][5];

    // 静态K-D树
    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int xmin[MAXN];
    inline static int xmax[MAXN];
    inline static int ymin[MAXN];
    inline static int ymax[MAXN];

    // 优化建图，链式前向星实现建图
    inline static int headg[MAXN];
    inline static int nextg[MAXN];
    inline static int tog[MAXN];
    inline static int cntg;

    // 每个真实点拥有的弹跳装置列表，链式前向星实现列表
    inline static int headj[MAXN];
    inline static int nextj[MAXN];
    inline static int toj[MAXN];
    inline static int cntj;

    // dijkstra
    inline static int dist[MAXN];
    inline static bool vis[MAXN];

    // 距离、编号
    // java 的 PriorityQueue<int[]> 按 a[0] 比较，这里用 greater 的 pair
    inline static priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;

    // 原 java 用 Math.random()，这里换成固定种子的 mt19937
    inline static mt19937 rng{206};

    static void addEdge(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static void addJump(int p, int j) {
        nextj[++cntj] = headj[p];
        toj[cntj] = j;
        headj[p] = cntj;
    }

    static void maintain(int i) {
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
        // 优化建图
        // n + rt是虚点，表示以rt为根的整棵子树
        // 虚点可以到达子树中的所有真实点
        addEdge(n + rt, rt);
        if (ls[rt] != 0) {
            addEdge(n + rt, n + ls[rt]);
        }
        if (rs[rt] != 0) {
            addEdge(n + rt, n + rs[rt]);
        }
        return rt;
    }

    // 1号点到i号点，出现了新距离d，尝试更新堆
    static void heapAdd(int d, int i) {
        if (!vis[i] && dist[i] > d) {
            dist[i] = d;
            heap.push({d, i});
        }
    }

    static void jumpToRectangle(int jl, int jr, int jd, int ju, int jdist, int i) {
        if (i == 0) {
            return;
        }
        // 从1号点到当前虚点的最短距离，已经优于jdist，可以剪枝
        if (dist[n + i] <= jdist) {
            return;
        }
        // 弹跳装置在当前区域之外，可以剪枝
        if (xmax[i] < jl || jr < xmin[i] || ymax[i] < jd || ju < ymin[i]) {
            return;
        }
        // 弹跳装置包括了当前区域，更新1号点到当前区域虚点的最短距离
        if (jl <= xmin[i] && xmax[i] <= jr && jd <= ymin[i] && ymax[i] <= ju) {
            heapAdd(jdist, n + i);
            return;
        }
        // 弹跳装置包括了当前点，更新1号点到当前点的最短距离
        if (jl <= x[i] && x[i] <= jr && jd <= y[i] && y[i] <= ju) {
            heapAdd(jdist, i);
        }
        jumpToRectangle(jl, jr, jd, ju, jdist, ls[i]);
        jumpToRectangle(jl, jr, jd, ju, jdist, rs[i]);
    }

    static void dijkstra() {
        for (int i = 1; i <= (n << 1); i++) {
            dist[i] = INF;
        }
        dist[1] = 0;
        heap.push({0, 1});
        while (!heap.empty()) {
            int d = heap.top().first;
            int i = heap.top().second;
            heap.pop();
            if (!vis[i]) {
                vis[i] = true;
                // 如果是真实点，可能有若干弹跳装置，但一定没有出边
                // 如果是虚点，一定没有弹跳装置，但肯定有出边
                if (i <= n) {
                    // 枚举弹跳装置，利用dist信息尽量剪枝，优化常数时间
                    for (int e = headj[i]; e > 0; e = nextj[e]) {
                        int j = toj[e];
                        jumpToRectangle(jump[j][1], jump[j][2], jump[j][3], jump[j][4],
                                        d + jump[j][0], root);
                    }
                } else {
                    // 区域虚点通过优化建图，去往区域内所有真实点
                    for (int e = headg[i]; e > 0; e = nextg[e]) {
                        heapAdd(d, tog[e]);
                    }
                }
            }
        }
    }

    // 原 java 的 FastReader 在这里用关同步的 cin 代替
    static void solve() {
        cin >> n >> m >> w >> h;
        for (int i = 1; i <= n; i++) {
            cin >> x[i] >> y[i];
            arr[i] = i;
        }
        for (int j = 1, p; j <= m; j++) {
            cin >> p;
            cin >> jump[j][0] >> jump[j][1] >> jump[j][2] >> jump[j][3] >> jump[j][4];
            addJump(p, j);
        }
        xmin[0] = ymin[0] = INF;
        xmax[0] = ymax[0] = -INF;
        root = build(1, n, 0);
        dijkstra();
        for (int i = 2; i <= n; i++) {
            cout << dist[i] << '\n';
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code05_Jump1::solve();
    return 0;
}
#endif