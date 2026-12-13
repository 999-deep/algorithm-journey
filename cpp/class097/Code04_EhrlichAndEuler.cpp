// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code04_EhrlichAndEuler
// 题目：计数质数 / 1~n 范围内的所有质数（埃氏筛、欧拉筛）
//   给定整数 n，返回小于非负整数 n 的质数的数量。
// 题目链接：https://leetcode.cn/problems/count-primes/
// 原文件  ：src/class097/Code04_EhrlichAndEuler.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_EhrlichAndEuler.cpp -o Code04
// 提交 LeetCode 时把结构体名 Code04_EhrlichAndEuler 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_EhrlichAndEuler {

    static int countPrimes(int n) {
        return ehrlich(n - 1);
    }

    // 埃氏筛统计0 ~ n范围内的质数个数
    // 时间复杂度O(n * log(logn))
    static int ehrlich(int n) {
        // visit[i] = true，代表i是合数
        // visit[i] = false，代表i是质数
        // 初始时认为0~n所有数都是质数
        vector<bool> visit(n + 1, false);
        // 移植说明：原 java 写 i * i <= n（int 乘法，n 很大时会溢出），
        // C++ 里 int 溢出是 UB，这里用 long long 中转，判断结果与原意一致。
        for (int i = 2; (long long) i * i <= n; i++) {
            if (!visit[i]) {
                for (long long j = (long long) i * i; j <= n; j += i) {
                    visit[j] = true;
                }
            }
        }
        int cnt = 0;
        for (int i = 2; i <= n; i++) {
            if (!visit[i]) {
                // 此时i就是质数，可以收集，也可以计数
                cnt++;
            }
        }
        return cnt;
    }

    // 欧拉筛统计0 ~ n范围内的质数个数
    // 时间复杂度O(n)
    static int euler(int n) {
        // visit[i] = true，代表i是合数
        // visit[i] = false，代表i是质数
        // 初始时认为0~n所有数都是质数
        vector<bool> visit(n + 1, false);
        // prime收集所有的质数，收集的个数是cnt
        vector<int> prime(n / 2 + 1);
        int cnt = 0;
        for (int i = 2; i <= n; i++) {
            if (!visit[i]) {
                prime[cnt++] = i;
            }
            for (int j = 0; j < cnt; j++) {
                // 移植说明：原 java 的 i * prime[j] 是 int 乘法，i 大时会溢出；
                // C++ 溢出是 UB，这里改成除法判断，等价且安全。
                if (prime[j] > n / i) {
                    break;
                }
                visit[i * prime[j]] = true;
                if (i % prime[j] == 0) {
                    break;
                }
            }
        }
        return cnt;
    }

    // 只是计数的话
    // 埃氏筛还能改进
    static int ehrlich2(int n) {
        if (n <= 1) {
            return 0;
        }
        // visit[i] = true，代表i是合数
        // visit[i] = false，代表i是质数
        // 初始时认为0~n所有数都是质数
        vector<bool> visit(n + 1, false);
        // 先把所有的偶数去掉，但是算上2
        // 估计的质数数量，如果发现更多合数，那么cnt--
        int cnt = (n + 1) / 2;
        for (int i = 3; (long long) i * i <= n; i += 2) {
            if (!visit[i]) {
                for (long long j = (long long) i * i; j <= n; j += 2LL * i) {
                    if (!visit[j]) {
                        visit[j] = true;
                        cnt--;
                    }
                }
            }
        }
        return cnt;
    }

};

#ifndef NO_MAIN
// 原文件是 LeetCode 题解、没有 main，这里补一个手测入口（不影响提交）
int main() {
    int n;
    while (cin >> n) {
        cout << Code04_EhrlichAndEuler::countPrimes(n) << " "
             << Code04_EhrlichAndEuler::euler(n - 1) << " "
             << Code04_EhrlichAndEuler::ehrlich2(n - 1) << "\n";
    }
    return 0;
}
#endif