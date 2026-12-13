// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 猴王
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
// 原文件  ：src/class154/Code03_MonkeyKing1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MonkeyKing1.cpp -o Code03_MonkeyKing1
// 提交洛谷时请把结构体名 Code03_MonkeyKing1 改成 Main
// 说明    ：init 角色由原 Java 的 prepare() 承担，每组数据开始前调用一次。
//           原 Java 用 StreamTokenizer 读到 EOF 为止，C++ 用 while (cin >> n) 等价实现。
// ============================================================
#include <iostream>

struct Code03_MonkeyKing1 {

    static const int MAXN = 100001;

    static inline int n = 0;
    static inline int m = 0;

    static inline int num[MAXN];

    static inline int left[MAXN];

    static inline int right[MAXN];

    static inline int dist[MAXN];

    static inline int father[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            left[i] = right[i] = dist[i] = 0;
            father[i] = i;
        }
    }

    static int find(int i) {
        father[i] = father[i] == i ? i : find(father[i]);
        return father[i];
    }

    static int merge(int i, int j) {
        if (i == 0 || j == 0) {
            return i + j;
        }
        int tmp;
        // 维护大根堆
        if (num[i] < num[j]) {
            tmp = i;
            i = j;
            j = tmp;
        }
        right[i] = merge(right[i], j);
        if (dist[left[i]] < dist[right[i]]) {
            tmp = left[i];
            left[i] = right[i];
            right[i] = tmp;
        }
        dist[i] = dist[right[i]] + 1;
        father[left[i]] = father[right[i]] = i;
        return i;
    }

    static int pop(int i) {
        father[left[i]] = left[i];
        father[right[i]] = right[i];
        father[i] = merge(left[i], right[i]);
        left[i] = right[i] = dist[i] = 0;
        return father[i];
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
        father[a] = father[b] = father[l] = father[r] = merge(merge(l, a), merge(r, b));
        return num[father[a]];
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
    Code03_MonkeyKing1::solve();
    return 0;
}
#endif