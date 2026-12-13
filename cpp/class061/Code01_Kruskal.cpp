// ============================================================
// 第 061 集【必备】最小生成树  ·  Code01_Kruskal
// 题目：Kruskal 算法模版（洛谷 P3366）
//   n 个点、m 条无向边，求最小生成树权值；图不连通输出 orz
// 题目链接：https://www.luogu.com.cn/problem/P3366
// 原文件  ：src/class061/Code01_Kruskal.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Kruskal.cpp -o Code01_Kruskal
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 时间复杂度O(m * log m) + O(n + m)
struct Code01_Kruskal {

    static const int MAXN = 5001;

    static const int MAXM = 200001;

    inline static int father[MAXN];

    // u, v, w
    // 用 array<int,3> 而不是 int[3]：Java 的 int[][] 行是可整体交换的引用，
    // std::sort 需要可赋值元素，array 才能整体搬移（下标写法 edges[i][0] 不变）
    inline static array<int, 3> edges[MAXM];

    inline static int n, m;

    static void build() {
        for (int i = 1; i <= n; i++) {
            father[i] = i;
        }
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 如果x和y本来就是一个集合，返回false
    // 如果x和y不是一个集合，合并之后返回true
    // 注：原方法名 union 是 C++ 关键字，这里改名为 merge，逻辑完全一致
    static bool merge(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            return true;
        } else {
            return false;
        }
    }

    // 边按权值升序
    static bool cmp(const array<int, 3>& a, const array<int, 3>& b) {
        return a[2] < b[2];
    }

    // 与 main 中原来那段核心过程完全相同，抽成函数方便 tests.cpp 直接调用
    static string compute() {
        build();
        sort(edges, edges + m, cmp);
        int ans = 0;
        int edgeCnt = 0;
        // 原 Java 写的是 for (int[] edge : edges)，会多扫 edges 数组里没赋值的空位；
        // 那些位置是 (0,0,0)，union(0,0) 返回 false，不影响答案，这里只扫有效的 m 条边
        for (int i = 0; i < m; i++) {
            if (merge(edges[i][0], edges[i][1])) {
                edgeCnt++;
                ans += edges[i][2];
            }
        }
        return edgeCnt == n - 1 ? to_string(ans) : string("orz");
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code01_Kruskal::n >> Code01_Kruskal::m) {
        for (int i = 0; i < Code01_Kruskal::m; i++) {
            cin >> Code01_Kruskal::edges[i][0]
                >> Code01_Kruskal::edges[i][1]
                >> Code01_Kruskal::edges[i][2];
        }
        cout << Code01_Kruskal::compute() << '\n';
    }
    return 0;
}
#endif