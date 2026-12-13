// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code02_NeverLand2
// 题目：永无乡（并查集 + 权值线段树合并 + 第 k 小）· 洛谷 P3224
//   1 <= n、m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3224
// 原文件  ：src/class181/Code02_NeverLand2.java（作者 C++ 版，整段以注释形式保存）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NeverLand2.cpp -o Code02_NeverLand2
// 说明    ：与 1 号文件逻辑完全一样，区别只在读入用 cin（作者原版写法）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_NeverLand2 {

    static const int MAXN = 100001;

    static const int MAXT = MAXN * 40;

    inline static int n, m, q;

    inline static int pos[MAXN];

    inline static int father[MAXN];

    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int siz[MAXT];
    inline static int cntt;

    static void up(int i) {
        siz[i] = siz[ls[i]] + siz[rs[i]];
    }

    static int add(int jobi, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = ++cntt;
        }
        if (l == r) {
            siz[rt]++;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = add(jobi, l, mid, ls[rt]);
            } else {
                rs[rt] = add(jobi, mid + 1, r, rs[rt]);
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
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2]);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2]);
            up(t1);
        }
        return t1;
    }

    static int query(int jobk, int l, int r, int i) {
        if (i == 0 || jobk > siz[i]) {
            return -1;
        }
        if (l == r) {
            return pos[l];
        }
        int mid = (l + r) >> 1;
        if (siz[ls[i]] >= jobk) {
            return query(jobk, l, mid, ls[i]);
        } else {
            return query(jobk - siz[ls[i]], mid + 1, r, rs[i]);
        }
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    static void Union(int x, int y) {
        int xfa = find(x);
        int yfa = find(y);
        if (xfa != yfa) {
            father[xfa] = yfa;
            root[yfa] = merge(1, n, root[yfa], root[xfa]);
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code02_NeverLand2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1, num; i <= C::n; i++) {
        cin >> num;
        C::pos[num] = i;
        C::father[i] = i;
        C::root[i] = C::add(num, 1, C::n, C::root[i]);
    }
    for (int i = 1, x, y; i <= C::m; i++) {
        cin >> x >> y;
        C::Union(x, y);
    }
    cin >> C::q;
    char op;
    int x, y, k;
    for (int i = 1; i <= C::q; i++) {
        cin >> op;
        if (op == 'B') {
            cin >> x >> y;
            C::Union(x, y);
        } else {
            cin >> x >> k;
            cout << C::query(k, 1, C::n, C::root[C::find(x)]) << '\n';
        }
    }
    return 0;
}
#endif
