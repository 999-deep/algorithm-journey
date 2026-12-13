// 归程 —— Code04_Journey2.java 里被注释掉的 C++ 段放开、按规范整理
// n 个点、m 条无向边，每条边有长度 l 和海拔 a；查询 (x, y)：
// 先只走海拔 > y 的边（开车，免费）到某个点下车，再全程步行到 1 号点，求最小步行长度
// 1 <= n <= 2 * 10^5，1 <= m、q <= 4 * 10^5，强制在线
// 测试链接 : https://www.luogu.com.cn/problem/P4768
//
// 与 1.cpp 的差别：这里是 struct Edge + HeapNode + 自定义比较器的优先队列（原 C++ 的写法），
// dfs 是递归版。距离用 int 安全：l <= 1e4，最短路 <= (n-1)*1e4 ≈ 2e9 < INF。
// 新增 initAll() 便于反复调用 solve()。

#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

namespace c164_04b {

struct Edge {
    int u, v, l, a;
};

bool EdgeCmp(Edge x, Edge y) {
    return x.a > y.a;  // 海拔高的边，排序排在数组前面
}

struct HeapNode {
    int cur, dis;
};

struct HeapNodeCmp {
    bool operator()(const HeapNode &x, const HeapNode &y) const {
        return x.dis > y.dis;  // 谁距离大，谁在堆下方，C++ 的设定，其实是距离的小根堆
    }
};

constexpr int MAXN = 200001;
constexpr int MAXK = 400001;
constexpr int MAXM = 400001;
constexpr int MAXP = 20;
constexpr int INF = 2000000001;

int t, n, m, q, k, s;
Edge edge[MAXM];

int headg[MAXN];
int nextg[MAXM << 1];
int tog[MAXM << 1];
int weightg[MAXM << 1];
int cntg = 0;

int dist[MAXN];
bool visit[MAXN];
std::priority_queue<HeapNode, std::vector<HeapNode>, HeapNodeCmp> heap;

int father[MAXK];

int headk[MAXK];
int nextk[MAXK];
int tok[MAXK];
int cntk = 0;
int nodeKey[MAXK];
int cntu = 0;

int mindist[MAXK];
int stjump[MAXK][MAXP];

void clear() {
    cntg = 0;
    cntk = 0;
    for (int i = 1; i <= n; i++) {
        headg[i] = 0;
        dist[i] = 0;
        visit[i] = false;
    }
    for (int i = 1; i <= 2 * n; i++) {
        headk[i] = 0;
        nodeKey[i] = 0;
        mindist[i] = 0;
        std::fill(stjump[i], stjump[i] + MAXP, 0);
    }
}

void addEdgeG(int u, int v, int w) {
    nextg[++cntg] = headg[u];
    tog[cntg] = v;
    weightg[cntg] = w;
    headg[u] = cntg;
}

void dijkstra() {
    for (int i = 1; i <= m; i++) {
        addEdgeG(edge[i].u, edge[i].v, edge[i].l);
        addEdgeG(edge[i].v, edge[i].u, edge[i].l);
    }
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        visit[i] = false;
    }
    dist[1] = 0;
    heap.push({1, 0});
    while (!heap.empty()) {
        HeapNode node = heap.top();
        heap.pop();
        int x = node.cur;
        int v = node.dis;
        if (!visit[x]) {
            visit[x] = true;
            for (int e = headg[x], y, w; e > 0; e = nextg[e]) {
                y = tog[e];
                w = weightg[e];
                if (!visit[y] && dist[y] > v + w) {
                    dist[y] = v + w;
                    heap.push({y, dist[y]});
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

int find(int i) {
    if (father[i] != i) {
        father[i] = find(father[i]);
    }
    return father[i];
}

void kruskalRebuild() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
    }
    std::sort(edge + 1, edge + m + 1, EdgeCmp);
    cntu = n;
    for (int i = 1; i <= m; i++) {
        int fx = find(edge[i].u);
        int fy = find(edge[i].v);
        if (fx != fy) {
            cntu++;
            father[fx] = cntu;
            father[fy] = cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i].a;
            addEdgeK(cntu, fx);
            addEdgeK(cntu, fy);
        }
    }
}

void dfs(int u, int fa) {
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = headk[u]; e > 0; e = nextk[e]) {
        dfs(tok[e], u);
    }
    if (u <= n) {
        mindist[u] = dist[u];
    } else {
        mindist[u] = INF;
    }
    for (int e = headk[u]; e > 0; e = nextk[e]) {
        mindist[u] = std::min(mindist[u], mindist[tok[e]]);
    }
}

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
            std::cin >> edge[i].u >> edge[i].v >> edge[i].l >> edge[i].a;
        }
        dijkstra();
        kruskalRebuild();
        dfs(cntu, 0);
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

}  // namespace c164_04b

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    c164_04b::solve();
    return 0;
}
#endif