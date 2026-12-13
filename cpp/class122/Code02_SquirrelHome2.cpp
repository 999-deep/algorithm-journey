// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code02_SquirrelHome2
// 题目：松鼠的新家(迭代版)  P3258 [JLOI2014] 松鼠的新家
//   有n个节点形成一棵树
//   给定一个由点编号组成的数组，表示松鼠依次要去往的地点
//   松鼠每走到一个节点都必须拿一个糖果，否则松鼠就停止前进
//   松鼠来到最后一个地点时不需要吃糖果
//   打印每个节点上至少准备多少糖果才能让松鼠依次走完数组里的节点
// 题目链接：https://www.luogu.com.cn/problem/P3258
// 原文件  ：src/class122/Code02_SquirrelHome2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SquirrelHome2.cpp -o Code02_SquirrelHome2
// 说明    ：提交洛谷时请把类名改成 "Main"，可以通过所有用例
//           和 Code02_SquirrelHome1 逻辑完全相同，只把 find/tarjan/dfs 改成迭代版
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SquirrelHome2 {

    inline static int MAXN = 300001;

    inline static int travel[300001];

    inline static int num[300001];

    inline static int headEdge[300001];

    inline static int edgeNext[300001 << 1];

    inline static int edgeTo[300001 << 1];

    inline static int tcnt;

    inline static int headQuery[300001];

    inline static int queryNext[300001 << 1];

    inline static int queryTo[300001 << 1];

    inline static int queryIndex[300001 << 1];

    inline static int qcnt;

    inline static bool visited[300001];

    inline static int unionfind[300001];

    inline static int father[300001];

    inline static int ans[300001];

    static void build(int n) {
        fill(num + 1, num + n + 1, 0);
        tcnt = qcnt = 1;
        fill(headEdge + 1, headEdge + n + 1, 0);
        fill(headQuery + 1, headQuery + n + 1, 0);
        fill(visited + 1, visited + n + 1, false);
        for (int i = 1; i <= n; i++) {
            unionfind[i] = i;
        }
    }

    static void addEdge(int u, int v) {
        edgeNext[tcnt] = headEdge[u];
        edgeTo[tcnt] = v;
        headEdge[u] = tcnt++;
    }

    static void addQuery(int u, int v, int i) {
        queryNext[qcnt] = headQuery[u];
        queryTo[qcnt] = v;
        queryIndex[qcnt] = i;
        headQuery[u] = qcnt++;
    }

    // find方法的递归版改迭代版
    // 注：这里的 stack 是类内静态数组，不会和 std::stack 冲突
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
    inline static int ufe[300001][3];

    inline static int stackSize, u, f, e;

    static void push(int u, int f, int e) {
        ufe[stackSize][0] = u;
        ufe[stackSize][1] = f;
        ufe[stackSize][2] = e;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufe[stackSize][0];
        f = ufe[stackSize][1];
        e = ufe[stackSize][2];
    }

    static void tarjan(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                visited[u] = true;
                e = headEdge[u];
            } else {
                e = edgeNext[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (edgeTo[e] != f) {
                    push(edgeTo[e], u, -1);
                }
            } else {
                for (int q = headQuery[u], v; q != 0; q = queryNext[q]) {
                    v = queryTo[q];
                    if (visited[v]) {
                        ans[queryIndex[q]] = find(v);
                    }
                }
                unionfind[u] = f;
                father[u] = f;
            }
        }
    }

    // dfs方法的递归版改迭代版
    // 不会改，看讲解118，讲了怎么从递归版改成迭代版
    static void dfs(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                e = headEdge[u];
            } else {
                e = edgeNext[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (edgeTo[e] != f) {
                    push(edgeTo[e], u, -1);
                }
            } else {
                for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
                    v = edgeTo[e];
                    if (v != f) {
                        num[u] += num[v];
                    }
                }
            }
        }
    }

    static void compute(int n) {
        tarjan(1);
        for (int i = 1, u, v, lca, lcafather; i < n; i++) {
            u = travel[i];
            v = travel[i + 1];
            lca = ans[i];
            lcafather = father[lca];
            num[u]++;
            num[v]++;
            num[lca]--;
            num[lcafather]--;
        }
        dfs(1);
        for (int i = 2; i <= n; i++) {
            num[travel[i]]--;
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    Code02_SquirrelHome2::build(n);
    for (int i = 1; i <= n; i++) {
        cin >> Code02_SquirrelHome2::travel[i];
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        Code02_SquirrelHome2::addEdge(u, v);
        Code02_SquirrelHome2::addEdge(v, u);
    }
    for (int i = 1; i < n; i++) {
        Code02_SquirrelHome2::addQuery(Code02_SquirrelHome2::travel[i], Code02_SquirrelHome2::travel[i + 1], i);
        Code02_SquirrelHome2::addQuery(Code02_SquirrelHome2::travel[i + 1], Code02_SquirrelHome2::travel[i], i);
    }
    Code02_SquirrelHome2::compute(n);
    for (int i = 1; i <= n; i++) {
        cout << Code02_SquirrelHome2::num[i] << '\n';
    }
    return 0;
}
#endif