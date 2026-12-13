// ============================================================
// 第 040 集【必备】N皇后问题-重点是位运算的版本  ·  NQueens
// 题目：N 皇后问题 II（统计解的个数）
//   n 皇后摆在 n×n 棋盘上，任意两个不同行、不同列、不同对角线，求方案数。
// 题目链接：https://leetcode.cn/problems/n-queens-ii/
// 原文件  ：src/class040/NQueens.java
// 编译    ：g++ -std=c++17 -O2 -Wall NQueens.cpp -o NQueens
// 说明    ：LeetCode 模式。文件里只有两个实现 `totalNQueens1` / `totalNQueens2`（都不是
//            `Solution` 的成员），提交时把选定的那个包成 `Solution::totalNQueens(int n)`、
//            删掉本地 `main` 即可；本地 `main` 保留用于计时调试。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 提交 LeetCode 时把下面的 struct 名 NQueens 改成 Solution 即可
struct NQueens {

    // 用数组表示路径实现的N皇后问题，不推荐
    static int totalNQueens1(int n) {
        if (n < 1) {
            return 0;
        }
        // 原 java：new int[n]，这里用 vector 等价，下标 0...n-1 存每一行的列号
        vector<int> path(n, 0);
        return f1(0, path, n);
    }

    // i : 当前来到的行
    // path : 0...i-1行的皇后，都摆在了哪些列
    // n : 是几皇后问题
    // 返回 : 0...i-1行已经摆完了，i....n-1行可以去尝试的情况下还能找到几种有效的方法
    static int f1(int i, vector<int>& path, int n) {
        if (i == n) {
            return 1;
        }
        int ans = 0;
        // 0 1 2 3 .. n-1
        // i j
        for (int j = 0; j < n; j++) {
            if (check(path, i, j)) {
                path[i] = j;
                ans += f1(i + 1, path, n);
            }
        }
        return ans;
    }

    // 当前在i行、j列的位置，摆了一个皇后
    // 0...i-1行的皇后状况，path[0...i-1]
    // 返回会不会冲突，不会冲突，有效！true
    // 会冲突，无效，返回false
    static bool check(vector<int>& path, int i, int j) {
        // 当前 i
        // 当列 j
        for (int k = 0; k < i; k++) {
            // 0...i-1
            // 之前行 : k
            // 之前列 : path[k]
            if (j == path[k] || abs(i - k) == abs(j - path[k])) {
                return false;
            }
        }
        return true;
    }

    // 用位信息表示路径实现的N皇后问题，推荐
    static int totalNQueens2(int n) {
        if (n < 1) {
            return 0;
        }
        // n = 5
        // 1 << 5 = 0...100000 - 1
        // limit  = 0...011111;
        // n = 7
        // limit  = 0...01111111;
        // 注意：这里用 int 的位信息装列，n 最大到 30~31，再大就装不下了
        int limit = (1 << n) - 1;
        return f2(limit, 0, 0, 0);
    }

    // limit : 当前是几皇后问题
    // 之前皇后的列影响：col
    // 之前皇后的右上 -> 左下对角线影响：left
    // 之前皇后的左上 -> 右下对角线影响：right
    static int f2(int limit, int col, int left, int right) {
        if (col == limit) {
            // 所有皇后放完了！
            return 1;
        }
        // 总限制
        int ban = col | left | right;
        // ~ban : 1可放皇后，0不能放
        int candidate = limit & (~ban);
        // 放置皇后的尝试！
        int place = 0;
        // 一共有多少有效的方法
        int ans = 0;
        while (candidate != 0) {
            // 提取出最右侧的1
            // 0 0 1 1 1 0
            // 5 4 3 2 1 0
            // place :
            // 0 0 0 0 1 0
            // candidate :
            // 0 0 1 1 0 0
            // 5 4 3 2 1 0
            // place :
            // 0 0 0 1 0 0
            // candidate :
            // 0 0 1 0 0 0
            // 5 4 3 2 1 0
            // place :
            // 0 0 1 0 0 0
            // candidate :
            // 0 0 0 0 0 0
            // 5 4 3 2 1 0
            place = candidate & (-candidate);
            candidate ^= place;
            ans += f2(limit, col | place, (left | place) >> 1, (right | place) << 1);
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 原 java 用 System.currentTimeMillis() 计时，C++ 用 steady_clock 等价替代
static long long nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

int main() {
    int n = 14;
    long long start, end;
    cout << "测试开始" << endl;
    cout << "解决" << n << "皇后问题" << endl;
    start = nowMs();
    cout << "方法1答案 : " << NQueens::totalNQueens1(n) << endl;
    end = nowMs();
    cout << "方法1运行时间 : " << (end - start) << " 毫秒" << endl;

    start = nowMs();
    cout << "方法2答案 : " << NQueens::totalNQueens2(n) << endl;
    end = nowMs();
    cout << "方法2运行时间 : " << (end - start) << " 毫秒" << endl;
    cout << "测试结束" << endl;

    cout << "=======" << endl;
    cout << "只有位运算的版本，才能10秒内跑完16皇后问题的求解过程" << endl;
    start = nowMs();
    int ans = NQueens::totalNQueens2(16);
    end = nowMs();
    cout << "16皇后问题的答案 : " << ans << endl;
    cout << "运行时间 : " << (end - start) << " 毫秒" << endl;
    return 0;
}
#endif