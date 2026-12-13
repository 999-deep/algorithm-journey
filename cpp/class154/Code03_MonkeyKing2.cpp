// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 猴王（C++版）
// 给定n只猴子的战斗力，一开始每个猴子都是独立的阵营
// 一共有m次冲突，每次冲突给定两只猴子的编号x、y
// 如果x和y在同一阵营，这次冲突停止，打印-1
// 如果x和y在不同阵营，x所在阵营的最强猴子会和y所在阵营的最强猴子进行打斗
// 打斗的结果是，两个各自阵营的最强猴子，战斗力都减半，向下取整，其他猴子战力不变
// 然后两个阵营合并，打印合并后的阵营最大战斗力
// 题目可能有多组数据，需要监控输入流直到结束
// 1 <= n, m <= 10^5
// 0 <= 猴子战斗力 <= 32768
// 测试链接 : https://www.luogu.com.cn/problem/P1456
// 原文件  ：src/class154/Code03_MonkeyKing2.java
//            （原文件是这道题的 C++ 版，整段 C++ 代码以注释形式写在 Java 文件里）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MonkeyKing2.cpp -o Code03_MonkeyKing2
// 提交洛谷时请把结构体名 Code03_MonkeyKing2 改成 Main
// 说明    ：C++版本和java版本逻辑完全一样；原文件注释里的代码恢复成可编译实现，
//           只把 C 风格全局数组收进 struct。
// ============================================================
#include <algorithm>
#include <iostream>

// 保留原 Java 类名
struct Code03_MonkeyKing2 {

    static const int MAXN = 100001;

    static inline int n = 0;
    static inline int m = 0;

    static inline int num[MAXN];

    static inline int ls[MAXN];

    static inline int rs[MAXN];

    static inline int dist[MAXN];

    static inline int fa[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            ls[i] = rs[i] = dist[i] = 0;
            fa[i] = i;
        }
    }

    static int find(int i) {
        fa[i] = fa[i] == i ? i : find(fa[i]);
        return fa[i];
    }

    static int merge(int i, int j) {
        if (i == 0 || j == 0) {
            return i + j;
        }
        if (num[i] < num[j]) {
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

    static int fight(int x, int y) {
        int a = find(x);
        int b = find(y);
        if (a == b) {
            return -1;
        }
        int l = pop(a);
        int r = pop(b);
        num[a] /= 2;
        num[b] /= 2;
        fa[a] = fa[b] = fa[l] = fa[r] = merge(merge(l, a), merge(r, b));
        return num[fa[a]];
    }

    // 原 Java main 的逻辑
    static void solve() {
        while (std::cin >> n) {
            prepare();
            for (int i = 1; i <= n; i++) {
                std::cin >> num[i];
            }
            std::cin >> m;
            for (int i = 1; i <= m; i++) {
                int x, y;
                std::cin >> x >> y;
                std::cout << fight(x, y) << "\n";
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Code03_MonkeyKing2::solve();
    return 0;
}
#endif