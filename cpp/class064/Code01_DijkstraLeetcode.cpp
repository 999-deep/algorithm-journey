// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code01_DijkstraLeetcode
// 题目：网络延迟时间（LeetCode 743）
//   有 n 个网络节点，标记为 1 到 n；times[i] = (ui, vi, wi) 表示从 ui 到 vi
//   传递信号的时间是 wi（有向边）。现在从某个节点 s 发出一个信号，
//   需要多久才能使所有节点都收到信号；不能使所有节点收到信号返回 -1。
// 题目链接：https://leetcode.cn/problems/network-delay-time
// 原文件  ：src/class064/Code01_DijkstraLeetcode.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DijkstraLeetcode.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把想交的那个版本改名为 networkDelayTime。
//           两个版本（动态建图+普通堆 / 链式前向星+反向索引堆）都保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Dijkstra算法模版（Leetcode）
// 网络延迟时间
// 有 n 个网络节点，标记为 1 到 n
// 给你一个列表 times，表示信号经过 有向 边的传递时间
// times[i] = (ui, vi, wi)，表示从ui到vi传递信号的时间是wi
// 现在，从某个节点 s 发出一个信号
// 需要多久才能使所有节点都收到信号
// 如果不能使所有节点收到信号，返回 -1
// 测试链接 : https://leetcode.cn/problems/network-delay-time

// 保留原 Java 类名
struct Code01_DijkstraLeetcode {

    // 小根堆比较器：原 Java 是 (a, b) -> a[1] - b[1]，只比"源点到当前点距离"
    // 0 : 当前节点
    // 1 : 源点到当前点距离
    struct Cmp {
        bool operator()(const array<int, 2>& a, const array<int, 2>& b) const {
            return a[1] > b[1];
        }
    };

    // 动态建图+普通堆的实现
    static int networkDelayTime1(vector<vector<int>>& times, int n, int s) {
        vector<vector<array<int, 2>>> graph(n + 1);
        for (auto& edge : times) {
            graph[edge[0]].push_back({ edge[1], edge[2] });
        }
        vector<int> distance(n + 1, INT_MAX);
        distance[s] = 0;
        vector<bool> visited(n + 1, false);
        // 0 : 当前节点
        // 1 : 源点到当前点距离
        priority_queue<array<int, 2>, vector<array<int, 2>>, Cmp> heap;
        heap.push({ s, 0 });
        while (!heap.empty()) {
            int u = heap.top()[0];
            heap.pop();
            if (visited[u]) {
                continue;
            }
            visited[u] = true;
            for (auto& edge : graph[u]) {
                int v = edge[0];
                int w = edge[1];
                if (!visited[v] && distance[u] + w < distance[v]) {
                    distance[v] = distance[u] + w;
                    heap.push({ v, distance[u] + w });
                }
            }
        }
        int ans = INT_MIN;
        for (int i = 1; i <= n; i++) {
            if (distance[i] == INT_MAX) {
                return -1;
            }
            ans = max(ans, distance[i]);
        }
        return ans;
    }

    // 链式前向星+反向索引堆的实现
    static int networkDelayTime2(vector<vector<int>>& times, int n, int s) {
        build(n);
        for (auto& edge : times) {
            addEdge(edge[0], edge[1], edge[2]);
        }
        addOrUpdateOrIgnore(s, 0);
        while (!isEmpty()) {
            int u = pop();
            for (int ei = head[u]; ei > 0; ei = next[ei]) {
                addOrUpdateOrIgnore(to[ei], distance[u] + weight[ei]);
            }
        }
        int ans = INT_MIN;
        for (int i = 1; i <= n; i++) {
            if (distance[i] == INT_MAX) {
                return -1;
            }
            ans = max(ans, distance[i]);
        }
        return ans;
    }

    static const int MAXN = 101;

    static const int MAXM = 6001;

    // 链式前向星
    inline static int head[MAXN];

    // 注意：next 在 Java 里是数组名，C++ 里成员 next 会遮蔽 std::next，
    // 类作用域内的 next[ei] 一律指这个数组，不会歧义
    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int weight[MAXM];

    inline static int cnt;

    // 反向索引堆
    inline static int heap[MAXN];

    // where[v] = -1，表示v这个节点，从来没有进入过堆
    // where[v] = -2，表示v这个节点，已经弹出过了
    // where[v] = i(>=0)，表示v这个节点，在堆上的i位置
    inline static int where[MAXN];

    inline static int heapSize;

    inline static int distance[MAXN];

    static void build(int n) {
        cnt = 1;
        heapSize = 0;
        // 原 Java: Arrays.fill(head, 1, n + 1, 0)，只清 1..n，这里照抄
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
            where[i] = -1;
            distance[i] = INT_MAX;
        }
    }

    // 链式前向星建图
    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void addOrUpdateOrIgnore(int v, int c) {
        if (where[v] == -1) {
            heap[heapSize] = v;
            where[v] = heapSize++;
            distance[v] = c;
            heapInsert(where[v]);
        } else if (where[v] >= 0) {
            distance[v] = min(distance[v], c);
            heapInsert(where[v]);
        }
    }

    static void heapInsert(int i) {
        while (distance[heap[i]] < distance[heap[(i - 1) / 2]]) {
            swap(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    static int pop() {
        int ans = heap[0];
        swap(0, --heapSize);
        heapify(0);
        where[ans] = -2;
        return ans;
    }

    static void heapify(int i) {
        int l = i * 2 + 1;
        while (l < heapSize) {
            int best = l + 1 < heapSize && distance[heap[l + 1]] < distance[heap[l]] ? l + 1 : l;
            best = distance[heap[best]] < distance[heap[i]] ? best : i;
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

    static void swap(int i, int j) {
        int tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
        where[heap[i]] = i;
        where[heap[j]] = j;
    }

};

#ifndef NO_MAIN
// 本地自测（LeetCode 没有 main）：n m s，然后 m 行 u v w
int main() {
    int n, m, s;
    if (!(cin >> n >> m >> s)) return 0;
    vector<vector<int>> times(m, vector<int>(3));
    for (int i = 0; i < m; i++) {
        cin >> times[i][0] >> times[i][1] >> times[i][2];
    }
    cout << "networkDelayTime1 = " << Code01_DijkstraLeetcode::networkDelayTime1(times, n, s) << '\n';
    cout << "networkDelayTime2 = " << Code01_DijkstraLeetcode::networkDelayTime2(times, n, s) << '\n';
    return 0;
}
#endif