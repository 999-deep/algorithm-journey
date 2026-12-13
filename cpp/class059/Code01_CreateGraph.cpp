// ============================================================
// 第 059 集【必备】建图、链式前向星、拓扑排序  ·  Code01_CreateGraph
// 题目：三种方式的建图和遍历（邻接矩阵 / 邻接表 / 链式前向星）
//   点编号 1..n，给若干条带权边，用三种方式各建一遍图，再把三种结构都打印出来对照。
//   （本集题目 1，左程云课堂演示代码，无评测链接）
// 题目链接：无
// 原文件  ：src/class059/Code01_CreateGraph.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CreateGraph.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CreateGraph {

    // 点的最大数量
    static const int MAXN = 11;

    // 边的最大数量
    // 只有链式前向星方式建图需要这个数量
    // 注意如果无向图的最大数量是m条边，数量要准备m*2
    // 因为一条无向边要加两条有向边
    static const int MAXM = 21;

    // 邻接矩阵方式建图
    inline static int graph1[MAXN][MAXN];

    // 邻接表方式建图
    // public static ArrayList<ArrayList<Integer>> graph2 = new ArrayList<>();
    // 原 Java 是 ArrayList<ArrayList<int[]>>，每个邻居存 {点, 边权}，C++ 用 array<int,2>
    inline static vector<vector<array<int, 2>>> graph2;

    // 链式前向星方式建图
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    // 如果边有权重，那么需要这个数组
    inline static int weight[MAXM];

    inline static int cnt;

    static void build(int n) {
        // 邻接矩阵清空
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                graph1[i][j] = 0;
            }
        }
        // 邻接表清空和准备
        graph2.clear();
        // 下标需要支持1~n，所以加入n+1个列表，0下标准备但不用
        for (int i = 0; i <= n; i++) {
            graph2.push_back({});
        }
        // 链式前向星清空
        cnt = 1;
        // 对应原 Java 的 Arrays.fill(head, 1, n + 1, 0)
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
        }
    }

    // 链式前向星加边
    static void addEdge(int u, int v, int w) {
        // u -> v , 边权重是w
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    // 三种方式建立有向图带权图
    static void directGraph(const vector<array<int, 3>>& edges) {
        // 邻接矩阵建图
        for (const auto& edge : edges) {
            graph1[edge[0]][edge[1]] = edge[2];
        }
        // 邻接表建图
        for (const auto& edge : edges) {
            // graph2.get(edge[0]).add(edge[1]);
            graph2[edge[0]].push_back({edge[1], edge[2]});
        }
        // 链式前向星建图
        for (const auto& edge : edges) {
            addEdge(edge[0], edge[1], edge[2]);
        }
    }

    // 三种方式建立无向图带权图
    static void undirectGraph(const vector<array<int, 3>>& edges) {
        // 邻接矩阵建图
        for (const auto& edge : edges) {
            graph1[edge[0]][edge[1]] = edge[2];
            graph1[edge[1]][edge[0]] = edge[2];
        }
        // 邻接表建图
        for (const auto& edge : edges) {
            // graph2.get(edge[0]).add(edge[1]);
            // graph2.get(edge[1]).add(edge[0]);
            graph2[edge[0]].push_back({edge[1], edge[2]});
            graph2[edge[1]].push_back({edge[0], edge[2]});
        }
        // 链式前向星建图
        for (const auto& edge : edges) {
            addEdge(edge[0], edge[1], edge[2]);
            addEdge(edge[1], edge[0], edge[2]);
        }
    }

    static void traversal(int n) {
        cout << "邻接矩阵遍历 :" << '\n';
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                cout << graph1[i][j] << " ";
            }
            cout << '\n';
        }
        cout << "邻接表遍历 :" << '\n';
        for (int i = 1; i <= n; i++) {
            cout << i << "(邻居、边权) : ";
            for (const auto& edge : graph2[i]) {
                cout << "(" << edge[0] << "," << edge[1] << ") ";
            }
            cout << '\n';
        }
        cout << "链式前向星 :" << '\n';
        for (int i = 1; i <= n; i++) {
            cout << i << "(邻居、边权) : ";
            // 注意这个for循环，链式前向星的方式遍历
            for (int ei = head[i]; ei > 0; ei = next[ei]) {
                cout << "(" << to[ei] << "," << weight[ei] << ") ";
            }
            cout << '\n';
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code01_CreateGraph;
    // 理解了带权图的建立过程，也就理解了不带权图
    // 点的编号为1...n
    // 例子1自己画一下图，有向带权图，然后打印结果
    int n1 = 4;
    vector<array<int, 3>> edges1 = {{1, 3, 6}, {4, 3, 4}, {2, 4, 2}, {1, 2, 7}, {2, 3, 5}, {3, 1, 1}};
    C::build(n1);
    C::directGraph(edges1);
    C::traversal(n1);
    cout << "==============================" << '\n';
    // 例子2自己画一下图，无向带权图，然后打印结果
    int n2 = 5;
    vector<array<int, 3>> edges2 = {{3, 5, 4}, {4, 1, 1}, {3, 4, 2}, {5, 2, 4}, {2, 3, 7}, {1, 5, 5}, {4, 2, 6}};
    C::build(n2);
    C::undirectGraph(edges2);
    C::traversal(n2);
    return 0;
}
#endif
