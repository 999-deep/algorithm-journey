// ============================================================
// 第 182 集 线段树的合并与分裂-下 · Code05_MassChangeQueries1
// 题目：CF911G Mass Change Queries（值域分裂 + 按值建位置线段树，java 版对照）
//   给定一个长度为 n 的数组 arr，接下来有 q 条操作，格式如下
//   操作 l r x y : arr[l..r] 范围上，所有数字 x 改成数字 y
//   所有操作做完之后，从左到右打印 arr 中的值
//   1 <= n、q <= 2 * 10^5，1 <= arr[i]、x、y <= 100
// 题目链接：https://www.luogu.com.cn/problem/CF911G
//          https://codeforces.com/problemset/problem/911/G
// 原文件  ：src/class182/Code05_MassChangeQueries1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MassChangeQueries1.cpp -o Code05_MassChangeQueries1
// 说明    ：ACM 模式；每个值 1~100 建一棵位置线段树，树上节点走 pool 回收。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_MassChangeQueries1 {

    static const int MAXN = 200001;
    static const int MAXT = MAXN * 10;
    static const int MAXV = 100;

    inline static int n, q;
    inline static int arr[MAXN];

    inline static int root[MAXV + 1];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static bool status[MAXT];

    inline static int pool[MAXT];
    inline static int top;

    static void prepare() {
        top = 0;
        for (int i = 1; i < MAXT; i++) {
            pool[++top] = i;
        }
    }

    static int newNode() {
        return pool[top--];
    }

    static void del(int i) {
        pool[++top] = i;
        ls[i] = 0;
        rs[i] = 0;
        status[i] = false;
    }

    static void up(int i) {
        status[i] = status[ls[i]] | status[rs[i]];
    }

    static int insert(int jobi, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = newNode();
        }
        if (l == r) {
            status[rt] = true;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = insert(jobi, l, mid, ls[rt]);
            } else {
                rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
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
            status[t1] |= status[t2];
        } else {
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2]);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2]);
            up(t1);
        }
        del(t2);
        return t1;
    }

    inline static int tree1, tree2;

    static void split(int jobl, int jobr, int l, int r, int t1) {
        if (t1 == 0) {
            tree1 = t1;
            tree2 = 0;
            return;
        }
        if (jobl <= l && r <= jobr) {
            tree1 = 0;
            tree2 = t1;
            return;
        }
        int t2 = newNode();
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            split(jobl, jobr, l, mid, ls[t1]);
            ls[t1] = tree1;
            ls[t2] = tree2;
        }
        if (jobr > mid) {
            split(jobl, jobr, mid + 1, r, rs[t1]);
            rs[t1] = tree1;
            rs[t2] = tree2;
        }
        up(t1);
        up(t2);
        tree1 = t1;
        tree2 = t2;
    }

    static void dfs(int val, int l, int r, int i) {
        if (i == 0 || !status[i]) {
            return;
        }
        if (l == r) {
            arr[l] = val;
        } else {
            int mid = (l + r) >> 1;
            dfs(val, l, mid, ls[i]);
            dfs(val, mid + 1, r, rs[i]);
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_MassChangeQueries1;
    C::prepare();
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::n; i++) {
        C::root[C::arr[i]] = C::insert(i, 1, C::n, C::root[C::arr[i]]);
    }
    cin >> C::q;
    for (int i = 1, l, r, x, y; i <= C::q; i++) {
        cin >> l >> r >> x >> y;
        C::split(l, r, 1, C::n, C::root[x]);
        C::root[x] = C::tree1;
        C::root[y] = C::merge(1, C::n, C::root[y], C::tree2);
    }
    for (int v = 1; v <= C::MAXV; v++) {
        C::dfs(v, 1, C::n, C::root[v]);
    }
    for (int i = 1; i <= C::n; i++) {
        cout << C::arr[i] << ' ';
    }
    return 0;
}
#endif
