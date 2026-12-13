// ============================================================
// 第 087 集【必备】动态规划中根据数据量猜解法的技巧  ·  Code02_PickNumbersClosedSum
// 题目：选择 k 个数字使得两集合累加和相差不超过 1
//   给定正数 n，1~n 这些数字都可以选择；给定正数 k，从 1~n 中选 k 个组成集合 A，
//   剩下的组成集合 B，希望 A 和 B 的累加和相差不超过 1。
//   能做到就返回 A 选了哪些数字（任一方案），做不到返回长度 0 的数组。
//   2 <= n <= 10^6，1 <= k <= n
// 题目链接：来自真实大厂笔试，没有测试链接，用对数器验证
// 原文件  ：src/class087/Code02_PickNumbersClosedSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PickNumbersClosedSum.cpp -o Code02
// ============================================================
// 【C++ 移植要点 / 原版 bug 修正】
//   1. 原版 `long sum = (n + 1) * n / 2;` 里 (n+1)*n 是 int 乘法，n 到 10^6 时
//      乘积约 10^12 早已溢出 int，Java 会静默回绕，C++ 的有符号溢出是未定义行为。
//      原版有 int 溢出问题，这里改成 (long long)(n + 1) * n / 2，原因：n <= 10^6。
//      pass() 和 canSplit() 里的 sum 同样改成 long long。
//   2. 原版 generate() 在 k == n 时 range = 0 会 0 作除数（ArithmeticException）。
//      pick() 调用时恰好会先被范围判断拦掉，但 generate 是公开方法，这里补了
//      range == 0 的分支，原因：防御除零。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_PickNumbersClosedSum {

    // 正式方法
    // 最优解
    static vector<int> pick(int n, int k) {
        long long sum = (long long)(n + 1) * n / 2;
        vector<int> ans = generate(sum / 2, n, k);
        if (ans.empty() && (sum & 1) == 1) {
            ans = generate(sum / 2 + 1, n, k);
        }
        return ans;
    }

    // 1 ~ n 这些数字挑选 k 个
    // 能不能凑够累加和 sum
    // 能的话，返回挑选了哪些数字
    // 不能的话，返回长度为 0 的数组
    static vector<int> generate(long long sum, int n, int k) {
        long long minKSum = (long long)(k + 1) * k / 2;
        int range = n - k;
        if (sum < minKSum || sum > minKSum + (long long)range * k) {
            return vector<int>();
        }
        if (range == 0) {
            // 原版没有这个分支，k == n 时下面会把 range 当除数
            // 这里直接判掉：只有全选这一种方案
            vector<int> all(k);
            for (int i = 0; i < k; i++) {
                all[i] = i + 1;
            }
            return all;
        }
        // 100 15 -> 85
        long long need = sum - minKSum;
        int rightSize = (int)(need / range);
        int midIndex = (k - rightSize) + (int)(need % range);
        int leftSize = k - rightSize - (need % range == 0 ? 0 : 1);
        vector<int> ans(k);
        for (int i = 0; i < leftSize; i++) {
            ans[i] = i + 1;
        }
        if (need % range != 0) {
            ans[leftSize] = midIndex;
        }
        for (int i = k - 1, j = 0; j < rightSize; i--, j++) {
            ans[i] = n - j;
        }
        return ans;
    }

    // 为了验证
    // 检验得到的结果是否正确
    static bool pass(int n, int k, const vector<int>& ans) {
        if (ans.empty()) {
            if (canSplit(n, k)) {
                return false;
            } else {
                return true;
            }
        } else {
            if ((int)ans.size() != k) {
                return false;
            }
            long long sum = (long long)(n + 1) * n / 2;
            long long pickSum = 0;
            for (int num : ans) {
                pickSum += num;
            }
            return llabs(pickSum - (sum - pickSum)) <= 1;
        }
    }

    // 记忆化搜索
    // 不是最优解，只是为了验证
    // 返回能不能做到
    static bool canSplit(int n, int k) {
        long long sum = (long long)(n + 1) * n / 2;
        int wantSum = (int)(sum / 2) + ((sum & 1) == 0 ? 0 : 1);
        vector<vector<vector<int>>> dp(
            n + 1, vector<vector<int>>(k + 1, vector<int>(wantSum + 1, 0)));
        return f(n, 1, k, wantSum, dp);
    }

    static bool f(int n, int i, int k, int s, vector<vector<vector<int>>>& dp) {
        if (k < 0 || s < 0) {
            return false;
        }
        if (i == n + 1) {
            return k == 0 && s == 0;
        }
        if (dp[i][k][s] != 0) {
            return dp[i][k][s] == 1;
        }
        bool ans = f(n, i + 1, k, s, dp) || f(n, i + 1, k - 1, s - i, dp);
        dp[i][k][s] = ans ? 1 : -1;
        return ans;
    }
};

#ifndef NO_MAIN
// 原 Java 的 main 就是对数器：随机 n、k，用 pass() 校验 pick() 的结果
int main() {
    int N = 60;
    int testTime = 5000;
    srand((unsigned)time(nullptr));
    cout << "测试开始" << "\n";
    for (int i = 0; i < testTime; i++) {
        int n = rand() % N + 2;
        int k = rand() % n + 1;
        vector<int> ans = Code02_PickNumbersClosedSum::pick(n, k);
        if (!Code02_PickNumbersClosedSum::pass(n, k, ans)) {
            cout << "出错了!" << "\n";
        }
    }
    cout << "测试结束" << "\n";
    return 0;
}
#endif