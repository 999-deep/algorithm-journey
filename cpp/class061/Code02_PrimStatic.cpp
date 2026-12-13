// ============================================================
// 第 061 集【必备】最小生成树  ·  Code02_PrimStatic
// 题目：Prim 算法优化（洛谷 P3366）· 静态空间实现
//   n 个点、m 条无向边，求最小生成树权值；图不连通输出 orz
// 题目链接：https://www.luogu.com.cn/problem/P3366
// 原文件  ：src/class061/Code02_PrimStatic.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PrimStatic.cpp -o Code02_PrimStatic
// 时间复杂度O(n + m) + O((m+n) * log n)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 建图用链式前向星
// 堆也是用数组结构手写的、且只和节点个数有关
// 这个实现留给有需要的同学
// 但是一般情况下并不需要做到这个程度
struct Code02_PrimStatic {

    static const int MAXN = 5001;

    static const int MAXM = 400001;

    inline static int n, m;

    // 链式前向星建图
    inline static int head[MAXN];

    // 原名 next，类作用域内成员优先，不会和 std::next 冲突
    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int weight[MAXM];

    inline static int cnt;

    // 改写的堆结构
    inline static int heap[MAXN][2];

    // where[v] = -1，表示v这个节点，从来没有进入过堆
    // where[v] = -2，表示v这个节点，已经弹出过了
    // where[v] = i(>=0)，表示v这个节点，在堆上的i位置
    inline static int where[MAXN];

    // 堆的大小
    inline static int heapSize;

    // 找到的节点个数
    inline static int nodeCnt;

    static void build() {
        cnt = 1;
        heapSize = 0;
        nodeCnt = 0;
        fill(head + 1, head + n + 1, 0);
        fill(where + 1, where + n + 1, -1);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    // 当前处理的是编号为ei的边！
    static void addOrUpdateOrIgnore(int ei) {
        int v = to[ei];
        int w = weight[ei];
        // 去往v点，权重w
        if (where[v] == -1) {
            // v这个点，从来没有进入过堆！
            heap[heapSize][0] = v;
            heap[heapSize][1] = w;
            where[v] = heapSize++;
            heapInsert(where[v]);
        } else if (where[v] >= 0) {
            // v这个点的记录，在堆上的位置是where[v]
            heap[where[v]][1] = min(heap[where[v]][1], w);
            heapInsert(where[v]);
        }
    }

    static void heapInsert(int i) {
        while (heap[i][1] < heap[(i - 1) / 2][1]) {
            swaps(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    inline static int u;

    inline static int w;

    // 堆顶的记录：节点 -> u、到节点的花费 -> w
    static void pop() {
        u = heap[0][0];
        w = heap[0][1];
        swaps(0, --heapSize);
        heapify(0);
        where[u] = -2;
        nodeCnt++;
    }

    static void heapify(int i) {
        int l = i * 2 + 1;
        while (l < heapSize) {
            int best = l + 1 < heapSize && heap[l + 1][1] < heap[l][1] ? l + 1 : l;
            best = heap[best][1] < heap[i][1] ? best : i;
            if (best == i) {
                break;
            }
            swaps(best, i);
            i = best;
            l = i * 2 + 1;
        }
    }

    static bool isEmpty() {
        return heapSize == 0;
    }

    // 堆上，i位置的信息 和 j位置的信息 交换！
    // 原方法名 swap 与 std::swap 同名，这里改名 swaps，逻辑不变
    static void swaps(int i, int j) {
        int a = heap[i][0];
        int b = heap[j][0];
        where[a] = j;
        where[b] = i;
        // 原 Java 交换的是两个 int[] 的引用，C++ 这里逐元素交换，结果相同
        int t0 = heap[i][0], t1 = heap[i][1];
        heap[i][0] = heap[j][0];
        heap[i][1] = heap[j][1];
        heap[j][0] = t0;
        heap[j][1] = t1;
    }

    static int prim() {
        // 1节点出发
        nodeCnt = 1;
        where[1] = -2;
        for (int ei = head[1]; ei > 0; ei = next[ei]) {
            addOrUpdateOrIgnore(ei);
        }
        int ans = 0;
        while (!isEmpty()) {
            pop();
            ans += w;
            for (int ei = head[u]; ei > 0; ei = next[ei]) {
                addOrUpdateOrIgnore(ei);
            }
        }
        return ans;
    }

    // 与 main 的判断相同，抽出便于 tests.cpp 调用
    static string compute() {
        int ans = prim();
        return nodeCnt == n ? to_string(ans) : string("orz");
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code02_PrimStatic::n >> Code02_PrimStatic::m) {
        Code02_PrimStatic::build();
        for (int i = 0, u, v, w; i < Code02_PrimStatic::m; i++) {
            cin >> u >> v >> w;
            Code02_PrimStatic::addEdge(u, v, w);
            Code02_PrimStatic::addEdge(v, u, w);
        }
        cout << Code02_PrimStatic::compute() << '\n';
    }
    return 0;
}
#endif