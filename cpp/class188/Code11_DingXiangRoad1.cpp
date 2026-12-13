// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code11_DingXiangRoad1
// 题目：丁香之路 · 洛谷 P6628 [省选联考 2020 B 卷] 丁香之路
//   n 个点，点 i 和点 j 的距离 |i-j|（完全图，无向边）。给定 m 条被标记的
//   无向边，起点固定为 s，终点取 i = 1..n 时，各求一条走遍所有标记边至少
//   一次的最短路程。输出 n 个数值。
//   1 <= n <= 2500，m <= n(n-1)/2
// 题目链接：https://www.luogu.com.cn/problem/P6628
// 原文件  ：src/class188/Code11_DingXiangRoad1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code11_DingXiangRoad1.cpp -o Code11_1
// 说明    ：ACM 模式。标记边先算进 sum，再把奇点按坐标顺序两两配对补最短路，
//           最后对「相邻点之间」的边跑 Kruskal 把所有连通块缝合起来（每条缝边算两遍）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct EdgeCmp {
    bool operator()(const array<int, 3>& e1, const array<int, 3>& e2) const {
        if (e1[2] != e2[2]) {
            return e1[2] < e2[2];
        }
        if (e1[0] != e2[0]) {
            return e1[0] < e2[0];
        }
        return e1[1] < e2[1];
    }
};

struct Code11_DingXiangRoad1 {

    static constexpr int MAXN = 3001;
    static constexpr int MAXM = 3000001;

    inline static int n, m, s;
    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static bool fix[MAXN];
    // java 的 TreeSet<Integer>，这里用有序 set，遍历即升序
    inline static set<int> nodeSet;
    inline static int nodeArr[MAXN];
    inline static int cnt;

    inline static int fa1[MAXN];
    inline static int deg1[MAXN];
    inline static int fa2[MAXN];
    inline static int deg2[MAXN];

    // u、v、w
    inline static array<int, 3> edgeArr[MAXN];

    inline static long long sum;

    static int dist(int x, int y) {
        return abs(x - y);
    }

    static int find(int fa[], int x) {
        if (x != fa[x]) {
            fa[x] = find(fa, fa[x]);
        }
        return fa[x];
    }

    static void join(int fa[], int x, int y) {
        int fx = find(fa, x);
        int fy = find(fa, y);
        if (fx != fy) {
            fa[fx] = fy;
        }
    }

    static long long kruskal() {
        long long cost = 0;
        int edgeCnt = cnt - 1;
        sort(edgeArr + 1, edgeArr + edgeCnt + 1, EdgeCmp());
        for (int i = 1; i <= edgeCnt; i++) {
            int u = edgeArr[i][0];
            int v = edgeArr[i][1];
            int w = edgeArr[i][2];
            if (find(fa2, u) != find(fa2, v)) {
                cost += (long long)w * 2;
                join(fa2, u, v);
            }
        }
        return cost;
    }

    static long long compute(int start, int end) {
        cnt = 0;
        for (int x : nodeSet) {
            nodeArr[++cnt] = x;
        }
        for (int i = 1; i <= n; i++) {
            fa2[i] = find(fa1, i);
            deg2[i] = deg1[i];
        }
        long long ans = sum;
        deg2[start]++;
        deg2[end]++;
        join(fa2, start, end);
        // 奇点按坐标顺序就近两两配对，这一段路上顺便把并查集连起来
        for (int i = 1, p = 0; i <= cnt; i++) {
            if ((deg2[nodeArr[i]] & 1) == 1) {
                if (p == 0) {
                    p = i;
                } else {
                    ans += dist(nodeArr[p], nodeArr[i]);
                    while (p < i) {
                        join(fa2, nodeArr[p++], nodeArr[i]);
                    }
                    p = 0;
                }
            }
        }
        // 只剩相邻点之间的候选边，Kruskal 缝合连通块
        for (int i = 1; i <= cnt - 1; i++) {
            edgeArr[i][0] = nodeArr[i];
            edgeArr[i][1] = nodeArr[i + 1];
            edgeArr[i][2] = nodeArr[i + 1] - nodeArr[i];
        }
        ans += kruskal();
        return ans;
    }

    static void prepare() {
        fix[s] = true;
        nodeSet.insert(s);
        sum = 0;
        for (int i = 1; i <= n; i++) {
            fa1[i] = i;
        }
        for (int i = 1, u, v; i <= m; i++) {
            u = a[i];
            v = b[i];
            deg1[u]++;
            deg1[v]++;
            fix[u] = true;
            fix[v] = true;
            nodeSet.insert(u);
            nodeSet.insert(v);
            join(fa1, u, v);
            sum += dist(u, v);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code11_DingXiangRoad1;
    cin >> C::n >> C::m >> C::s;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
    }
    C::prepare();
    for (int i = 1; i <= C::n; i++) {
        if (!C::fix[i]) {
            C::nodeSet.insert(i);
        }
        cout << C::compute(C::s, i) << " ";
        if (!C::fix[i]) {
            C::nodeSet.erase(i);
        }
    }
    cout << "\n";
    return 0;
}
#endif