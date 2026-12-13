// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 派遣（C++版）
// 一共有n个忍者，每个忍者有上级编号、工资、能力，三个属性
// 输入保证，任何忍者的上级编号 < 这名忍者的编号，1号忍者是整棵忍者树的头
// 你一共有m的预算，可以在忍者树上随意选一棵子树，然后在这棵子树上挑选忍者
// 你选择某棵子树之后，不一定要选子树头的忍者，只要不超过m的预算，可以随意选择子树上的忍者
// 最终收益 = 雇佣人数 * 子树头忍者的能力，返回能取得的最大收益是多少
// 1 <= n <= 10^5           1 <= m <= 10^9
// 1 <= 每个忍者工资 <= m     1 <= 每个忍者领导力 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P1552
// 原文件  ：src/class154/Code04_Dispatch2.java
//            （原文件是这道题的 C++ 版，整段 C++ 代码以注释形式写在 Java 文件里）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Dispatch2.cpp -o Code04_Dispatch2
// 提交洛谷时请把结构体名 Code04_Dispatch2 改成 Main
// 说明    ：C++版本和java版本逻辑完全一样；原文件注释里的代码恢复成可编译实现，
//           只把 C 风格全局数组收进 struct。原版数组名 siz 保留。
// ============================================================
#include <algorithm>
#include <iostream>

// 保留原 Java 类名
struct Code04_Dispatch2 {

    static const int MAXN = 100001;

    static inline int n = 0;
    static inline int m = 0;

    static inline int leader[MAXN];

    static inline long long cost[MAXN];

    static inline long long ability[MAXN];

    static inline int ls[MAXN];

    static inline int rs[MAXN];

    static inline int dist[MAXN];

    static inline int fa[MAXN];

    static inline int siz[MAXN];

    static inline long long sum[MAXN];

    static int find(int i) {
        return fa[i] = (fa[i] == i ? i : find(fa[i]));
    }

    static int merge(int i, int j) {
        if (i == 0 || j == 0) {
            return i + j;
        }
        if (cost[i] < cost[j]) {
            std::swap(i, j);
        }
        rs[i] = merge(rs[i], j);
        if (dist[ls[i]] < dist[rs[i]]) {
            std::swap(ls[i], rs[i]);
        }
        dist[i] = dist[rs[i]] + 1;
        fa[ls[i]] = fa[rs[i]] = i;
        return i;
    }

    static int pop(int i) {
        fa[ls[i]] = ls[i];
        fa[rs[i]] = rs[i];
        fa[i] = merge(ls[i], rs[i]);
        ls[i] = rs[i] = dist[i] = 0;
        return fa[i];
    }

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            ls[i] = rs[i] = dist[i] = 0;
            siz[i] = 1;
            sum[i] = cost[i];
            fa[i] = i;
        }
    }

    static long long compute() {
        long long ans = 0;
        int p, psize, h, hsize;
        long long hsum, psum;
        for (int i = n; i >= 1; i--) {
            h = find(i);
            hsize = siz[h];
            hsum = sum[h];
            while (hsum > m) {
                pop(h);
                hsize--;
                hsum -= cost[h];
                h = find(i);
            }
            ans = std::max(ans, (long long)hsize * ability[i]);
            if (i > 1) {
                p = find(leader[i]);
                psize = siz[p];
                psum = sum[p];
                fa[p] = fa[h] = merge(p, h);
                siz[fa[p]] = psize + hsize;
                sum[fa[p]] = psum + hsum;
            }
        }
        return ans;
    }

    // 原 Java main 的逻辑
    static void solve() {
        std::cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            std::cin >> leader[i] >> cost[i] >> ability[i];
        }
        prepare();
        std::cout << compute() << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Code04_Dispatch2::solve();
    return 0;
}
#endif