// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code04_Warmth1
// 题目：温暖会指引我们前行（洛谷 P6664 / UOJ 274）
//   道路有温度和长度两种权值，温度互不相同；x→y 的「最佳路径」是把路径上的道路按温度
//   升序排成序列后字典序最大的那条。操作：find 加边、move 查最佳路径长度和、change 改长度。
// 题目链接：https://www.luogu.com.cn/problem/P6664
// 原文件  ：src/class203/Code04_Warmth1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Warmth1.cpp -o Code04_Warmth1
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>
using namespace std;


// 温暖会指引我们前行，java版
// 一共n个地点，地点之间的道路是无向边，每条道路有温度和长度两种权值
// 初始时没有任何道路，之后出现的所有道路，温度互不相同
// 对于点x到点y的每一条路径，将路径上的道路按温度升序排列，形成该路径的温度序列
// 温度序列字典序最大的路径叫做最佳路径，因为道路温度互不相同，所以最佳路径唯一
// 接下来有m条操作，操作类型有三种，具体格式如下
// find e x y t l : 建立编号为e的边，端点x和y、温度t、长度l，编号保证唯一
// move x y       : 打印点x到点y最佳路径的长度总和，如果不连通打印-1
// change e l     : 编号为e的道路长度修改为l，该道路保证已经建立
// 1 <= n <= 10^5    1 <= m <= 3 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P6664
// 测试链接 : https://uoj.ac/problem/274
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例


// 保留原 Java 类名
struct Code04_Warmth1 {

    static const int MAXN = 400001;
    static const int INF = 1000000001;
    inline static int n, m;

    inline static int ex[MAXN];
    inline static int ey[MAXN];
    inline static int et[MAXN];
    inline static int el[MAXN];

    // 辅助splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // sumLen[x]表示以x为根的辅助splay中，边长累加和
    inline static int sum[MAXN];

    // minEdge[x]表示以x为根的辅助splay中，温度最低的边的编号
    inline static int mintEdge[MAXN];

    static void up(int x) {
        int e = x <= n ? 0 : x - n;
        sum[x] = sum[ls[x]] + sum[rs[x]] + el[e];
        mintEdge[x] = e;
        if (et[mintEdge[ls[x]]] < et[mintEdge[x]]) {
            mintEdge[x] = mintEdge[ls[x]];
        }
        if (et[mintEdge[rs[x]]] < et[mintEdge[x]]) {
            mintEdge[x] = mintEdge[rs[x]];
        }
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

    static void down(int x) {
        if (rev[x]) {
            reverse(ls[x]);
            reverse(rs[x]);
            rev[x] = false;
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
        int siz = 0;
        sta[++siz] = x;
        for (int y = x; !isroot(y); y = fa[y]) {
            sta[++siz] = fa[y];
        }
        while (siz != 0) {
            down(sta[siz--]);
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

    static int findroot(int x) {
        access(x);
        splay(x);
        down(x);
        while (ls[x] != 0) {
            x = ls[x];
            down(x);
        }
        splay(x);
        return x;
    }

    static void split(int x, int y) {
        makeroot(x);
        access(y);
        splay(y);
    }

    static void link(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) {
            fa[x] = y;
        }
    }

    static void cut(int x, int y) {
        makeroot(x);
        if (findroot(y) == x && fa[y] == x && ls[y] == 0 && rs[x] == y) {
            fa[y] = rs[x] = 0;
            up(x);
        }
    }

    static void addEdge(int e) {
        int x = ex[e];
        int y = ey[e];
        makeroot(x);
        if (findroot(y) != x) {
            link(x, n + e);
            link(y, n + e);
        } else {
            split(x, y);
            int p = mintEdge[y];
            if (et[e] > et[p]) {
                cut(ex[p], n + p);
                cut(ey[p], n + p);
                link(x, n + e);
                link(y, n + e);
            }
        }
    }

    static void change(int e, int l) {
        splay(n + e);
        el[e] = l;
        up(n + e);
    }

    static int query(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) {
            return -1;
        }
        split(x, y);
        return sum[y];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Warmth1;
    cin >> C::n >> C::m;
    C::et[0] = C::INF;
    string op;
    int e, x, y, t, l;
    for (int i = 1; i <= C::m; i++) {
        cin >> op;
        if (op == "find") {
            cin >> e >> x >> y >> t >> l;
            e++;
            x++;
            y++;
            C::ex[e] = x;
            C::ey[e] = y;
            C::et[e] = t;
            C::el[e] = l;
            C::addEdge(e);
        } else if (op == "move") {
            cin >> x >> y;
            x++;
            y++;
            cout << C::query(x, y) << '\n';
        } else {
            cin >> e >> l;
            e++;
            C::change(e, l);
        }
    }
    return 0;
}
#endif
