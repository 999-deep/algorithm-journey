// ============================================================
// 第 212 集【挺难】最大流的题目：秘密挤奶机、星际战争、银行家  ·  Code01_SecretMilkingMachine1
// 题目：秘密挤奶机 · 洛谷 P1674 [USACO07NOV] Secret Milking Machine
//   一共有 n 个区域，m 条双向道路，给定每条道路的两个端点和长度
//   两个区域之间可能有多条道路，每条道路都可以单独使用
//   需要从 1 号区域走到 n 号区域，一共 k 次，每次返回都瞬移回 1 号区域
//   所有的 k 次路线中，每条道路最多走一次，但同一个区域可以重复经过
//   一个方案的指标 = 走过的所有道路中，最长那条道路的长度
//   求最小的方案指标是多少，题目保证一定有解
//   2 <= n <= 200，1 <= m <= 40000，1 <= k <= 200，道路长度 <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P1674
// 原文件  ：src/class212/Code01_SecretMilkingMachine1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SecretMilkingMachine1.cpp -o Code01
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SecretMilkingMachine1 {

    static const int MAXN = 301;

    static const int MAXM = 100001;

    static const int INF = 1 << 30;

    inline static int n, m, k;

    inline static int a[MAXM];

    inline static int b[MAXM];

    inline static int len[MAXM];

    // 链式前向星建图，cntg 从 1 开始，0 是哨兵；反向边用 e ^ 1 取
    inline static int head[MAXN];

    inline static int nxt[MAXM << 1];

    inline static int to[MAXM << 1];

    inline static int limit[MAXM << 1];

    inline static int cntg;

    inline static int dis[MAXN];

    inline static int que[MAXN];

    inline static int cur[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    // Dinic 的分层：dis 同时充当「是否访问过」的标记，n 表示没到过
    static void bfs(int s) {
        for (int i = 1; i <= n; i++) {
            dis[i] = n;
            cur[i] = head[i];
        }
        dis[s] = 0;
        int l = 1, r = 0;
        que[++r] = s;
        while (l <= r) {
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int lim = limit[e];
                if (dis[v] == n && lim > 0) {
                    dis[v] = dis[u] + 1;
                    que[++r] = v;
                }
            }
        }
    }

    // 多路增广 + 当前弧优化（cur 数组）
    static int dfs(int u, int rest, int t) {
        if (u == t) {
            return rest;
        }
        int flow = 0;
        for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
            cur[u] = e;
            int v = to[e];
            int lim = limit[e];
            if (dis[u] + 1 == dis[v] && lim > 0) {
                int k = dfs(v, min(rest, lim), t);
                flow += k;
                rest -= k;
                limit[e] -= k;
                limit[e ^ 1] += k;
            }
        }
        return flow;
    }

    static int maxflow(int s, int t) {
        int flow = 0;
        bfs(s);
        while (dis[t] != n) {
            flow += dfs(s, INF, t);
            bfs(s);
        }
        return flow;
    }

    // 只走长度<=x的道路，查看能否找到至少k条不共用道路的路线
    static bool check(int x) {
        fill(head + 1, head + n + 1, 0);
        cntg = 1;
        for (int i = 1; i <= m; i++) {
            // 一条无向道路拆成两个容量为1的有向边，各配一条容量为0的反向边
            if (len[i] <= x) {
                addEdge(a[i], b[i], 1);
                addEdge(b[i], a[i], 0);
                addEdge(b[i], a[i], 1);
                addEdge(a[i], b[i], 0);
            }
        }
        return maxflow(1, n) >= k;
    }

    // 答案单调：x 越大能用的边越多，最大流不减，所以二分
    static int compute() {
        int l = 0, r = 0, ans = -1;
        for (int i = 1; i <= m; i++) {
            r = max(r, len[i]);
        }
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (check(mid)) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_SecretMilkingMachine1;
    cin >> C::n >> C::m >> C::k;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i] >> C::len[i];
    }
    cout << C::compute() << '\n';
    return 0;
}