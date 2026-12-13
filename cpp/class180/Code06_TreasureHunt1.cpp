// ============================================================
// 第 180 集 虚树的原理和相关题目 · Code06_TreasureHunt1
// 题目：寻宝游戏（P3320）· dfn 序有序表维护「虚树周长」
//   树上每个点可以刷宝 / 不刷宝，初始全是不刷宝，m 次操作每次翻转一个点。
//   每次操作后可以瞬移到任意点出发、走完所有刷宝点再回到出发点，
//   打印最小行走总路程。
//   1 <= n、m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3320
// 原文件  ：src/class180/Code06_TreasureHunt1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_TreasureHunt1.cpp -o Code06_TreasureHunt1
//           链状数据要加 "-Wl,--stack,268435456"（dfs 是递归的）
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           与 java 版逐行一致：java 用 TreeSet<Integer> 的 lower / higher，
//           换成 std::set 的 lower_bound / upper_bound（语义差别见下方 compute 注释）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 寻宝游戏
// 一共有n个节点，节点有两种类型，刷宝的点 和 不刷宝的点
// 一共有n-1条无向边，每条边有边权，所有节点组成一棵树
// 开始时所有节点都是不刷宝的点，接下来有m条操作，格式如下
// 操作 x : x号点的类型翻转，刷宝的点 变成 不刷宝的点，不刷宝的点 变成 刷宝的点
// 一次操作后，每个刷宝的点都会产生宝物，你可以瞬移到任何点作为出发点，瞬移是无代价的
// 你需要走路拿到所有的宝物，最后回到出发点，打印最小的行走总路程，一共有m条打印
// 1 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3320

// 保留原 java 类名
struct Code06_TreasureHunt1 {

    static const int MAXN = 100001;

    static const int MAXP = 20;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static int dep[MAXN];
    inline static long long dist[MAXN];
    inline static int dfn[MAXN];
    inline static int seg[MAXN];
    inline static int stjump[MAXN][MAXP];
    inline static int cntd;

    inline static int arr[MAXN];
    inline static bool treasure[MAXN];
    // 这里为了方便，使用语言自带的有序表
    inline static set<int> st;

    inline static long long ans[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // dfs递归版，java会爆栈，C++可以通过
    static void dfs1(int u, int fa, int w) {
        dep[u] = dep[fa] + 1;
        dfn[u] = ++cntd;
        seg[cntd] = u;
        dist[u] = dist[fa] + w;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if (to[e] != fa) {
                dfs1(to[e], u, weight[e]);
            }
        }
    }

    // dfs1的迭代版，java 版为了不爆栈走的是这个
    inline static int ufwe[MAXN][4];

    inline static int stacksize, u, f, w, e;

    static void push(int u, int f, int w, int e) {
        ufwe[stacksize][0] = u;
        ufwe[stacksize][1] = f;
        ufwe[stacksize][2] = w;
        ufwe[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = ufwe[stacksize][0];
        f = ufwe[stacksize][1];
        w = ufwe[stacksize][2];
        e = ufwe[stacksize][3];
    }

    static void dfs2() {
        stacksize = 0;
        push(1, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[f] + 1;
                dfn[u] = ++cntd;
                seg[cntd] = u;
                dist[u] = dist[f] + w;
                stjump[u][0] = f;
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, w, e);
                if (to[e] != f) {
                    push(to[e], u, weight[e], -1);
                }
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            int tmp = a; a = b; b = tmp;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[a][p]] >= dep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    static long long getDist(int x, int y) {
        return dist[x] + dist[y] - 2LL * dist[getLca(x, y)];
    }

    static void compute() {
        long long curAns = 0;
        for (int i = 1; i <= m; i++) {
            int nodeId = arr[i];
            int dfnId = dfn[nodeId];
            if (!treasure[nodeId]) {
                treasure[nodeId] = true;
                st.insert(dfnId);
            } else {
                treasure[nodeId] = false;
                st.erase(dfnId);
            }
            if ((int) st.size() <= 1) {
                curAns = 0;
            } else {
                // java 的 set.lower(dfnId) 是「严格小于 dfnId 的最大值」，
                // std::set 的 lower_bound 是「>= dfnId 的最小值」，所以先 lower_bound 再回退一格；
                // 退不动说明 dfnId 是最小的，环绕到有序表的最后一个。
                // java 的 set.higher(dfnId) 是「严格大于 dfnId 的最小值」，正好等于 upper_bound。
                auto itLow = st.lower_bound(dfnId);
                int low;
                if (itLow == st.begin()) {
                    low = seg[*st.rbegin()];
                } else {
                    --itLow;
                    low = seg[*itLow];
                }
                auto itHigh = st.upper_bound(dfnId);
                int high;
                if (itHigh == st.end()) {
                    high = seg[*st.begin()];
                } else {
                    high = seg[*itHigh];
                }
                long long delta = getDist(nodeId, low) + getDist(nodeId, high) - getDist(low, high);
                if (treasure[nodeId]) {
                    curAns += delta;
                } else {
                    curAns -= delta;
                }
            }
            ans[i] = curAns;
        }
    }

    // 读写工具类
    struct FastReader {
        static const int BUFFER_SIZE = 1 << 16;
        char buffer[BUFFER_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return (unsigned char) buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c != -1 && c <= ' ');
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c != -1 && c > ' ') {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code06_TreasureHunt1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1, u, v, w; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        w = in.nextInt();
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    // C::dfs1(1, 0, 0);
    C::dfs2();
    for (int i = 1; i <= C::m; i++) {
        C::arr[i] = in.nextInt();
    }
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
