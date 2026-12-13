// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code05_MinimizeInversion1
// 题目：最小化逆序对（线段树合并，边合并边统计跨树逆序对）· 洛谷 P3521 / POI2011 ROT
//   满二叉树 n 个叶子，权值是 1..n 的排列；输入按先序给出每棵子树
//   x != 0 表示叶子、权值为 x；x == 0 表示非叶子，先左子树后右子树
//   可以任意交换某些节点的左右子树，让先序遍历得到的叶子序列逆序对最少
//   打印最少逆序对数量
//   2 <= n <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3521
// 原文件  ：src/class181/Code05_MinimizeInversion1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code05_MinimizeInversion1.cpp
// 说明    ：ACM 模式，提交时把类名改成 Main。与 2 号文件逻辑一致，区别只是 no/yes
//           用全局变量、合并写在 dfs 里，输入走 FastReader。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最小化逆序对
// 每棵子树先建一棵权值线段树（叶子一个数、内点合并左右孩子的树），
// 合并左右孩子的时候：
//   no  = 不交换产生的跨树逆序对数 = sum siz[右孩子的大值] * siz[左孩子的小值]
//   yes = 交换产生的跨树逆序对数   = sum siz[右孩子的小值] * siz[左孩子的大值]
// 两种选择互不影响子树的内部答案，所以 ans += min(no, yes) 逐层贪心即可。
struct Code05_MinimizeInversion1 {

    static const int MAXN = 200001;

    static const int MAXT = MAXN * 50;

    inline static int n;

    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int siz[MAXT];
    inline static int cntt;

    inline static long long ans;
    inline static int no, yes;

    static void up(int i) {
        siz[i] = siz[ls[i]] + siz[rs[i]];
    }

    static int add(int l, int r, int jobi) {
        int rt = ++cntt;
        if (l == r) {
            siz[rt] = 1;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = add(l, mid, jobi);
            } else {
                rs[rt] = add(mid + 1, r, jobi);
            }
            up(rt);
        }
        return rt;
    }

    static int merge(int l, int r, int t1, int t2) {
        if (t1 == 0 || t2 == 0) {
            return t1 + t2;
        }
        if (l == r) {
            siz[t1] += siz[t2];
        } else {
            // t1 在左、t2 在右，跨树逆序对就是不交换时左树大值 × 右树小值
            no += siz[rs[t1]] * siz[ls[t2]];
            yes += siz[rs[t2]] * siz[ls[t1]];
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2]);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2]);
            up(t1);
        }
        return t1;
    }

    // 按先序读入并返回这棵子树的根
    static int build() {
        int x;
        scanf("%d", &x);
        if (x != 0) {
            return add(1, n, x);
        }
        int l = build();
        int r = build();
        no = 0;
        yes = 0;
        int rt = merge(1, n, l, r);
        ans += min(no, yes);
        return rt;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code05_MinimizeInversion1;
    scanf("%d", &C::n);
    C::ans = 0;
    C::no = 0;
    C::yes = 0;
    C::build();
    printf("%lld\n", C::ans);
    return 0;
}
#endif
