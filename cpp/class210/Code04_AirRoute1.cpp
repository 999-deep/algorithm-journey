// ============================================================
// 第 210 集【挺难】费用流：建模与最小费用最大流  ·  Code04_AirRoute1
// 题目：航空路线（洛谷 P2770）
// 题意：c 个城市从西到东排列；去程只能向东飞到最东城市，返程只能向西飞回最西城市；
//       除最西城市外每城最多访问一次。有解则先输出最多经过多少城市，再按顺序输出城市名；
//       无解输出 No Solution!
// 题目链接：https://www.luogu.com.cn/problem/P2770
// 数据：1 <= c < 100 / 1 <= f <= c * (c - 1) / 2
// 原文件  ：src/class210/Code04_AirRoute1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_AirRoute1.cpp -o Code04
// 说明    ：ACM 模式，原样提交即可；java 的 HashMap<String,Integer> 换成 unordered_map。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，写成同名 struct
struct Code04_AirRoute1 {

    static const int MAXN = 201;
    static const int MAXM = 5001;
    static const int INF = 1000000001;

    inline static int n;

    inline static string name[MAXN];
    // java 的 HashMap<String, Integer>，城市名 -> 编号
    inline static unordered_map<string, int> id;

    inline static int ans[MAXN];
    inline static int siz;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int weight[MAXM << 1];
    inline static int cost[MAXM << 1];
    inline static int cntg;

    inline static int flow[MAXN];
    inline static int pre[MAXN];

    inline static queue<int> que;
    inline static int h[MAXN];
    inline static int update[MAXN];
    inline static bool enter[MAXN];

    using Node = pair<int, int>;
    inline static priority_queue<Node, vector<Node>, greater<Node>> heap;
    inline static int dist[MAXN];
    inline static bool vis[MAXN];

    inline static int maxflow, mincost;

    static void addEdge(int u, int v, int w, int c) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        cost[cntg] = c;
        head[u] = cntg;
    }

    static bool spfa(int s) {
        for (int i = 1; i <= n; i++) {
            h[i] = INF;
            update[i] = 0;
            enter[i] = false;
        }
        h[s] = 0;
        update[s] = 1;
        enter[s] = true;
        que = queue<int>();
        que.push(s);
        while (!que.empty()) {
            int u = que.front();
            que.pop();
            enter[u] = false;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e], w = weight[e], c = cost[e];
                if (w > 0 && h[v] > h[u] + c) {
                    h[v] = h[u] + c;
                    if (!enter[v]) {
                        if (++update[v] > n) {
                            return true;
                        }
                        que.push(v);
                        enter[v] = true;
                    }
                }
            }
        }
        return false;
    }

    static void dijkstra(int s) {
        for (int i = 1; i <= n; i++) {
            dist[i] = INF;
            flow[i] = -1;
            vis[i] = false;
        }
        flow[s] = INF;
        dist[s] = 0;
        heap = decltype(heap)();
        heap.push({0, s});
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int d = cur.first;
            int u = cur.second;
            if (vis[u]) {
                continue;
            }
            vis[u] = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e], w = weight[e];
                int c = cost[e] + h[u] - h[v];
                if (w > 0 && !vis[v] && dist[v] > d + c) {
                    dist[v] = dist[u] + c;
                    flow[v] = min(w, flow[u]);
                    pre[v] = e;
                    heap.push({dist[v], v});
                }
            }
        }
    }

    static bool ssp(int s, int t) {
        bool negCycle = spfa(s);
        if (negCycle) {
            return true;
        }
        maxflow = mincost = 0;
        dijkstra(s);
        while (flow[t] != -1) {
            maxflow += flow[t];
            for (int u = t; u != s; u = to[pre[u] ^ 1]) {
                weight[pre[u]] -= flow[t];
                weight[pre[u] ^ 1] += flow[t];
                mincost += flow[t] * cost[pre[u]];
            }
            for (int i = 1; i <= n; i++) {
                if (dist[i] != INF) {
                    h[i] += dist[i];
                }
            }
            dijkstra(s);
        }
        return false;
    }

    // 流跑完之后，沿"用了的边"把两条路线抠出来：第二条逆序就是返程
    static void getRoute(int cities) {
        siz = 0;
        // 从西到东取出两条路线，第一条作为去程，第二条逆序后作为返程
        // len1 是去程的城市数，也是最东城市的下标
        int len1 = 0;
        for (int trip = 1; trip <= 2; trip++) {
            int u = 1;
            while (u != cities) {
                ans[++siz] = u;
                for (int e = head[cities + u]; e > 0; e = nxt[e]) {
                    if (cost[e] == -1 && weight[e ^ 1] > 0) {
                        weight[e ^ 1]--;
                        weight[e]++;
                        u = to[e];
                        break;
                    }
                }
            }
            // 最东城市，只添加一次
            if (trip == 1) {
                ans[++siz] = cities;
                len1 = siz;
            }
        }
        // 后一条路线逆序，得到返程
        for (int l = len1 + 1, r = siz; l < r; l++, r--) {
            swap(ans[l], ans[r]);
        }
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_AirRoute1;
    int cities, flights;
    cin >> cities >> flights;
    // 拆点：i 是城市 i 的入点，cities + i 是出点
    C::n = cities << 1;
    int s = 1;
    int t = C::n;
    C::cntg = 1;
    for (int i = 1; i <= cities; i++) {
        cin >> C::name[i];
        C::id[C::name[i]] = i;
        // 起点和终点要容纳去程、返程各一次，拆点边容量给 2
        if (i == 1 || i == cities) {
            C::addEdge(i, cities + i, 2, 0);
            C::addEdge(cities + i, i, 0, 0);
        } else {
            C::addEdge(i, cities + i, 1, 0);
            C::addEdge(cities + i, i, 0, 0);
        }
    }
    string s1, s2;
    int a, b, u, v;
    for (int i = 1; i <= flights; i++) {
        cin >> s1 >> s2;
        a = C::id[s1];
        b = C::id[s2];
        // 只保留从西向东的方向
        u = min(a, b);
        v = max(a, b);
        // 最西城市和最东城市的直达航线，去程和返程可以各用一次，所以容量为 2
        // 如果航线有一端是中间城市，受拆点边容量 1 的限制，设置成 2 也是正确的
        C::addEdge(u + cities, v, 2, -1);
        C::addEdge(v, u + cities, 0, 1);
    }
    C::ssp(s, t);
    if (C::maxflow != 2) {
        cout << "No Solution!" << '\n';
    } else {
        // 通过 1 流量时，边有 a 条，经过 a+1 座城，再通过 1 流量，边有 b 条，经过 b+1 座城
        // 代表一次往返，共用了起点和终点，所以城市总数 = (a+1) + (b+1) - 2 = -mincost
        cout << -C::mincost << '\n';
        C::getRoute(cities);
        for (int i = 1; i <= C::siz; i++) {
            cout << C::name[C::ans[i]] << '\n';
        }
    }
    return 0;
}
