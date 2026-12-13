// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code06_FlightPath1
// 题目：飞行路线（洛谷 P4568）· 用语言提供的堆
//   n 个城市 0..n-1，m 条双向航线带价格；可以免费在最多 k 种航线上搭乘，
//   求从 s 到 t 的最少花费。
// 题目链接：https://www.luogu.com.cn/problem/P4568
// 原文件  ：src/class064/Code06_FlightPath1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_FlightPath1.cpp -o Code06
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
//           分层图：状态 (城市, 已用免单次数)，两个版本只差堆的实现。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 飞行路线（语言提供的堆）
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
struct Code06_FlightPath1 {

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

    // 用语言自己提供的堆
    // 动态结构，不推荐
    // 0 : 到达的城市编号
    // 1 : 已经使用的免单次数
    // 2 : 沿途的花费
    struct Cmp {
        bool operator()(const array<int, 3>& a, const array<int, 3>& b) const {
            return a[2] > b[2];
        }
    };

    inline static priority_queue<array<int, 3>, vector<array<int, 3>>, Cmp> heap;

    inline static int n, m, k, s, t;

    static void build() {
        cnt = 1;
        for (int i = 0; i < n; i++) {
            head[i] = 0;
            for (int j = 0; j <= k; j++) {
                distance[i][j] = INT_MAX;
                visited[i][j] = false;
            }
        }
        // priority_queue 没有 clear()，重新赋一个空堆等价于原 Java 的 heap.clear()
        heap = priority_queue<array<int, 3>, vector<array<int, 3>>, Cmp>();
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static int dijkstra() {
        distance[s][0] = 0;
        heap.push({ s, 0, 0 });
        while (!heap.empty()) {
            array<int, 3> record = heap.top();
            heap.pop();
            int u = record[0];
            int use = record[1];
            int cost = record[2];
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
                    heap.push({ v, use + 1, distance[v][use + 1] });
                }
                if (distance[v][use] > distance[u][use] + w) {
                    // 不用免费
                    distance[v][use] = distance[u][use] + w;
                    heap.push({ v, use, distance[v][use] });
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
    using C = Code06_FlightPath1;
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