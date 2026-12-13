// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code01_DijkstraLuogu
// 题目：单源最短路径（标准版）· 洛谷 P4779
//   给定 n 个点、m 条有向边（边权非负）和源点 s，输出 s 到每个点的最短路，
//   不可达输出 2147483647。
// 题目链接：https://www.luogu.com.cn/problem/P4779
// 原文件  ：src/class064/Code01_DijkstraLuogu.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DijkstraLuogu.cpp -o Code01
// 说明    ：ACM 模式，静态空间实现：链式前向星 + 反向索引堆，
//           提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Dijkstra算法模版（洛谷）
// 静态空间实现 : 链式前向星 + 反向索引堆
// 测试链接 : https://www.luogu.com.cn/problem/P4779
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code01_DijkstraLuogu {

    static const int MAXN = 100001;

    static const int MAXM = 200001;

    // 链式前向星
    inline static int head[MAXN];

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

    inline static int n, m, s;

    static void build() {
        cnt = 1;
        heapSize = 0;
        // 原 Java: Arrays.fill(head, 1, n + 1, 0)，只清 1..n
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

    static void addOrUpdateOrIgnore(int v, int w) {
        if (where[v] == -1) {
            heap[heapSize] = v;
            where[v] = heapSize++;
            distance[v] = w;
            heapInsert(where[v]);
        } else if (where[v] >= 0) {
            distance[v] = min(distance[v], w);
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

    static void dijkstra() {
        addOrUpdateOrIgnore(s, 0);
        while (!isEmpty()) {
            int v = pop();
            for (int ei = head[v]; ei > 0; ei = next[ei]) {
                addOrUpdateOrIgnore(to[ei], distance[v] + weight[ei]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer + while (nextToken != TT_EOF) 支持多组数据，
    // 这里用关同步的 cin，while (cin >> n) 等价
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_DijkstraLuogu;
    while (cin >> C::n) {
        cin >> C::m >> C::s;
        C::build();
        for (int i = 0, u, v, w; i < C::m; i++) {
            cin >> u >> v >> w;
            C::addEdge(u, v, w);
        }
        C::dijkstra();
        cout << C::distance[1];
        for (int i = 2; i <= C::n; i++) {
            cout << ' ' << C::distance[i];
        }
        cout << '\n';
    }
    return 0;
}
#endif