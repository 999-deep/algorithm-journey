// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 数字序列（C++版）
// 给定一个长度为n的数组A，要求构造出一个长度为n的递增数组B
// 希望 |A[1] - B[1]| + |A[2] - B[2]| + ... + |A[n] - B[n]| 最小
// 打印这个最小值，然后打印数组B，如果有多个方案，只打印其中的一个
// 1 <= n <= 10^6
// 0 <= A[i] <= 2^32 - 1
// 测试链接 : https://www.luogu.com.cn/problem/P4331
// 原文件  ：src/class154/Code05_NumberSequence2.java
//            （原文件是这道题的 C++ 版，整段 C++ 代码以注释形式写在 Java 文件里）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_NumberSequence2.cpp -o Code05_NumberSequence2
// 提交洛谷时请把结构体名 Code05_NumberSequence2 改成 Main
// 说明    ：C++版本和java版本逻辑完全一样；原文件注释里的代码恢复成可编译实现，
//           只把 C 风格全局数组收进 struct。原版用 llabs 求绝对值。
// ============================================================
#include <algorithm>
#include <cstdlib>
#include <iostream>

// 保留原 Java 类名
struct Code05_NumberSequence2 {

    static const int MAXN = 1000001;

    static inline int n = 0;

    static inline long long arr[MAXN];

    static inline int ls[MAXN];

    static inline int rs[MAXN];

    static inline int dist[MAXN];

    static inline int fa[MAXN];

    static inline int from[MAXN];

    static inline int to[MAXN];

    static inline int siz[MAXN];

    static inline int stk[MAXN];

    static inline long long ans[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            ls[i] = rs[i] = dist[i] = 0;
            fa[i] = from[i] = to[i] = i;
            siz[i] = 1;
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
        if (arr[i] < arr[j]) {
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

    static long long compute() {
        int stackSize = 0;
        for (int i = 1, pre, cur, s; i <= n; i++) {
            while (stackSize > 0) {
                pre = find(stk[stackSize]);
                cur = find(i);
                if (arr[pre] <= arr[cur]) {
                    break;
                }
                s = siz[pre] + siz[cur];
                cur = merge(pre, cur);
                while (s > ((i - from[pre] + 1 + 1) / 2)) {
                    cur = pop(cur);
                    s--;
                }
                from[cur] = from[pre];
                to[cur] = i;
                siz[cur] = s;
                stackSize--;
            }
            stk[++stackSize] = i;
        }
        long long sum = 0;
        for (int i = 1, cur; i <= stackSize; i++) {
            cur = find(stk[i]);
            for (int j = from[cur]; j <= to[cur]; j++) {
                ans[j] = arr[cur];
                sum += llabs(ans[j] - arr[j]);
            }
        }
        return sum;
    }

    // 原 Java main 的逻辑
    static void solve() {
        std::cin >> n;
        prepare();
        long long x;
        for (int i = 1; i <= n; i++) {
            std::cin >> x;
            arr[i] = x - i;
        }
        long long res = compute();
        std::cout << res << "\n";
        for (int i = 1; i <= n; i++) {
            std::cout << ans[i] + i << (i == n ? '\n' : ' ');
        }
    }
};

#ifndef NO_MAIN
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Code05_NumberSequence2::solve();
    return 0;
}
#endif