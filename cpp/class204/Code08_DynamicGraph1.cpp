// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code08_DynamicGraph1
// 题目：动态图 · 洛谷 P5489（强制在线）
//   初始 n 个孤立点，q 条操作（x、y 都异或上次答案）：
//     1 x y : 加一条无向边（之前可能已连通）
//     2 x y : 输出 x 到 y 路径上必经边的数量，不连通输出 -1
//     3 x y : 输出 x 到 y 路径上必经点的数量（含端点），不连通输出 -1
// 题目链接：https://www.luogu.com.cn/problem/P5489
// 原文件  ：src/class204/Code08_DynamicGraph1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_DynamicGraph1.cpp -o Code08
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// 注意    ：inOrder 是递归（按中序收集实链节点），路径长时递归较深，
//           与原 java 一致，不擅自改迭代。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// LCT 与动态图：两套 LCT 维护「割边」与「割点」
// 割边 LCT：边化点，环上的边贡献清零（zeroTag）
// 割点 LCT：动态圆方树，环缩成新方点
// 点 x 在割边 LCT 中是 x，在割点 LCT 中是 x+n，两套共用数组互不干扰

struct Code08_DynamicGraph1 {

    static const int MAXN = 100001;

    static const int MAXT = 400001;

    inline static int n, q;

    // 并查集维护连通性，因为本题卡常，用LCT判断连通性会超时
    inline static int father[MAXN];

    // 节点x参与割边LCT和割点LCT，两套LCT共用一套数组，但彼此独立
    // x表示割边LCT中的点，x+n表示割点LCT中的点
    inline static int fa[MAXT];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static bool rev[MAXT];
    inline static int sta[MAXT];

    // 割边LCT需要给边分配编号，割点LCT需要给方点分配编号
    // 都用cnt进行分配，初始值2*n，然后(++cnt)产生新编号
    inline static int cnt;

    // 两套LCT都有单点贡献和贡献汇总，并且汇总函数up都是一样的
    inline static int val[MAXT];
    inline static int sum[MAXT];

    // 只给割边LCT使用，zeroTag[x]表示以x为根的辅助splay中，所有边节点的贡献变成0
    inline static bool zeroTag[MAXT];

    // 收集割点LCT中的路径
    inline static int road[MAXT];
    inline static int roadLen;

    static int find(int x) {
        if (father[x] != x) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    static void up(int x) {
        sum[x] = sum[ls[x]] + sum[rs[x]] + val[x];
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    static void reverse(int x) {
        if (x != 0) {
            int tmp = ls[x];
            ls[x] = rs[x];
            rs[x] = tmp;
            rev[x] = !rev[x];
        }
    }

    // 只对割边LCT生效，整棵辅助splay的贡献变成0
    static void setZero(int x) {
        if (x != 0) {
            val[x] = 0;
            sum[x] = 0;
            zeroTag[x] = true;
        }
    }

    static void down(int x) {
        if (rev[x]) {
            reverse(ls[x]);
            reverse(rs[x]);
            rev[x] = false;
        }
        // zeroTag只对割边LCT生效
        if (zeroTag[x]) {
            setZero(ls[x]);
            setZero(rs[x]);
            zeroTag[x] = false;
        }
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
        int size = 0;
        sta[++size] = x;
        for (int y = x; !isroot(y); y = fa[y]) {
            sta[++size] = fa[y];
        }
        while (size != 0) {
            down(sta[size--]);
        }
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

    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            rs[x] = y;
            up(x);
        }
    }

    static void makeroot(int x) {
        access(x);
        splay(x);
        reverse(x);
    }

    static void split(int x, int y) {
        makeroot(x);
        access(y);
        splay(y);
    }

    // 保证x和y当前不连通，所以化简了写法
    static void link(int x, int y) {
        makeroot(x);
        fa[x] = y;
    }

    // 保证x和y之间存在直接边，所以化简了写法
    static void cut(int x, int y) {
        split(x, y);
        fa[x] = 0;
        ls[y] = 0;
        up(y);
    }

    // 中序遍历收集节点，相当于实链中，从上到下依次收集节点
    static void inOrder(int x) {
        if (x != 0) {
            // 先处理翻转的懒更新，左右儿子确保更新正确
            down(x);
            inOrder(ls[x]);
            road[++roadLen] = x;
            inOrder(rs[x]);
        }
    }

    static void addEdge(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fy] = fx;
            // 割边LCT中，新边变成LCT中的点，新边是割边，贡献是1
            int edge = ++cnt;
            val[edge] = 1;
            sum[edge] = 1;
            link(x, edge);
            link(y, edge);
            // 割点LCT中，此时是割边，两个圆点直接连接，不建立方点
            link(x + n, y + n);
        } else {
            // 如果x和y已经连通，那么此时形成环
            // 割边LCT中，x到y路径上的所有边都进入环
            // 从此不再是割边，贡献都变成0
            split(x, y);
            setZero(y);
            // 切换到割点LCT中对应的两个状态节点
            x = x + n;
            y = y + n;
            // 暴露当前动态圆方树中x到y的路径
            split(x, y);
            if (sum[y] > 2) {
                // 辅助splay中，按照中序遍历收集节点，核心是中序
                // 等同于按照当前实链从x到y的顺序收集所有节点
                roadLen = 0;
                inOrder(y);
                // 删除原来路径中的边
                for (int i = 2; i <= roadLen; i++) {
                    cut(road[i - 1], road[i]);
                }
                // 新建方点，形成更大的点双连通分量
                int square = ++cnt;
                // 原路径上的所有圆点和旧方点，连接到新方点
                for (int i = 1; i <= roadLen; i++) {
                    link(road[i], square);
                }
            }
        }
    }

    static int queryCute(int x, int y) {
        if (find(x) != find(y)) {
            return -1;
        }
        split(x, y);
        return sum[y];
    }

    static int queryCutv(int x, int y) {
        if (find(x) != find(y)) {
            return -1;
        }
        x = x + n;
        y = y + n;
        split(x, y);
        return sum[y];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_DynamicGraph1;
    cin >> C::n >> C::q;
    C::cnt = C::n << 1;
    // 并查集初始化
    // 割边LCT中的原节点贡献为0，无需设置
    // 割点LCT中的原节点是圆点，设置贡献是1
    for (int i = 1; i <= C::n; i++) {
        C::father[i] = i;
        C::val[i + C::n] = 1;
        C::sum[i + C::n] = 1;
    }
    for (int i = 1, lastAns = 0, curAns, op, x, y; i <= C::q; i++) {
        cin >> op >> x >> y;
        x ^= lastAns;
        y ^= lastAns;
        if (op == 1) {
            C::addEdge(x, y);
        } else {
            if (op == 2) {
                curAns = C::queryCute(x, y);
            } else {
                curAns = C::queryCutv(x, y);
            }
            cout << curAns << '\n';
            if (curAns != -1) {
                lastAns = curAns;
            }
        }
    }
    return 0;
}
#endif