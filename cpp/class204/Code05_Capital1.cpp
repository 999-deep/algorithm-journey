// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code05_Capital1
// 题目：首都 · 洛谷 P4299
//   初始 n 个互不连通的点，m 条操作：
//     A x y : 在 x、y 之间连边（保证此前不连通）
//     Q x   : 打印 x 所在连通块的重心编号
//     Xor   : 打印当前所有连通块重心编号的异或和
//   重心 = 到其他点距离总和最小的点；多个重心时取编号最小的。
// 题目链接：https://www.luogu.com.cn/problem/P4299
// 原文件  ：src/class204/Code05_Capital1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Capital1.cpp -o Code05
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 首都：LCT + 并查集找新重心
// 并查集的代表节点就是该连通块的重心
// 合并时新重心一定在「两个旧重心之间的路径」上，在这条路径上二分

struct Code05_Capital1 {

    static const int MAXN = 100001;

    inline static int n, m;

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // 并查集维护连通性，连通块的代表节点就是连通块的重心
    inline static int father[MAXN];

    inline static int vir[MAXN];
    inline static int sum[MAXN];

    inline static int xorsum;

    // 查询x所在连通块当前的重心
    static int find(int x) {
        if (x != father[x]) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    static void up(int x) {
        sum[x] = sum[ls[x]] + sum[rs[x]] + vir[x] + 1;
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
            vir[x] += sum[rs[x]];
            vir[x] -= sum[y];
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
            access(y);
            splay(y);
            fa[x] = y;
            vir[y] += sum[x];
            up(y);
        }
    }

    // 根据两个旧重心a和b，寻找并返回新重心
    static int newCenter(int a, int b) {
        // 打通两个旧重心的路径，新重心一定在这条路径上
        split(a, b);
        int half = sum[b] >> 1;
        int lpass = 0;
        int rpass = 0;
        int ans = n + 1;
        int cur = b;
        while (cur != 0) {
            // 先要处理翻转标记，才能正确的向左或者向右移动
            down(cur);
            int lsiz = sum[ls[cur]] + lpass;
            int rsiz = sum[rs[cur]] + rpass;
            // 课上重点讲解了，只需要检查路径的两个方向的子树即可
            if (lsiz <= half && rsiz <= half) {
                ans = min(ans, cur);
            }
            // 向节点数量较多的一侧移动
            if (lsiz < rsiz) {
                lpass += sum[ls[cur]] + vir[cur] + 1;
                cur = rs[cur];
            } else {
                rpass += sum[rs[cur]] + vir[cur] + 1;
                cur = ls[cur];
            }
        }
        // 新重心旋转上去，保证平衡性
        splay(ans);
        return ans;
    }

    static void road(int x, int y) {
        int a = find(x);
        int b = find(y);
        link(x, y);
        int cur = newCenter(a, b);
        father[cur] = father[a] = father[b] = cur;
        xorsum ^= a ^ b ^ cur;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Capital1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        C::sum[i] = 1;
        C::father[i] = i;
        C::xorsum ^= i;
    }
    string op;
    int x, y;
    for (int i = 1; i <= C::m; i++) {
        cin >> op;
        if (op == "A") {
            cin >> x >> y;
            C::road(x, y);
        } else if (op == "Q") {
            cin >> x;
            cout << C::find(x) << '\n';
        } else {
            cout << C::xorsum << '\n';
        }
    }
    return 0;
}
#endif