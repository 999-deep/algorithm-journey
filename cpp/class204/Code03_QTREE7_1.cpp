// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code03_QTREE7_1
// 题目：QTREE7 - Query on a tree VII · 洛谷 SP16580 / SPOJ QTREE7
//   一棵 n 个点的树，每个点有黑白两色，给出初始颜色和点权。
//     操作 0 x   : 打印 x 所在同色连通块中的最大点权
//     操作 1 x   : 翻转 x 的颜色
//     操作 2 x w : 把 x 的点权改成 w
// 题目链接：https://www.luogu.com.cn/problem/SP16580
//           https://www.spoj.com/problems/QTREE7/
// 原文件  ：src/class204/Code03_QTREE7_1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_QTREE7_1.cpp -o Code03
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// 注意    ：dfs 递归深度 = 树高，链状数据约 1e5 层，本机测试用小 n。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// QTREE7：维护子树最大值的LCT
// val[x] != -INF 说明节点x为黑，此时黑色状态的权值就是点权
// 每个状态节点对应一个 multiset，存所有虚儿子的子树最大值（对应 java 的 TreeMap 计数）

struct Code03_QTREE7_1 {

    static const int MAXN = 200001;

    static const int INF = 1000000001;

    inline static int n, q;

    // 节点的初始颜色、初始点权
    inline static int color[MAXN];
    inline static int weight[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int cntg;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    inline static int parent[MAXN];

    // 节点x有两个状态
    // val[x] != -INF，说明节点x为黑，此时黑色状态的权值就是点权
    // val[x + n] != -INF，说明节点x为白，此时白色状态的权值就是点权
    // 一定有一个状态是节点点权，另一个状态是-INF
    inline static int val[MAXN];

    // 保存状态x每个直接虚儿子的完整子树最大值（有序表，允许重复）
    // java 版是 HashMap<状态, TreeMap<值, 次数>>，这里用 multiset 等价实现
    inline static multiset<int> vir[MAXN];

    // maxv[x]表示以状态节点x为根的辅助splay汇总的最大点权
    // 包括x自身、x的虚子树、splay中的左右儿子
    inline static int maxv[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void insert(int x, int v) {
        vir[x].insert(v);
    }

    static void remove(int x, int v) {
        multiset<int>::iterator it = vir[x].find(v);
        if (it != vir[x].end()) {
            vir[x].erase(it);
        }
    }

    static int getmax(int x) {
        if (vir[x].empty()) {
            return -INF;
        }
        return *vir[x].rbegin();
    }

    static void up(int x) {
        maxv[x] = max(val[x], max(getmax(x), max(maxv[ls[x]], maxv[rs[x]])));
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    static void rotate(int x) {
        int f = fa[x], g = fa[f];
        if (lr(x) == 0) {
            ls[f] = rs[x];
            if (ls[f] != 0) {
                fa[ls[f]] = f;
            }
            rs[x] = f;
        } else {
            rs[f] = ls[x];
            if (rs[f] != 0) {
                fa[rs[f]] = f;
            }
            ls[x] = f;
        }
        if (!isroot(f)) {
            if (lr(f) == 0) {
                ls[g] = x;
            } else {
                rs[g] = x;
            }
        }
        fa[f] = x;
        fa[x] = g;
        up(f);
        up(x);
    }

    static void splay(int x) {
        while (!isroot(x)) {
            int f = fa[x];
            if (!isroot(f)) {
                if (lr(x) == lr(f)) {
                    rotate(f);
                } else {
                    rotate(x);
                }
            }
            rotate(x);
        }
        up(x);
    }

    // 注意修正虚子树贡献
    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            if (rs[x] != 0) {
                insert(x, maxv[rs[x]]);
            }
            if (y != 0) {
                remove(x, maxv[y]);
            }
            rs[x] = y;
            up(x);
        }
    }

    static int findroot(int x) {
        access(x);
        splay(x);
        while (ls[x] != 0) {
            x = ls[x];
        }
        splay(x);
        return x;
    }

    // 连接固定父边(x, f)，x是子，f是父，连接后x作为f的虚儿子
    static void link(int x, int f) {
        if (f == 0) {
            return;
        }
        access(f);
        splay(f);
        splay(x);
        fa[x] = f;
        insert(f, maxv[x]);
        up(f);
    }

    // 删除固定父边(x, f)，x是子，f是父
    static void cut(int x, int f) {
        access(x);
        splay(x);
        if (f != 0) {
            int left = ls[x];
            fa[left] = 0;
            ls[x] = 0;
            up(x);
        }
    }

    static int query(int x) {
        int xs = val[x] != -INF ? x : x + n;
        int ys = findroot(xs);
        return val[ys] != -INF ? maxv[ys] : maxv[rs[ys]];
    }

    static void reverseColor(int x) {
        int pre = val[x] != -INF ? x : x + n;
        int cur = pre <= n ? pre + n : pre - n;
        cut(pre, parent[pre]);
        val[cur] = val[pre];
        val[pre] = -INF;
        link(cur, parent[cur]);
    }

    static void updateValue(int x, int w) {
        int cur = val[x] != -INF ? x : x + n;
        access(cur);
        splay(cur);
        val[cur] = w;
        up(cur);
    }

    static void dfs(int u, int f) {
        if (f != 0) {
            parent[u] = f;
            parent[u + n] = f + n;
        }
        for (int e = head[u]; e != 0; e = nxt[e]) {
            int v = to[e];
            if (v != f) {
                dfs(v, u);
                int cur = color[v] == 0 ? v : v + n;
                link(cur, parent[cur]);
            }
        }
    }

    static void prepare() {
        maxv[0] = -INF;
        // 根据初始颜色，设置黑白状态的贡献和最大值
        for (int i = 1; i <= n; i++) {
            if (color[i] == 0) {
                val[i] = maxv[i] = weight[i];
                val[i + n] = maxv[i + n] = -INF;
            } else {
                val[i] = maxv[i] = -INF;
                val[i + n] = maxv[i + n] = weight[i];
            }
        }
        dfs(1, 0);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_QTREE7_1;
    cin >> C::n;
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::color[i];
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::weight[i];
    }
    C::prepare();
    cin >> C::q;
    for (int i = 1, op, x, w; i <= C::q; i++) {
        cin >> op >> x;
        if (op == 0) {
            cout << C::query(x) << '\n';
        } else if (op == 1) {
            C::reverseColor(x);
        } else {
            cin >> w;
            C::updateValue(x, w);
        }
    }
    return 0;
}
#endif