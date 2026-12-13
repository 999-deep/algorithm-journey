// 归程，对应 Code04_Journey1.java（Java 版转写）
// 一共有 n 个点，m 条无向边，原图连通，每条边有长度 l 和海拔 a
// 查询 x y : 起初走过海拔 > y 的边免费（可以开车），车不能走海拔 <= y 的边；
//            可以在任意节点下车，之后步行经过的每条边长度都算进步行长度；
//            从 x 到 1 号点，最小步行长度
// 1 <= n <= 2 * 10^5，1 <= m、q <= 4 * 10^5，强制在线
// 测试链接 : https://www.luogu.com.cn/problem/P4768
//
// 转写说明：
//   1. 保留 Java 版二维 edge 数组（u、v、l、a）和 qsort，按海拔 a 降序建重构树；
//   2. 保留「dijkstra 求 1 到各点的最短路 → 重构树上子树取 min」的两段式；
//      Java 的 PriorityQueue<int[]> 换成 std::priority_queue<std::pair<int,int>>（存 (dist, node)）；
//   3. 保留 Java 版的迭代版 find 和「递归 dfs1 作对照 + main 用迭代 dfs2」；
//   4. 距离用 int 是安全的：题面 l <= 1e4，最短路至多 (n-1) * 1e4 ≈ 2e9 < INF = 2000000001；
//   5. Java 的 FastIO 换成 cin/cout；新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

namespace c164_04a {

constexpr int MAXN = 200001;
constexpr int MAXK = 400001;
constexpr int MAXM = 400001;
constexpr int MAXP = 20;
constexpr int INF = 2000000001;

int t, n, m, q, k, s;

// u、v、l、a
int edge[MAXM][4];

// 原图
int headg[MAXN];
int nextg[MAXM << 1];
int tog[MAXM << 1];
int weightg[MAXM << 1];
int cntg = 0;

// dijkstra
int dist[MAXN];
bool visit[MAXN];

// 并查集
int father[MAXK];
int stackc[MAXK];

// Kruskal 重构树
int headk[MAXK];
int nextk[MAXK];
int tok[MAXK];
int cntk = 0;
int nodeKey[MAXK];
int cntu = 0;

// 树上 dfs，Kruskal 重构树的节点，子树中所有点走到 1 号节点的最小距离
int mindist[MAXK];
int stjump[MAXK][MAXP];

// 迭代版 dfs 的手写栈
int ufe[MAXK][3];
int stacksize, u, f, e;

void addEdgeG(int u, int v, int w) {
    nextg[++cntg] = headg[u];
    tog[cntg] = v;
    weightg[cntg] = w;
    headg[u] = cntg;
}

void clear() {
    cntg = 0;
    cntk = 0;
    std::fill(headg + 1, headg + n + 1, 0);
    std::fill(headk + 1, headk + 2 * n + 1, 0);
    // 让 solve() 可以被连续调用（对拍要用），评测时只跑一次，多清一遍无害
    std::fill(dist + 1, dist + n + 1, 0);
    std::fill(visit + 1, visit + n + 1, false);
    std::fill(nodeKey, nodeKey + 2 * n, 0);
    std::fill(mindist, mindist + 2 * n, 0);
    for (int i = 0; i < 2 * n; i++) {
        std::fill(stjump[i], stjump[i] + MAXP, 0);
    }
}

void dijkstra() {
    for (int i = 1; i <= m; i++) {
        addEdgeG(edge[i][0], edge[i][1], edge[i][2]);
        addEdgeG(edge[i][1], edge[i][0], edge[i][2]);
    }
    std::fill(dist + 1, dist + n + 1, INF);
    std::fill(visit + 1, visit + n + 1, false);
    dist[1] = 0;
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                        std::greater<std::pair<int, int>>>
        heap;
    heap.push({0, 1});
    while (!heap.empty()) {
        int v = heap.top().first;
        int x = heap.top().second;
        heap.pop();
        if (!visit[x]) {
            visit[x] = true;
            for (int ee = headg[x], y, w; ee > 0; ee = nextg[ee]) {
                y = tog[ee];
                w = weightg[ee];
                if (!visit[y] && dist[y] > v + w) {
                    dist[y] = v + w;
                    heap.push({dist[y], y});
                }
            }
        }
    }
}

void addEdgeK(int u, int v) {
    nextk[++cntk] = headk[u];
    tok[cntk] = v;
    headk[u] = cntk;
}

// 并查集的 find 方法，原 Java 注释：需要改成迭代版不然会爆栈
int find(int i) {
    int size = 0;
    while (i != father[i]) {
        stackc[size++] = i;
        i = father[i];
    }
    while (size > 0) {
        father[stackc[--size]] = i;
    }
    return i;
}

// 按海拔 a 降序
int cmpEdgeA(const void *a, const void *b) {
    const int *x = static_cast<const int *>(a);
    const int *y = static_cast<const int *>(b);
    return (x[3] < y[3]) - (x[3] > y[3]);
}

void kruskalRebuild() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
    }
    std::qsort(edge + 1, static_cast<size_t>(m), sizeof(edge[0]), cmpEdgeA);
    cntu = n;
    for (int i = 1, fx, fy; i <= m; i++) {
        fx = find(edge[i][0]);
        fy = find(edge[i][1]);
        if (fx != fy) {
            father[fx] = father[fy] = ++cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i][3];
            addEdgeK(cntu, fx);
            addEdgeK(cntu, fy);
        }
    }
}

// dfs1 是递归函数，原 Java 注释说需要改成迭代版；这里递归版留着作对照
void dfs1(int cu, int fa) {
    stjump[cu][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[cu][p] = stjump[stjump[cu][p - 1]][p - 1];
    }
    for (int ee = headk[cu]; ee > 0; ee = nextk[ee]) {
        dfs1(tok[ee], cu);
    }
    if (cu <= n) {
        mindist[cu] = dist[cu];
    } else {
        mindist[cu] = INF;
    }
    for (int ee = headk[cu]; ee > 0; ee = nextk[ee]) {
        mindist[cu] = std::min(mindist[cu], mindist[tok[ee]]);
    }
}

void push(int cu, int cf, int ce) {
    ufe[stacksize][0] = cu;
    ufe[stacksize][1] = cf;
    ufe[stacksize][2] = ce;
    stacksize++;
}

void pop() {
    --stacksize;
    u = ufe[stacksize][0];
    f = ufe[stacksize][1];
    e = ufe[stacksize][2];
}

// dfs2 是 dfs1 的迭代版
void dfs2(int cur, int fa) {
    stacksize = 0;
    push(cur, fa, -1);
    while (stacksize > 0) {
        pop();
        if (e == -1) {
            stjump[u][0] = f;
            for (int p = 1; p < MAXP; p++) {
                stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
            }
            e = headk[u];
        } else {
            e = nextk[e];
        }
        if (e != 0) {
            push(u, f, e);
            push(tok[e], u, -1);
        } else {
            if (u <= n) {
                mindist[u] = dist[u];
            } else {
                mindist[u] = INF;
            }
            for (int ei = headk[u]; ei > 0; ei = nextk[ei]) {
                mindist[u] = std::min(mindist[u], mindist[tok[ei]]);
            }
        }
    }
}

// 水位线 line：能开车走通的点集就是「往上爬到点权还 > line 的最高层」那棵子树
int query(int node, int line) {
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[node][p] > 0 && nodeKey[stjump[node][p]] > line) {
            node = stjump[node][p];
        }
    }
    return mindist[node];
}

void solve() {
    std::cin >> t;
    for (int test = 1; test <= t; test++) {
        std::cin >> n >> m;
        clear();
        for (int i = 1; i <= m; i++) {
            std::cin >> edge[i][0] >> edge[i][1] >> edge[i][2] >> edge[i][3];
        }
        dijkstra();
        kruskalRebuild();
        dfs2(cntu, 0);
        std::cin >> q >> k >> s;
        for (int i = 1, x, y, lastAns = 0; i <= q; i++) {
            std::cin >> x >> y;
            x = (x + k * lastAns - 1) % n + 1;
            y = (y + k * lastAns) % (s + 1);
            lastAns = query(x, y);
            std::cout << lastAns << "\n";
        }
    }
}

}  // namespace c164_04a

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_04a::solve();
    return 0;
}
#endif