// ============================================================
// 第 197 集【挺难】2-SAT与优化建图的更多题目  ·  Code05_Boolean1
// 题目：布尔（洛谷 P7843）
//    n 个 0/1 变量，m 条「等价式限制」u x v y：
//      若 u 取 x 则 v 取 y，且反之（两边互相蕴含，即 u=x 与 v=y 等价）。
//    区间 [a,b] 合法 = 区间内所有限制同时成立有解（2-SAT 不矛盾）。
//    q 次询问 [l,r]：把限制区间最少分成几段连续区间、每段都合法；做不到输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P7843
// 原文件  ：src/class197/Code05_Boolean1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Boolean1.cpp -o Code05
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//          「带撤销的并查集 + 整体二分」求 first[i]：
//            first[i] = 从 i 开始往右加限制、第一次矛盾的位置；
//          再对 first 建倍增表 st[i][p]（2^p 段能跳多远），
//          询问就每次跳最大的合法 2^p 段，答案 = 跳的次数 + 1。
//          java 的方法名 union 在 C++ 是关键字，改名为 Union（作者 C++ 版也是这么改的）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Boolean1 {

    static const int MAXN = 200001;
    static const int MAXM = 600001;
    static const int MAXP = 20;

    inline static int n, m, q;

    // 错误计数：限制自己和自己矛盾（u == v 但 x != y）
    inline static int error[MAXM];

    // 决定编号（已经 +n 编码：取 true 的结点）
    inline static int u[MAXM];
    inline static int v[MAXM];

    // 可撤销并查集
    inline static int fa[MAXN];
    inline static int siz[MAXN];
    inline static int rollback[MAXN][2];
    inline static int opsize;

    // first[i] = 从 i 位置开始，向右不停添加限制，首次违规的位置
    inline static int first[MAXM];

    // st[i][p] = 从 i 开始，允许拆成 2^p 个连续合法区间，往右能到什么位置
    inline static int st[MAXM + 1][MAXP];

    static int find(int i) {
        while (i != fa[i]) {
            i = fa[i];
        }
        return i;
    }

    // 与 java 的 union 同名方法（C++ 里 union 是关键字，只能改名）
    static void Union(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            if (siz[fx] < siz[fy]) {
                int tmp = fx;
                fx = fy;
                fy = tmp;
            }
            fa[fy] = fx;
            siz[fx] += siz[fy];
            rollback[++opsize][0] = fx;
            rollback[opsize][1] = fy;
        }
    }

    static void undo(int oldsiz) {
        while (opsize > oldsiz) {
            int fx = rollback[opsize][0];
            int fy = rollback[opsize--][1];
            fa[fy] = fy;
            siz[fx] -= siz[fy];
        }
    }

    static int other(int x) {
        return x <= n ? x + n : x - n;
    }

    static bool conflict(int x) {
        return find(x) == find(other(x));
    }

    // 整体二分，计算每个位置 i 的 first[i] 信息
    // 递归深度 O(log m)，安全
    static void compute(int ql, int qr, int vl, int vr) {
        if (ql > qr) {
            return;
        }
        if (vl == vr) {
            for (int i = ql; i <= qr; i++) {
                first[i] = vl;
            }
            return;
        }
        int mid = (vl + vr) >> 1;
        int backup1 = opsize;
        bool bad = false;
        // 先把 [qr+1, mid] 这段全加上，看会不会爆
        for (int i = max(qr + 1, vl); i <= mid; i++) {
            Union(u[i], v[i]);
            Union(other(u[i]), other(v[i]));
            if (conflict(u[i])) {
                bad = true;
                break;
            }
        }
        if (bad) {
            undo(backup1);
            compute(ql, qr, vl, mid);
        } else {
            int backup2 = opsize;
            int split = min(qr, mid);
            // 从右往左加，找到第一个矛盾点 split
            for (; split >= ql; split--) {
                Union(u[split], v[split]);
                Union(other(u[split]), other(v[split]));
                if (conflict(u[split])) {
                    break;
                }
            }
            undo(backup2);
            compute(split + 1, qr, mid + 1, vr);
            undo(backup1);
            for (int i = split + 1; i <= qr && i < vl; i++) {
                Union(u[i], v[i]);
                Union(other(u[i]), other(v[i]));
            }
            compute(ql, split, vl, mid);
        }
    }

    static void buildst() {
        opsize = 0;
        for (int i = 1; i <= n << 1; i++) {
            fa[i] = i;
            siz[i] = 1;
        }
        compute(1, m, 1, m + 1);
        for (int p = 0; p < MAXP; p++) {
            st[m + 1][p] = m + 1;
        }
        for (int i = m; i >= 1; i--) {
            st[i][0] = first[i];
            for (int p = 1; p < MAXP; p++) {
                st[i][p] = st[st[i][p - 1]][p - 1];
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Boolean1;
    cin >> C::n >> C::m >> C::q;
    for (int i = 1, x, y; i <= C::m; i++) {
        cin >> C::u[i] >> x >> C::v[i] >> y;
        // u 和 v 是同一个点却要求不同取值 => 这条限制自相矛盾
        C::error[i] = C::u[i] == C::v[i] && x != y ? 1 : 0;
        C::u[i] = x == 0 ? C::u[i] : (C::u[i] + C::n);
        C::v[i] = y == 0 ? C::v[i] : (C::v[i] + C::n);
    }
    C::buildst();
    for (int i = 1; i <= C::m; i++) {
        C::error[i] += C::error[i - 1];
    }
    for (int i = 1, l, r; i <= C::q; i++) {
        cin >> l >> r;
        if (C::error[r] - C::error[l - 1] > 0) {
            cout << -1 << "\n";
        } else {
            int ans = 0;
            // 从大段往小段贪心跳
            for (int p = C::MAXP - 1; p >= 0; p--) {
                if (C::st[l][p] <= r) {
                    l = C::st[l][p];
                    ans += 1 << p;
                }
            }
            ans++;
            cout << ans << "\n";
        }
    }
    return 0;
}
#endif