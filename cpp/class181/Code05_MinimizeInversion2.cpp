// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code05_MinimizeInversion2
// 题目：最小化逆序对（线段树合并，边合并边统计跨树逆序对）· 洛谷 P3521 / POI2011 ROT
//   2 <= n <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3521
// 原文件  ：src/class181/Code05_MinimizeInversion2.java（作者 C++ 版，整段以注释形式保存）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code05_MinimizeInversion2.cpp
// 说明    ：与 1 号文件逻辑一致，no/yes 改成 merge 的局部变量（引用传参），
//           输入用 cin，合并后直接返回 min。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_MinimizeInversion2 {

    static const int MAXN = 200001;

    static const int MAXT = MAXN * 50;

    inline static int n;

    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int siz[MAXT];
    inline static int cntt;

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

    static int merge(int l, int r, int t1, int t2, long long& no, long long& yes) {
        if (t1 == 0 || t2 == 0) {
            return t1 + t2;
        }
        if (l == r) {
            siz[t1] += siz[t2];
            return t1;
        }
        no += 1LL * siz[rs[t1]] * siz[ls[t2]];
        yes += 1LL * siz[rs[t2]] * siz[ls[t1]];
        int mid = (l + r) >> 1;
        ls[t1] = merge(l, mid, ls[t1], ls[t2], no, yes);
        rs[t1] = merge(mid + 1, r, rs[t1], rs[t2], no, yes);
        up(t1);
        return t1;
    }

    static int build(long long& total) {
        int x;
        cin >> x;
        if (x != 0) {
            return add(1, n, x);
        }
        int l = build(total);
        int r = build(total);
        long long no = 0, yes = 0;
        int rt = merge(1, n, l, r, no, yes);
        total += min(no, yes);
        return rt;
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code05_MinimizeInversion2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n;
    long long ans = 0;
    C::build(ans);
    cout << ans << '\n';
    return 0;
}
#endif
