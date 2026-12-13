// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 左偏树模版题2，数据量增强（C++版）
// 依次给定n个非负数字，表示有n个小根堆，每个堆只有一个数
// 实现如下两种操作，操作一共调用m次
// M x y : 第x个数字所在的堆和第y个数字所在的堆合并
//         如果两个数字已经在一个堆或者某个数字已经删除，不进行合并
// K x   : 打印第x个数字所在堆的最小值，并且在堆里删掉这个最小值
//         如果第x个数字已经被删除，也就是找不到所在的堆，打印0
//         若有多个最小值，优先删除编号小的
// 1 <= n <= 10^6
// 1 <= m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P2713
// 原文件  ：src/class154/Code01_LeftistTree4.java
//            （原文件是这道题的 C++ 版，整段 C++ 代码以注释形式写在 Java 文件里）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LeftistTree4.cpp -o Code01_LeftistTree4
// 提交洛谷时请把结构体名 Code01_LeftistTree4 改成 Main
// 说明    ：C++版本和java版本逻辑完全一样；原文件注释里的代码恢复成可编译实现，
//           只把 C 风格全局数组收进 struct。原版用 cin 读 10^6 个数字，
//           这里保留 ios::sync_with_stdio(false) 的写法。
// ============================================================
#include <algorithm>
#include <iostream>
#include <string>

// 保留原 Java 类名
struct Code01_LeftistTree4 {

    static const int MAXN = 1000001;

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
        if (num[i] > num[j] || (num[i] == num[j] && i > j)) {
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

    // 原 Java main 的逻辑
    static void solve() {
        std::cin >> n;
        prepare();
        for (int i = 1; i <= n; i++) {
            std::cin >> num[i];
        }
        std::cin >> m;
        for (int i = 1; i <= m; i++) {
            std::string op;
            std::cin >> op;
            if (op == "M") {
                int x, y;
                std::cin >> x >> y;
                if (num[x] != -1 && num[y] != -1) {
                    int l = find(x);
                    int r = find(y);
                    if (l != r) {
                        merge(l, r);
                    }
                }
            } else {
                int x;
                std::cin >> x;
                if (num[x] == -1) {
                    std::cout << 0 << "\n";
                } else {
                    int ans = find(x);
                    std::cout << num[ans] << "\n";
                    pop(ans);
                    num[ans] = -1;
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Code01_LeftistTree4::solve();
    return 0;
}
#endif