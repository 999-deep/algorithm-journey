// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  Code05_FireFighting2
// 题目：消防(迭代版)
//   一共n个节点，编号1~n，有n-1条边连接成一棵树，每条边上有非负权值
//   给定一个非负整数s，表示可以在树上选择一条长度不超过s的路径
//   然后在这条路径的点上建立消防站，每个居民可以去往这条路径上的任何消防站
//   目标：哪怕最远的居民走到消防站的距离也要尽量少
//   返回最远居民走到消防站的最短距离
// 题目链接：https://www.luogu.com.cn/problem/P2491
// 原文件  ：src/class121/Code05_FireFighting2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_FireFighting2.cpp -o Code05_FireFighting2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例
//           与 Code05_FireFighting1 的关系：同一套思路，dfs 手工压栈改成迭代；
//           maxDistanceExceptDiameter 因为是「往树下走」，原版递归就没爆栈，照留递归。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_FireFighting2 {

    static const int MAXN = 300001;

    inline static int n;

    inline static int s;

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int weight[MAXN << 1];

    inline static int cnt;

    inline static int start;

    inline static int end;

    inline static int diameter;

    inline static int dist[MAXN];

    inline static int last[MAXN];

    inline static int pred[MAXN];

    inline static bool diameterPath[MAXN];

    inline static int maxDist[MAXN];

    static void build() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        // 原 java 是 Arrays.fill(diameterPath, 1, n, false)，少填了下标 n，
        // 这里补成 1..n，语义不变且可反复调用。
        fill(diameterPath + 1, diameterPath + n + 1, false);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static void road() {
        dfs(1);
        start = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[start]) {
                start = i;
            }
        }
        dfs(start);
        end = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[end]) {
                end = i;
            }
        }
        diameter = dist[end];
    }

    // dfs方法改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    inline static int ufwe[MAXN][4];

    inline static int stackSize;

    inline static int u, f, w, e;

    static void push(int u, int f, int w, int e) {
        ufwe[stackSize][0] = u;
        ufwe[stackSize][1] = f;
        ufwe[stackSize][2] = w;
        ufwe[stackSize][3] = e;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufwe[stackSize][0];
        f = ufwe[stackSize][1];
        w = ufwe[stackSize][2];
        e = ufwe[stackSize][3];
    }

    static void dfs(int root) {
        stackSize = 0;
        push(root, 0, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                last[u] = f;
                dist[u] = dist[f] + w;
                pred[u] = w;
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, w, e);
                if (to[e] != f) {
                    push(to[e], u, weight[e], -1);
                }
            }
        }
    }

    static void distance() {
        for (int i = end; i != 0; i = last[i]) {
            diameterPath[i] = true;
        }
        for (int i = end; i != 0; i = last[i]) {
            maxDist[i] = maxDistanceExceptDiameter(i, 0, 0);
        }
    }

    // maxDistanceExceptDiameter方法不用改迭代居然能通过
    // 那就不改了
    static int maxDistanceExceptDiameter(int u, int f, int c) {
        int ans = c;
        for (int e = head[u], v; e != 0; e = next[e]) {
            v = to[e];
            if (!diameterPath[v] && v != f) {
                ans = max(ans, maxDistanceExceptDiameter(v, u, c + weight[e]));
            }
        }
        return ans;
    }

    inline static int queue[MAXN];

    static int compute() {
        int suml = 0, sumr = 0;
        int h = 0, t = 0;
        int ans = INT_MAX;
        for (int l = end, r = end; l != 0; l = last[l]) {
            while (r != 0 && sumr + pred[r] - suml <= s) {
                while (h < t && maxDist[queue[t - 1]] <= maxDist[r]) {
                    t--;
                }
                sumr += pred[r];
                queue[t++] = r;
                r = last[r];
            }
            ans = min(ans, max(max(suml, maxDist[queue[h]]), diameter - sumr));
            if (queue[h] == l) {
                h++;
            }
            suml += pred[l];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code05_FireFighting2::n;
    cin >> Code05_FireFighting2::s;
    Code05_FireFighting2::build();
    for (int i = 1, u, v, w; i < Code05_FireFighting2::n; i++) {
        cin >> u >> v >> w;
        Code05_FireFighting2::addEdge(u, v, w);
        Code05_FireFighting2::addEdge(v, u, w);
    }
    Code05_FireFighting2::road();
    Code05_FireFighting2::distance();
    cout << Code05_FireFighting2::compute() << '\n';
    return 0;
}
#endif