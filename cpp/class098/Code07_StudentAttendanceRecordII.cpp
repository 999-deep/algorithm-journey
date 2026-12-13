// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code07_StudentAttendanceRecordII
// 题目：学生出勤记录 II（力扣 552）
//   记录只含三种字符：A 缺勤、L 迟到、P 到场
//   可获得奖励的条件：A 严格少于 2 个，且不存在连续 3 个及以上的 L
//   求长度为 n 的合法记录数，对 1000000007 取模
// 题目链接：https://leetcode.cn/problems/student-attendance-record-ii/
// 原文件  ：src/class098/Code07_StudentAttendanceRecordII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_StudentAttendanceRecordII.cpp -o Code07
// 提交    ：提交 LeetCode 时把类名 Code07_StudentAttendanceRecordII 改成 Solution
// ============================================================
// 学生出勤记录II
// 可以用字符串表示一个学生的出勤记录，其中的每个字符用来标记当天的出勤情况（缺勤、迟到、到场）
// 记录中只含下面三种字符：
// 'A'：Absent，缺勤
// 'L'：Late，迟到
// 'P'：Present，到场
// 如果学生能够 同时 满足下面两个条件，则可以获得出勤奖励：
// 按 总出勤 计，学生缺勤（'A'）严格 少于两天
// 学生 不会 存在 连续 3 天或 连续 3 天以上的迟到（'L'）记录。
// 给你一个整数n，表示出勤记录的长度（次数）
// 请你返回记录长度为n时，可能获得出勤奖励的记录情况数量
// 答案可能很大，结果对1000000007取模
// 测试链接 : https://leetcode.cn/problems/student-attendance-record-ii/
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（LeetCode 提交时改成 Solution）
struct Code07_StudentAttendanceRecordII {

    using Mat = vector<vector<int>>;

    // 正式方法
    // 矩阵快速幂
    // 时间复杂度O(logn)
    inline static int MOD = 1000000007;

    static int checkRecord(int n) {
        // 1天的情况下，各种状态的合法数量
        // 状态顺序：(A0,L0) (A0,L1) (A0,L2) (A1,L0) (A1,L1) (A1,L2)
        // A0/A1 表示 A 的个数，L0/L1/L2 表示结尾连续 L 的个数
        Mat start = { { 1, 1, 0, 1, 0, 0 } };
        Mat base = {
                { 1, 1, 0, 1, 0, 0 },
                { 1, 0, 1, 1, 0, 0 },
                { 1, 0, 0, 1, 0, 0 },
                { 0, 0, 0, 1, 1, 0 },
                { 0, 0, 0, 1, 0, 1 },
                { 0, 0, 0, 1, 0, 0 }
                };
        Mat ans = multiply(start, power(base, n - 1));
        int ret = 0;
        for (int a : ans[0]) {
            ret = (ret + a) % MOD;
        }
        return ret;
    }

    // 矩阵相乘 + 乘法取模
    // a的列数一定要等于b的行数
    static Mat multiply(const Mat& a, const Mat& b) {
        int n = (int) a.size();
        int m = (int) b[0].size();
        int k = (int) a[0].size();
        Mat ans(n, vector<int>(m, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int c = 0; c < k; c++) {
                    // 对应 Java 的 (int)(((long) a[i][c] * b[c][j] + ans[i][j]) % MOD)
                    ans[i][j] = (int) (((long long) a[i][c] * b[c][j] + ans[i][j]) % MOD);
                }
            }
        }
        return ans;
    }

    // 矩阵快速幂
    static Mat power(Mat m, int p) {
        int n = (int) m.size();
        Mat ans(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            ans[i][i] = 1;
        }
        for (; p != 0; p >>= 1) {
            if ((p & 1) != 0) {
                ans = multiply(ans, m);
            }
            m = multiply(m, m);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 力扣样例：n = 1 -> 3，n = 2 -> 8，n = 10101 -> 183236316
    cout << "checkRecord(1) = " << Code07_StudentAttendanceRecordII::checkRecord(1) << "\n";
    cout << "checkRecord(2) = " << Code07_StudentAttendanceRecordII::checkRecord(2) << "\n";
    cout << "checkRecord(10101) = " << Code07_StudentAttendanceRecordII::checkRecord(10101) << "\n";
    return 0;
}
#endif