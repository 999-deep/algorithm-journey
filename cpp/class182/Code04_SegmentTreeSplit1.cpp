// ============================================================
// 第 182 集 线段树的合并与分裂-下 · Code04_SegmentTreeSplit1
// 题目：P5494 【模板】线段树分裂（java 版对照）
//   数字范围 1~n，给定每种数字的个数，建立编号为 1 的可重集合，以后新集合的编号自增即可
//   接下来有 m 条操作，每条操作是如下五种类型中的一种
//   操作 0 x y z : x 号集合中，取出 [y, z] 范围上的所有数字，生成新的集合
//   操作 1 x y   : x 号集合与 y 号集合合并，以后 y 编号的集合不会使用了
//   操作 2 x y z : x 号集合中，加入 y 个数字 z
//   操作 3 x y z : x 号集合中，查询 [y, z] 范围上的数字个数
//   操作 4 x y   : x 号集合中，查询第 y 小的数字，不存在打印 -1
//   1 <= 所有数据 <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P5494
// 原文件  ：src/class182/Code04_SegmentTreeSplit1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SegmentTreeSplit1.cpp -o Code04_SegmentTreeSplit1
// 说明    ：ACM 模式；树上节点走 pool 回收，递归深度 O(log n)，默认栈够用。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_SegmentTreeSplit1 {

    static const int MAXN = 200001;
    static const int MAXT = MAXN * 10;

    inline static int n, m;

    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static long long sum[MAXT];
    inline static int version;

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
        sum[i] = 0;
    }

    static void up(int i) {
        sum[i] = (sum[ls[i]] + sum[rs[i]]);
    }

    static int add(int jobi, int jobv, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = newNode();
        }
        if (l == r) {
            sum[rt] += jobv;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = add(jobi, jobv, l, mid, ls[rt]);
            } else {
                rs[rt] = add(jobi, jobv, mid + 1, r, rs[rt]);
            }
            up(rt);
        }
        return rt;
    }

    static long long query(int jobl, int jobr, int l, int r, int i) {
        if (i == 0) {
            return 0;
        }
        if (jobl <= l && r <= jobr) {
            return sum[i];
        }
        int mid = (l + r) >> 1;
        long long ans = 0;
        if (jobl <= mid) {
            ans += query(jobl, jobr, l, mid, ls[i]);
        }
        if (jobr > mid) {
            ans += query(jobl, jobr, mid + 1, r, rs[i]);
        }
        return ans;
    }

    static int kth(long long jobk, int l, int r, int i) {
        if (i == 0) {
            return -1;
        }
        if (l == r) {
            return l;
        }
        int mid = (l + r) >> 1;
        if (sum[ls[i]] >= jobk) {
            return kth(jobk, l, mid, ls[i]);
        } else {
            return kth(jobk - sum[ls[i]], mid + 1, r, rs[i]);
        }
    }

    static int merge(int l, int r, int t1, int t2) {
        if (t1 == 0 || t2 == 0) {
            return t1 + t2;
        }
        if (l == r) {
            sum[t1] += sum[t2];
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
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_SegmentTreeSplit1;
    C::prepare();
    cin >> C::n >> C::m;
    C::version = 1;
    for (int i = 1, x; i <= C::n; i++) {
        cin >> x;
        C::root[C::version] = C::add(i, x, 1, C::n, C::root[1]);
    }
    for (int i = 1, op, x, y, z; i <= C::m; i++) {
        cin >> op;
        if (op == 0) {
            cin >> x >> y >> z;
            C::split(y, z, 1, C::n, C::root[x]);
            C::root[x] = C::tree1;
            C::root[++C::version] = C::tree2;
        } else if (op == 1) {
            cin >> x >> y;
            C::root[x] = C::merge(1, C::n, C::root[x], C::root[y]);
        } else if (op == 2) {
            cin >> x >> y >> z;
            C::root[x] = C::add(z, y, 1, C::n, C::root[x]);
        } else if (op == 3) {
            cin >> x >> y >> z;
            cout << C::query(y, z, 1, C::n, C::root[x]) << '\n';
        } else {
            cin >> x >> y;
            cout << C::kth(y, 1, C::n, C::root[x]) << '\n';
        }
    }
    return 0;
}
#endif
