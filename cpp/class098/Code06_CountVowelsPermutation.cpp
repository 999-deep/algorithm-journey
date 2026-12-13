// ============================================================
// 第 098 集【必备】快速幂、矩阵快速幂与两类问题  ·  Code06_CountVowelsPermutation
// 题目：统计元音字母序列的数目（力扣 1220）
//   长度 n 的字符串，每个字符是小写元音，且相邻字符受规则约束：
//   a 后只能接 e；e 后接 a/i；i 后不能接 i；o 后接 i/u；u 后接 a
//   求长度为 n 的合法字符串数，对 1000000007 取模
// 题目链接：https://leetcode.cn/problems/count-vowels-permutation/
// 原文件  ：src/class098/Code06_CountVowelsPermutation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_CountVowelsPermutation.cpp -o Code06
// 提交    ：提交 LeetCode 时把类名 Code06_CountVowelsPermutation 改成 Solution
// ============================================================
// 统计元音字母序列的数目
// 给你一个整数n，请你帮忙统计一下我们可以按下述规则形成多少个长度为n的字符串：
// 字符串中的每个字符都应当是小写元音字母（'a', 'e', 'i', 'o', 'u'）
// 每个元音 'a' 后面都只能跟着 'e'
// 每个元音 'e' 后面只能跟着 'a' 或者是 'i'
// 每个元音 'i' 后面 不能 再跟着另一个 'i'
// 每个元音 'o' 后面只能跟着 'i' 或者是 'u'
// 每个元音 'u' 后面只能跟着 'a'
// 由于答案可能会很大，结果对1000000007取模
// 测试链接 : https://leetcode.cn/problems/count-vowels-permutation/
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（LeetCode 提交时改成 Solution）
struct Code06_CountVowelsPermutation {

    using Mat = vector<vector<int>>;

    // 正式方法
    // 矩阵快速幂
    // 时间复杂度O(logn)
    inline static int MOD = 1000000007;

    static int countVowelPermutation(int n) {
        // 长度为1的时候，以a、e、i、o、u结尾的合法数量
        Mat start = { { 1, 1, 1, 1, 1 } };
        Mat base = {
                { 0, 1, 0, 0, 0 },
                { 1, 0, 1, 0, 0 },
                { 1, 1, 0, 1, 1 },
                { 0, 0, 1, 0, 1 },
                { 1, 0, 0, 0, 0 }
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
    // 力扣样例：n = 1 -> 5，n = 2 -> 10，n = 5 -> 68
    cout << "countVowelPermutation(1) = " << Code06_CountVowelsPermutation::countVowelPermutation(1) << "\n";
    cout << "countVowelPermutation(2) = " << Code06_CountVowelsPermutation::countVowelPermutation(2) << "\n";
    cout << "countVowelPermutation(5) = " << Code06_CountVowelsPermutation::countVowelPermutation(5) << "\n";
    return 0;
}
#endif