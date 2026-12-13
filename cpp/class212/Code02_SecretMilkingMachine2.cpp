// ============================================================
// 第 212 集【挺难】最大流的题目：秘密挤奶机、星际战争、银行家  ·  Code02_SecretMilkingMachine2
// 题目：秘密挤奶机 · 洛谷 P1674 [USACO07NOV] Secret Milking Machine
//   与 Code01 同一道题、同一份逻辑：原文件给的是课程配套的 C++ 版本（整段被注释掉），
//   这里取消注释、补上文件头，整理成可编译的合法 C++17 程序。
//   二分答案 + Dinic 最大流：只保留长度 <= x 的道路，看 1 到 n 能否跑出 k 条边不相交的路径。
// 题目链接：https://www.luogu.com.cn/problem/P1674
// 原文件  ：src/class212/Code02_SecretMilkingMachine2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SecretMilkingMachine2.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（原 C++ 版是全局写法，这里收进同名 struct，避免多文件链接时重名）
struct Code02_SecretMilkingMachine2 {

    static const int MAXN = 301;

    static const int MAXM = 100001;

    static const int INF = 1 << 30;

    inline static int n, m, k;

    inline static int a[MAXM];

    inline static int b[MAXM];

    inline static int len[MAXM];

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

    static bool check(int x) {
        fill(head + 1, head + n + 1, 0);
        cntg = 1;
        for (int i = 1; i <= m; i++) {
            if (len[i] <= x) {
                addEdge(a[i], b[i], 1);
                addEdge(b[i], a[i], 0);
                addEdge(b[i], a[i], 1);
                addEdge(a[i], b[i], 0);
            }
        }
        return maxflow(1, n) >= k;
    }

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
    using C = Code02_SecretMilkingMachine2;
    cin >> C::n >> C::m >> C::k;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i] >> C::len[i];
    }
    cout << C::compute() << '\n';
    return 0;
}