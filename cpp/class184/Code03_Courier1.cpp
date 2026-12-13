// ============================================================
// 第 184 集 静态点分治-下 · Code03_Courier1
// 题目：快递员（选中心点 x，使所有给定点对 a到x + b到x 的最大值最小）
//   1 <= n、m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4886
// 原文件  ：src/class184/Code03_Courier1.java（java 版，dfs/getSize 递归改迭代）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Courier1.cpp -o Code03_Courier1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 快递员，C++版
// 一共有n个节点，给定n-1条边，每条边给定边权，所有节点组成一棵树
// 对于点对(a, b)，假设你选择的中心点为x，那么点对的距离如下
// 点对(a, b)的距离 = a到x的路径权值和 + b到x的路径权值和
// 一共有m个点对，你需要选择中心点x，使得点对距离的最大值尽量小
// 打印这个最小的点对距离最大值
// 1 <= n、m <= 10^5，1 <= 边权 <= 1000，两个距离之和可用 int
// 测试链接 : https://www.luogu.com.cn/problem/P4886

struct Code03_Courier1 {

    static const int MAXN = 100001;
    inline static int n, m;
    inline static int a[MAXN];
    inline static int b[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static int tree[MAXN];
    inline static int dist[MAXN];

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack_[MAXN][5];
    inline static int u, f, d, t, e;
    inline static int stacksize;

    static void push(int u, int f, int d, int t, int e) {
        stack_[stacksize][0] = u;
        stack_[stacksize][1] = f;
        stack_[stacksize][2] = d;
        stack_[stacksize][3] = t;
        stack_[stacksize][4] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack_[stacksize][0];
        f = stack_[stacksize][1];
        d = stack_[stacksize][2];
        t = stack_[stacksize][3];
        e = stack_[stacksize][4];
    }

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 得到子树大小递归版，java会爆栈，C++可以通过
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // 得到子树大小迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, 0, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f && !vis[v]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static int getCentroid(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    // 收集信息递归版，java会爆栈，C++可以通过
    static void dfs1(int u, int fa, int d, int t) {
        tree[u] = t;
        dist[u] = d;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs1(v, u, d + weight[e], t);
            }
        }
    }

    // 收集信息迭代版
    static void dfs2(int cur, int fa, int di, int tr) {
        stacksize = 0;
        push(cur, fa, di, tr, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                tree[u] = t;
                dist[u] = d;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, d, t, e);
                int v = to[e];
                if (v != f) {
                    push(v, u, d + weight[e], t, -1);
                }
            }
        }
    }

    static int compute() {
        int ans = 1000000001;
        int u = getCentroid(1, 0);
        while (!vis[u]) {
            vis[u] = true;
            tree[u] = u;
            dist[u] = 0;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int w = weight[e];
                // dfs1(v, u, w, v);
                dfs2(v, u, w, v);
            }
            int maxDist = 0, son = 0;
            for (int i = 1; i <= m; i++) {
                int curDist = dist[a[i]] + dist[b[i]];
                int t1 = tree[a[i]];
                int t2 = tree[b[i]];
                if (maxDist < curDist) {
                    maxDist = curDist;
                    son = t1 == t2 ? t1 : 0;
                } else if (maxDist == curDist && (t1 != t2 || t1 != son)) {
                    son = 0;
                }
            }
            ans = min(ans, maxDist);
            if (son == 0) {
                break;
            }
            u = getCentroid(son, u);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_Courier1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
    }
    cout << C::compute() << '\n';
    return 0;
}
#endif
