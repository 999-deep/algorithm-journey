// ============================================================
// 第 202 集【挺难】动态树LCT · Code03_TrigeminalTree1
// 题目：三叉神经树 · 洛谷 P4332 [SHOI2014]
//   节点两类：细胞节点 1..n，信号节点 n+1..3n+1。
//   细胞节点固定三个儿子；信号节点是叶子，自带 0/1 值。
//   细胞节点的输出 = 三个儿子里占多数的那个值（1 多输 1，0 多输 0）。
//   每次把一个信号节点的值翻面，输出根节点(1 号)的新输出。
// 题目链接：https://www.luogu.com.cn/problem/P4332
// 原文件  ：src/class202/Code03_TrigeminalTree1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TrigeminalTree1.cpp -o Code03
// 说明    ：ACM 模式，提交时把类名改成 Main。本文件由 java 版逐行转写。
//            用 LCT 维护「从下往上第一个 cnt != 1 / != 2 的位置」，
//            一次翻转只需要把一段连续 cnt==1（或 ==2）整体平移。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_TrigeminalTree1 {

    static constexpr int MAXN = 500001;
    static constexpr int MAXT = MAXN * 3;

    inline static int n, q;

    // 原树的父节点
    inline static int parent[MAXT];

    // 拓扑排序，从下往上算出每个细胞节点的初始输出
    inline static int que[MAXT];
    inline static int degree[MAXN];

    // 辅助 splay
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    // cnt[i]：细胞节点 i 的儿子里输出为 1 的个数，范围 0~3
    inline static int cnt[MAXN];
    // sig[i]：信号节点 i 的值，范围 0~1
    inline static int sig[MAXT];

    // x 所在实链中，从下往上第一个 cnt != 1 的节点
    // 外部输入从 0 变 1 时，一路连续的 cnt == 1 都会变，最终停在 stop1[x]
    inline static int stop1[MAXN];

    // x 所在实链中，从下往上第一个 cnt != 2 的节点
    // 外部输入从 1 变 0 时，一路连续的 cnt == 2 都会变，最终停在 stop2[x]
    inline static int stop2[MAXN];

    // 本题没有左右孩子翻转，但有「传导状态翻转」的标记
    inline static bool tag[MAXN];
    inline static int sta[MAXN];

    // 1 号节点的输出
    inline static int ans;

    static void up(int x) {
        stop1[x] = stop1[rs[x]];
        if (stop1[x] == 0 && cnt[x] != 1) {
            stop1[x] = x;
        }
        if (stop1[x] == 0) {
            stop1[x] = stop1[ls[x]];
        }
        stop2[x] = stop2[rs[x]];
        if (stop2[x] == 0 && cnt[x] != 2) {
            stop2[x] = x;
        }
        if (stop2[x] == 0) {
            stop2[x] = stop2[ls[x]];
        }
    }

    // 传导状态翻转，只作用在连续传导段上
    // 要么连续一段全是 cnt == 1 变成 cnt == 2
    // 要么连续一段全是 cnt == 2 变成 cnt == 1
    // 只涉及这两种场景，不会有其他的 cnt 值，所以 ^3 正好互换 1 和 2
    static void effect(int x) {
        if (x != 0) {
            cnt[x] ^= 3;
            int tmp = stop1[x];
            stop1[x] = stop2[x];
            stop2[x] = tmp;
            tag[x] = !tag[x];
        }
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    static void down(int x) {
        if (tag[x]) {
            effect(ls[x]);
            effect(rs[x]);
            tag[x] = false;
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
        // 局部 siz 当栈顶指针用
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

    // 翻转信号节点 x，并把影响一路往上传
    static void change(int x) {
        sig[x] ^= 1;
        int delta = sig[x] == 1 ? 1 : -1;
        x = parent[x];
        access(x);
        splay(x);
        int stop = delta == 1 ? stop1[x] : stop2[x];
        if (stop != 0) {
            // 连续段 [stop 的下方 ..] 整体翻转，stop 自己的 cnt 加/减 1
            splay(stop);
            effect(rs[stop]);
            cnt[stop] += delta;
            up(stop);
        } else {
            // 整条实链都在传导，根的输出也跟着翻
            effect(x);
            ans ^= 1;
        }
    }

    // 细胞节点看儿子里 1 的个数，信号节点看自己的值
    static int get01(int x) {
        if (x <= n) {
            return cnt[x] <= 1 ? 0 : 1;
        } else {
            return sig[x];
        }
    }

    static void topo() {
        for (int i = 1; i <= n; i++) {
            degree[i] = 3;
        }
        int l = 1, r = 0;
        for (int i = n + 1; i <= 3 * n + 1; i++) {
            que[++r] = i;
        }
        while (l <= r) {
            int x = que[l++];
            if (x <= n) {
                up(x);
            }
            int p = parent[x];
            if (p != 0) {
                cnt[p] += get01(x);
                if (--degree[p] == 0) {
                    que[++r] = p;
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_TrigeminalTree1;
    cin >> C::n;
    for (int i = 1, x; i <= C::n; i++) {
        for (int j = 1; j <= 3; j++) {
            cin >> x;
            C::parent[x] = i;
            // 只有细胞儿子才进辅助 splay，信号叶子只挂在 parent 上
            if (x <= C::n) {
                C::fa[x] = i;
            }
        }
    }
    for (int i = C::n + 1; i <= 3 * C::n + 1; i++) {
        cin >> C::sig[i];
    }
    C::topo();
    C::ans = C::get01(1);
    cin >> C::q;
    for (int i = 1, x; i <= C::q; i++) {
        cin >> x;
        C::change(x);
        cout << C::ans << '\n';
    }
    return 0;
}
#endif