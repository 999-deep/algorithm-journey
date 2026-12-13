// ============================================================
// 第 052 集【必备】单调栈-上  ·  Code01_LeftRightLess
// 题目：每个位置左右两侧离它最近且严格小于它的位置
//   给定可能含重复值的数组，对每个 i 求左边、右边最近的且值 < arr[i] 的下标，
//   不存在输出 -1，下标从 0 开始。
// 题目链接：https://www.nowcoder.com/practice/2a2c00e7a88a498693568cef63a4b7bb
// 原文件  ：src/class052/Code01_LeftRightLess.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LeftRightLess.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_LeftRightLess {

    static const int MAXN = 1000001;

    inline static int arr[MAXN];
    inline static int stack[MAXN];
    inline static int ans[MAXN][2];
    inline static int n, r;

    // 原方法，保留方法名和变量名
    static void compute() {
        r = 0;
        int cur;
        // 遍历阶段
        for (int i = 0; i < n; i++) {
            // i -> arr[i]
            while (r > 0 && arr[stack[r - 1]] >= arr[i]) {
                cur = stack[--r];
                // cur当前弹出的位置，左边最近且小
                ans[cur][0] = r > 0 ? stack[r - 1] : -1;
                ans[cur][1] = i;
            }
            stack[r++] = i;
        }
        // 清算阶段
        while (r > 0) {
            cur = stack[--r];
            ans[cur][0] = r > 0 ? stack[r - 1] : -1;
            ans[cur][1] = -1;
        }
        // 修正阶段
        // 左侧的答案不需要修正一定是正确的，只有右侧答案需要修正
        // 从右往左修正，n-1位置的右侧答案一定是-1，不需要修正
        for (int i = n - 2; i >= 0; i--) {
            if (ans[i][1] != -1 && arr[ans[i][1]] == arr[i]) {
                ans[i][1] = ans[ans[i][1]][1];
            }
        }
    }

    // 快速读入，替代原 java 的 StreamTokenizer；读到 EOF 返回 false
    static bool nextInt(int &x) {
        int c = getchar();
        if (c == EOF) return false;
        while (c != EOF && (c < '0' || c > '9') && c != '-') c = getchar();
        if (c == EOF) return false;
        int sign = 1;
        if (c == '-') { sign = -1; c = getchar(); }
        int val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = getchar(); }
        x = val * sign;
        return true;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 是 while (in.nextToken() != TT_EOF)，也就是多组数据一直读到文件尾
    while (Code01_LeftRightLess::nextInt(Code01_LeftRightLess::n)) {
        for (int i = 0; i < Code01_LeftRightLess::n; i++) {
            Code01_LeftRightLess::nextInt(Code01_LeftRightLess::arr[i]);
        }
        Code01_LeftRightLess::compute();
        for (int i = 0; i < Code01_LeftRightLess::n; i++) {
            printf("%d %d\n", Code01_LeftRightLess::ans[i][0], Code01_LeftRightLess::ans[i][1]);
        }
    }
    return 0;
}
#endif