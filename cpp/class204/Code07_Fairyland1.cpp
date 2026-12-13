// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code07_Fairyland1
// 题目：须臾幻境 · 洛谷 P5385（强制在线）
//   n 个点、m 条无向边，编号 1..m。每次询问 l r：
//   保留编号在 [l, r] 内的边，输出连通块数量。
//   参数按题面规则由上次答案加密得到（本题 t 控制）。
// 题目链接：https://www.luogu.com.cn/problem/P5385
// 原文件  ：src/class204/Code07_Fairyland1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Fairyland1.cpp -o Code07
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// 注意    ：可持久化线段树 MAXT 到 1e7，三个 4 字节数组约 120MB，
//           全部是全局/静态区，不会占栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 须臾幻境：LCT（边化点，维护最小边号）+ 可持久化线段树
// 对每个前缀 i，线段树上记录「生成森林」里保留了哪些边
// 询问 [l, r] 就是查 root[r] 版本里下标 >= l 的边数
// 连通块数 = n - 保留下来的边数

struct Code07_Fairyland1 {

    static const int MAXN = 300001;

    static const int MAXT = 10000001;

    static const int INF = 1000000001;

    inline static int n, m, q, t;

    inline static int eu[MAXN];
    inline static int ev[MAXN];

    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static bool rev[MAXN];
    inline static int sta[MAXN];

    // 原图的点x，在LCT中编号x，权值为INF，是无效值
    // 原图的边i，在LCT中编号n+i，权值为i，是边序号
    inline static int val[MAXN];

    // minv[x]表示以x为根的辅助splay，汇总最小的边序号
    inline static int minv[MAXN];

    // 可持久化线段树，记录每个生成的森林中，每条边是否存在
    inline static int root[MAXN];
    inline static int tl[MAXT];
    inline static int tr[MAXT];
    inline static int num[MAXT];
    inline static int cntt;

    static void up(int x) {
        minv[x] = min(val[x], min(minv[ls[x]], minv[rs[x]]));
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

    // 查询x到y路径上编号最小的边
    static int pathMin(int x, int y) {
        split(x, y);
        return minv[y];
    }

    static int add(int jobi, int jobv, int l, int r, int i) {
        int rt = ++cntt;
        tl[rt] = tl[i];
        tr[rt] = tr[i];
        num[rt] = num[i];
        if (l == r) {
            num[rt] += jobv;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                tl[rt] = add(jobi, jobv, l, mid, tl[i]);
            } else {
                tr[rt] = add(jobi, jobv, mid + 1, r, tr[i]);
            }
            num[rt] = num[tl[rt]] + num[tr[rt]];
        }
        return rt;
    }

    static int query(int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return num[i];
        }
        int ans = 0;
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            ans += query(jobl, jobr, l, mid, tl[i]);
        }
        if (jobr > mid) {
            ans += query(jobl, jobr, mid + 1, r, tr[i]);
        }
        return ans;
    }

    static void prepare() {
        for (int i = 0; i <= n; i++) {
            val[i] = minv[i] = INF;
        }
        for (int i = 1; i <= m; i++) {
            val[n + i] = minv[n + i] = i;
        }
        for (int i = 1; i <= m; i++) {
            int x = eu[i];
            int y = ev[i];
            root[i] = root[i - 1];
            if (x != y) {
                if (findroot(x) == findroot(y)) {
                    int e = pathMin(x, y);
                    cut(eu[e], n + e);
                    cut(ev[e], n + e);
                    root[i] = add(e, -1, 1, m, root[i]);
                }
                link(x, n + i);
                link(y, n + i);
                root[i] = add(i, 1, 1, m, root[i]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Fairyland1;
    cin >> C::n >> C::m >> C::q >> C::t;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::eu[i] >> C::ev[i];
    }
    C::prepare();
    for (int i = 1, lastAns = 0, l, r; i <= C::q; i++) {
        cin >> l >> r;
        if (C::t > 0) {
            l = (l + C::t * lastAns) % C::m + 1;
            r = (r + C::t * lastAns) % C::m + 1;
        }
        if (l > r) {
            int tmp = l;
            l = r;
            r = tmp;
        }
        lastAns = C::n - C::query(l, r, 1, C::m, C::root[r]);
        cout << lastAns << '\n';
    }
    return 0;
}
#endif