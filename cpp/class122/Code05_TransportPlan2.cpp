// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code05_TransportPlan2
// 题目：运输计划（java迭代版）  P2680 [NOIP2015 提高组] 运输计划
//   有n个节点，给定n-1条边使其连接成一棵树，每条边有正数边权
//   给定很多运输计划，每个运输计划(a,b)表示从a去往b
//   每个运输计划的代价就是沿途边权和，运输计划之间完全互不干扰
//   你只能选择一条边，将其边权变成0
//   你的目的是让所有运输计划代价的最大值尽量小
//   返回所有运输计划代价的最大值最小能是多少
// 题目链接：https://www.luogu.com.cn/problem/P2680
// 原文件  ：src/class122/Code05_TransportPlan2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_TransportPlan2.cpp -o Code05_TransportPlan2
// 说明    ：提交洛谷时请把类名改成 "Main"
//           有时候可以完全通过，有时候会有一个测试用例超时
//           因为这道题根据C++的运行时间，制定通过标准，根本没考虑java的用户
//           本节课Code05_TransportPlan3文件就是C++的实现
//           两个版本的逻辑完全一样，C++版本可以通过所有测试
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_TransportPlan2 {

    inline static int MAXN = 300001;

    inline static int MAXM = 300001;

    inline static int n;

    inline static int m;

    inline static int num[300001];

    inline static int headEdge[300001];

    inline static int edgeNext[300001 << 1];

    inline static int edgeTo[300001 << 1];

    inline static int edgeWeight[300001 << 1];

    inline static int tcnt;

    inline static int headQuery[300001];

    inline static int queryNext[300001 << 1];

    inline static int queryTo[300001 << 1];

    inline static int queryIndex[300001 << 1];

    inline static int qcnt;

    inline static bool visited[300001];

    inline static int unionfind[300001];

    inline static int quesu[300001];

    inline static int quesv[300001];

    inline static int distance[300001];

    inline static int lca[300001];

    inline static int cost[300001];

    inline static int maxCost;

    static void build() {
        tcnt = qcnt = 1;
        fill(headEdge + 1, headEdge + n + 1, 0);
        fill(headQuery + 1, headQuery + n + 1, 0);
        fill(visited + 1, visited + n + 1, false);
        for (int i = 1; i <= n; i++) {
            unionfind[i] = i;
        }
        maxCost = 0;
    }

    static void addEdge(int u, int v, int w) {
        edgeNext[tcnt] = headEdge[u];
        edgeTo[tcnt] = v;
        edgeWeight[tcnt] = w;
        headEdge[u] = tcnt++;
    }

    static void addQuery(int u, int v, int i) {
        queryNext[qcnt] = headQuery[u];
        queryTo[qcnt] = v;
        queryIndex[qcnt] = i;
        headQuery[u] = qcnt++;
    }

    // find方法的递归版改迭代版
    inline static int stack[300001];

    static int find(int i) {
        int size = 0;
        while (i != unionfind[i]) {
            stack[size++] = i;
            i = unionfind[i];
        }
        while (size > 0) {
            unionfind[stack[--size]] = i;
        }
        return i;
    }

    // tarjan方法的递归版改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    inline static int ufwe[300001][4];

    inline static int stackSize, u, f, w, e;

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

    static void tarjan(int root) {
        stackSize = 0;
        push(root, 0, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                visited[u] = true;
                distance[u] = distance[f] + w;
                e = headEdge[u];
            } else {
                e = edgeNext[e];
            }
            if (e != 0) {
                push(u, f, w, e);
                if (edgeTo[e] != f) {
                    push(edgeTo[e], u, edgeWeight[e], -1);
                }
            } else {
                for (int q = headQuery[u], v, i; q != 0; q = queryNext[q]) {
                    v = queryTo[q];
                    if (visited[v]) {
                        i = queryIndex[q];
                        lca[i] = find(v);
                        cost[i] = distance[u] + distance[v] - 2 * distance[lca[i]];
                        maxCost = max(maxCost, cost[i]);
                    }
                }
                unionfind[u] = f;
            }
        }
    }

    // 注：原 java 里这个方法叫 f(int limit)，但 C++ 不允许成员变量和成员函数同名
    //     （本类有迭代状态变量 f），于是方法改名为 check，逻辑一字未改
    static bool check(int limit) {
        atLeast = maxCost - limit;
        fill(num + 1, num + n + 1, 0);
        beyond = 0;
        for (int i = 1; i <= m; i++) {
            if (cost[i] > limit) {
                num[quesu[i]]++;
                num[quesv[i]]++;
                num[lca[i]] -= 2;
                beyond++;
            }
        }
        return beyond == 0 || dfs(1);
    }

    // 至少要减少多少边权
    inline static int atLeast;

    // 超过要求的运输计划有几个
    inline static int beyond;

    // dfs方法的递归版改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    static bool dfs(int root) {
        stackSize = 0;
        push(root, 0, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                e = headEdge[u];
            } else {
                e = edgeNext[e];
            }
            if (e != 0) {
                push(u, f, w, e);
                if (edgeTo[e] != f) {
                    push(edgeTo[e], u, edgeWeight[e], -1);
                }
            } else {
                for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
                    v = edgeTo[e];
                    if (v != f) {
                        num[u] += num[v];
                    }
                }
                if (num[u] == beyond && w >= atLeast) {
                    return true;
                }
            }
        }
        return false;
    }

    static int compute() {
        tarjan(1);
        int l = 0, r = maxCost, mid;
        int ans = 0;
        while (l <= r) {
            mid = (l + r) / 2;
            if (check(mid)) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    // IO工具类
    struct FastIO {
        static const int SIZE = 1 << 20;
        unsigned char* buf;
        int pos;
        int count;
        bool eofFlag;

        FastIO() {
            buf = new unsigned char[SIZE];
            pos = 0;
            count = 0;
            eofFlag = false;
        }

        ~FastIO() {
            delete[] buf;
        }

        int readByte() {
            if (eofFlag) {
                return -1;
            }
            if (pos >= count) {
                pos = 0;
                count = (int) fread(buf, 1, SIZE, stdin);
                if (count == 0) {
                    eofFlag = true;
                    return -1;
                }
            }
            return buf[pos++] & 0xff;
        }

        int nextInt() {
            int c, value = 0;
            bool neg = false;
            do {
                c = readByte();
                if (c == -1) {
                    return -1;
                }
            } while (c <= ' ');
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            for (; c >= '0' && c <= '9'; c = readByte()) {
                value = value * 10 + (c - '0');
            }
            return neg ? -value : value;
        }
    };
};

#ifndef NO_MAIN
int main() {
    Code05_TransportPlan2::FastIO in;
    Code05_TransportPlan2::n = in.nextInt();
    Code05_TransportPlan2::build();
    Code05_TransportPlan2::m = in.nextInt();
    for (int i = 1, u, v, w; i < Code05_TransportPlan2::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        w = in.nextInt();
        Code05_TransportPlan2::addEdge(u, v, w);
        Code05_TransportPlan2::addEdge(v, u, w);
    }
    for (int i = 1, u, v; i <= Code05_TransportPlan2::m; i++) {
        u = in.nextInt();
        v = in.nextInt();
        Code05_TransportPlan2::quesu[i] = u;
        Code05_TransportPlan2::quesv[i] = v;
        Code05_TransportPlan2::addQuery(u, v, i);
        Code05_TransportPlan2::addQuery(v, u, i);
    }
    printf("%d\n", Code05_TransportPlan2::compute());
    return 0;
}
#endif