// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code06_FlightPath2
// 题目：飞行路线（洛谷 P4568）· 自己手撸的堆
//   n 个城市 0..n-1，m 条双向航线带价格；可以免费在最多 k 种航线上搭乘，
//   求从 s 到 t 的最少花费。
// 题目链接：https://www.luogu.com.cn/problem/P4568
// 原文件  ：src/class064/Code06_FlightPath2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_FlightPath2.cpp -o Code06
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
//           与 Code06_FlightPath1 同一套逻辑，只把"语言提供的堆"换成手写静态堆。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 飞行路线（自己手撸的堆）
// Alice和Bob现在要乘飞机旅行，他们选择了一家相对便宜的航空公司
// 该航空公司一共在n个城市设有业务，设这些城市分别标记为0 ~ n−1
// 一共有m种航线，每种航线连接两个城市，并且航线有一定的价格
// Alice 和 Bob 现在要从一个城市沿着航线到达另一个城市，途中可以进行转机
// 航空公司对他们这次旅行也推出优惠，他们可以免费在最多k种航线上搭乘飞机
// 那么 Alice 和 Bob 这次出行最少花费多少
// 测试链接 : https://www.luogu.com.cn/problem/P4568
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code06_FlightPath2 {

    static const int MAXN = 10001;

    static const int MAXM = 100001;

    static const int MAXK = 11;

    // 链式前向星建图需要
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int weight[MAXM];

    inline static int cnt;

    // Dijkstra需要
    inline static int distance[MAXN][MAXK];

    inline static bool visited[MAXN][MAXK];

    // 自己写的普通堆，静态结构，推荐
    // 注意是自己写的普通堆，不是反向索引堆
    // 因为(点编号，使用免费路线的次数)，两个参数的组合才是图中的点
    // 两个参数的组合对应一个点(一个堆的下标)，所以反向索引堆不好写
    // 其实也能实现，二维点变成一维下标即可
    // 但是会造成很多困惑，索性算了，就手写普通堆吧
    inline static int heap[MAXM * MAXK][3];

    inline static int heapSize;

    inline static int n, m, k, s, t;

    static void build() {
        cnt = 1;
        heapSize = 0;
        for (int i = 0; i < n; i++) {
            head[i] = 0;
            for (int j = 0; j <= k; j++) {
                distance[i][j] = INT_MAX;
                visited[i][j] = false;
            }
        }
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void push(int u, int t, int c) {
        heap[heapSize][0] = u;
        heap[heapSize][1] = t;
        heap[heapSize][2] = c;
        int i = heapSize++;
        while (heap[i][2] < heap[(i - 1) / 2][2]) {
            swap(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    inline static int u, use, cost;

    static void pop() {
        u = heap[0][0];
        use = heap[0][1];
        cost = heap[0][2];
        swap(0, --heapSize);
        heapify(0);
    }

    static void heapify(int i) {
        int l = i * 2 + 1;
        while (l < heapSize) {
            int best = l + 1 < heapSize && heap[l + 1][2] < heap[l][2] ? l + 1 : l;
            best = heap[best][2] < heap[i][2] ? best : i;
            if (best == i) {
                break;
            }
            swap(best, i);
            i = best;
            l = i * 2 + 1;
        }
    }

    static void swap(int i, int j) {
        // 原 Java 是 int[] tmp = heap[i]; 这里同样先整体拷出来再写回
        int tmp0 = heap[i][0], tmp1 = heap[i][1], tmp2 = heap[i][2];
        heap[i][0] = heap[j][0];
        heap[i][1] = heap[j][1];
        heap[i][2] = heap[j][2];
        heap[j][0] = tmp0;
        heap[j][1] = tmp1;
        heap[j][2] = tmp2;
    }

    static int dijkstra() {
        distance[s][0] = 0;
        push(s, 0, 0);
        while (heapSize > 0) {
            pop();
            if (visited[u][use]) {
                continue;
            }
            visited[u][use] = true;
            if (u == t) {
                // 常见剪枝
                // 发现终点直接返回
                // 不用等都结束
                return cost;
            }
            for (int ei = head[u], v, w; ei > 0; ei = next[ei]) {
                v = to[ei];
                w = weight[ei];
                if (use < k && distance[v][use + 1] > distance[u][use]) {
                    // 使用免费
                    distance[v][use + 1] = distance[u][use];
                    push(v, use + 1, distance[v][use + 1]);
                }
                if (distance[v][use] > distance[u][use] + w) {
                    // 不用免费
                    distance[v][use] = distance[u][use] + w;
                    push(v, use, distance[v][use]);
                }
            }
        }
        return -1;
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer + while (nextToken != TT_EOF) 支持多组数据
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_FlightPath2;
    while (cin >> C::n) {
        cin >> C::m >> C::k >> C::s >> C::t;
        C::build();
        for (int i = 0, a, b, c; i < C::m; i++) {
            cin >> a >> b >> c;
            C::addEdge(a, b, c);
            C::addEdge(b, a, c);
        }
        cout << C::dijkstra() << '\n';
    }
    return 0;
}
#endif