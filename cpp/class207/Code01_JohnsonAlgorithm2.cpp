// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code01_JohnsonAlgorithm2
// 题目：Johnson 全源最短路（普通堆版 Dijkstra）· 洛谷 P5905
// 题目链接：https://www.luogu.com.cn/problem/P5905
// 原文件  ：src/class207/Code01_JohnsonAlgorithm2.java
//   原 java 文件里整段都是被注释掉的 C++ 代码，这里整理成合法、可编译的 cpp，
//   算法与 Code01_JohnsonAlgorithm1 同源，只把反向索引堆换成 std::priority_queue。
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_JohnsonAlgorithm2.cpp -o Code01_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_JohnsonAlgorithm2 {

    static const int MAXN = 10001;
    static const int INF = 1000000000;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int weight[MAXN];
    inline static int cntg;

    inline static int h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];
    // 手写队列，按 n 动态扩容（原 Java 写死 5000001，n=3000 时理论上会越界）
    inline static vector<int> que;

    inline static int dist[MAXN];
    inline static bool vis[MAXN];

    struct HeapNode {
        int dist;
        int u;

        // 小根堆：距离小的排前面
        bool operator<(const HeapNode &other) const {
            return dist > other.dist;
        }
    };

    inline static priority_queue<HeapNode> heap;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 返回是否发现了负环
    static bool spfa(int s) {
        // 容量按 (n+1)^2 给足，保证下标永不越界
        if ((int)que.size() < (n + 1) * (n + 2)) {
            que.assign((n + 1) * (n + 2), 0);
        }
        for (int i = 1; i <= n; i++) {
            h[i] = INF;
        }
        h[s] = 0;
        update[s] = 1;
        enter[s] = true;
        int ql = 1, qr = 0;
        que[++qr] = s;
        while (ql <= qr) {
            int u = que[ql++];
            enter[u] = false;
            for (int ei = head[u], v, w; ei > 0; ei = nxt[ei]) {
                v = to[ei];
                w = weight[ei];
                if (h[v] > h[u] + w) {
                    h[v] = h[u] + w;
                    if (!enter[v]) {
                        if (++update[v] > n) {
                            return true;
                        }
                        que[++qr] = v;
                        enter[v] = true;
                    }
                }
            }
        }
        return false;
    }

    // dijkstra，普通堆优化
    static void dijkstra(int s) {
        for (int i = 1; i <= n; i++) {
            dist[i] = INF;
            vis[i] = false;
        }
        dist[s] = 0;
        heap.push({0, s});
        while (!heap.empty()) {
            HeapNode cur = heap.top();
            heap.pop();
            int d = cur.dist;
            int u = cur.u;
            if (!vis[u]) {
                vis[u] = true;
                for (int e = head[u]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    int w = weight[e];
                    if (!vis[v] && dist[v] > d + w) {
                        dist[v] = d + w;
                        heap.push({dist[v], v});
                    }
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_JohnsonAlgorithm2;
    cin >> C::n >> C::m;
    for (int i = 1, u, v, w; i <= C::m; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
    }
    int virtualNode = 0;
    for (int i = 1; i <= C::n; i++) {
        C::addEdge(virtualNode, i, 0);
    }
    if (C::spfa(virtualNode)) {
        cout << "-1" << '\n';
    } else {
        for (int u = 1; u <= C::n; u++) {
            for (int e = C::head[u]; e > 0; e = C::nxt[e]) {
                int v = C::to[e];
                C::weight[e] += C::h[u] - C::h[v];
            }
        }
        for (int i = 1; i <= C::n; i++) {
            C::dijkstra(i);
            long long ans = 0;
            for (int j = 1; j <= C::n; j++) {
                if (C::dist[j] == C::INF) {
                    ans += 1LL * j * C::INF;
                } else {
                    ans += 1LL * j * (C::dist[j] - C::h[i] + C::h[j]);
                }
            }
            cout << ans << '\n';
        }
    }
    return 0;
}
#endif
