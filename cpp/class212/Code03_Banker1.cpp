// ============================================================
// 第 212 集【挺难】最大流的题目：秘密挤奶机、星际战争、银行家  ·  Code03_Banker1
// 题目：银行家 · 洛谷 P4638 [THUWC2017] 银行家
//   一共有 b 个箱子，给定数组 coin，coin[i] 表示 i 号箱子的初始金币数
//   一共有 k 个客户，按编号从 1 到 k 依次到达，每个客户给定的数据如下
//   数据格式 siz <给出 siz 个箱子的编号> need
//   表示客户能使用的箱子数量、这些箱子的编号、这个客户的取款需求
//   客户能在这些箱子中取款，金币充足则取走 need 枚，不充足则取走全部剩余
//   每个客户离开前，可以在这些箱子之间任意分配剩余金币
//   求所有客户取走的金币总数最大是多少，题目保证答案不超过 100000
//   1 <= b <= 2500，1 <= k <= 600，0 <= 初始金币数、取款需求 <= 10000
// 题目链接：https://www.luogu.com.cn/problem/P4638
// 原文件  ：src/class212/Code03_Banker1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Banker1.cpp -o Code03
// 说明    ：ACM 模式，提交时把类名改成 Main；边表开得很大（约 3e6 条弧），全放全局。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Banker1 {

    static const int MAXB = 3001;

    static const int MAXN = 701;

    static const int MAXM = 2000001;

    static const int INF = 1 << 30;

    inline static int n;

    inline static int coin[MAXB];

    // lastCustomer[box]：最近一次使用这个箱子的客户编号，0 表示还没有人用过
    inline static int lastCustomer[MAXB];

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

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_Banker1;
    int b, k;
    cin >> b >> k;
    C::n = k;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    for (int i = 1; i <= b; i++) {
        cin >> C::coin[i];
    }
    for (int i = 1, siz, box, need; i <= k; i++) {
        cin >> siz;
        for (int j = 1; j <= siz; j++) {
            cin >> box;
            if (C::lastCustomer[box] == 0) {
                // 第一次使用这个箱子，初始金币都可以流入当前客户节点
                C::addEdge(s, i, C::coin[box]);
                C::addEdge(i, s, 0);
            } else {
                // 上一位使用这个箱子的客户，可能把其他箱子的金币也移入了这个箱子
                // 总之留在这个箱子里的任意数量的金币都可以由之前客户传给当前客户
                C::addEdge(C::lastCustomer[box], i, C::INF);
                C::addEdge(i, C::lastCustomer[box], 0);
            }
            // 当前客户成为最近一次使用这个箱子的人
            C::lastCustomer[box] = i;
        }
        // 连向汇点的边，容量根据当前客户的需求进行设置
        cin >> need;
        C::addEdge(i, t, need);
        C::addEdge(t, i, 0);
    }
    cout << C::maxflow(s, t) << '\n';
    return 0;
}