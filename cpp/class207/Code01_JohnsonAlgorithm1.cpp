// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code01_JohnsonAlgorithm1
// 题目：Johnson 全源最短路（反向索引堆版 Dijkstra）· 洛谷 P5905
//   有向图，可能有负边、重边、自环；有负环输出 -1；
//   无负环时对每个源点 i 输出 sum{ dist(i, j) * j }，不可达记 1e9，自己到自己记 0。
// 题目链接：https://www.luogu.com.cn/problem/P5905
// 原文件  ：src/class207/Code01_JohnsonAlgorithm1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_JohnsonAlgorithm1.cpp -o Code01_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_JohnsonAlgorithm1 {

    static const int MAXN = 10001;
    static const int INF = 1000000000;

    inline static int n, m;

    // 建图（链式前向星，节点编号 0..n，0 是超级源点）
    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int weight[MAXN];
    inline static int cntg;

    // spfa：求超级源点到每个点的最短路 h[]，顺便判负环
    inline static int h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];
    // 手写队列。原 Java 写死 que[5000001]，但单点入队次数上限 n+1，
    // 总入队上限 (n+1)^2，n=3000 时约 9.0e6 已越过 5e6，随机重负环会越界，
    // 所以这里按 n 动态扩容，下标写法 que[++qr] 保持不变。
    inline static vector<int> que;

    // dijkstra，反向索引堆优化（讲解 064）
    inline static int dist[MAXN];
    inline static int heap[MAXN];
    // where[v] = -1 从未进堆；-2 已经弹出；>=0 在堆上的位置
    inline static int where[MAXN];
    inline static int heapSize;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    static void swap(int i, int j) {
        int tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
        where[heap[i]] = i;
        where[heap[j]] = j;
    }

    static void heapInsert(int i) {
        while (dist[heap[i]] < dist[heap[(i - 1) / 2]]) {
            swap(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    static void heapify(int i) {
        int l = i * 2 + 1;
        while (l < heapSize) {
            int best = l + 1 < heapSize && dist[heap[l + 1]] < dist[heap[l]] ? l + 1 : l;
            best = dist[heap[best]] < dist[heap[i]] ? best : i;
            if (best == i) {
                break;
            }
            swap(best, i);
            i = best;
            l = i * 2 + 1;
        }
    }

    static bool isEmpty() {
        return heapSize == 0;
    }

    static int pop() {
        int ans = heap[0];
        swap(0, --heapSize);
        heapify(0);
        where[ans] = -2;
        return ans;
    }

    static void addOrUpdateOrIgnore(int v, int d) {
        if (where[v] == -2 || dist[v] <= d) {
            return;
        }
        if (where[v] == -1) {
            heap[heapSize] = v;
            where[v] = heapSize++;
        }
        dist[v] = d;
        heapInsert(where[v]);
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

    // dijkstra，反向索引堆优化
    static void dijkstra(int s) {
        for (int i = 1; i <= n; i++) {
            dist[i] = INF;
            where[i] = -1;
        }
        heapSize = 0;
        addOrUpdateOrIgnore(s, 0);
        while (!isEmpty()) {
            int u = pop();
            int d = dist[u];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                addOrUpdateOrIgnore(to[e], d + weight[e]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_JohnsonAlgorithm1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v, w; i <= C::m; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
    }
    // 超级源点 0 向每个点连一条 0 权边
    int virtualNode = 0;
    for (int i = 1; i <= C::n; i++) {
        C::addEdge(virtualNode, i, 0);
    }
    if (C::spfa(virtualNode)) {
        cout << "-1" << '\n';
    } else {
        // 用 h[] 把负边权重新标号成非负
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
