// ============================================================
// 第 042 集【必备】对数器打表找规律的技巧  ·  Code04_RedPalindromeGoodStrings
// 题目：用 r、e、d 拼字符串，恰好只有 1 个长度 >= 2 的回文子串的叫「好串」，
//   返回长度 n 的好串个数，模 1000000007，1 <= n <= 10^9。
// 题目链接：课上例题，无在线测试
// 原文件  ：src/class042/Code04_RedPalindromeGoodStrings.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_RedPalindromeGoodStrings.cpp -o Code04
// ============================================================
// 可以用r、e、d三种字符拼接字符串，如果拼出来的字符串中
// 有且仅有1个长度>=2的回文子串，那么这个字符串定义为"好串"
// 返回长度为n的所有可能的字符串中，好串有多少个
// 结果对 1000000007 取模， 1 <= n <= 10^9
// 示例：
// n = 1, 输出0
// n = 2, 输出3
// n = 3, 输出18
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_RedPalindromeGoodStrings {

    static const int MOD = 1000000007;

    // 暴力方法
    // 为了观察规律
    static int num1(int n) {
        vector<char> path(n > 0 ? n : 1, '\0');
        if (n <= 0) {
            return 0;
        }
        return f(path, 0);
    }

    static int f(vector<char>& path, int i) {
        if (i == (int) path.size()) {
            int cnt = 0;
            for (int l = 0; l < (int) path.size(); l++) {
                for (int r = l + 1; r < (int) path.size(); r++) {
                    if (is(path, l, r)) {
                        cnt++;
                    }
                    if (cnt > 1) {
                        return 0;
                    }
                }
            }
            return cnt == 1 ? 1 : 0;
        } else {
            // i正常位置
            int ans = 0;
            path[i] = 'r';
            ans += f(path, i + 1);
            path[i] = 'e';
            ans += f(path, i + 1);
            path[i] = 'd';
            ans += f(path, i + 1);
            return ans;
        }
    }

    static bool is(const vector<char>& s, int l, int r) {
        while (l < r) {
            if (s[l] != s[r]) {
                return false;
            }
            l++;
            r--;
        }
        return true;
    }

    // 正式方法
    // 观察规律之后变成代码：n >= 4 时答案就是 6 * (n + 1)
    static int num2(int n) {
        if (n == 1) {
            return 0;
        }
        if (n == 2) {
            return 3;
        }
        if (n == 3) {
            return 18;
        }
        // 原 Java 用 (long) 6 * (n + 1) 防溢出：n 到 1e9 时乘积 6e9 超 int
        return (int) (((long long) 6 * (n + 1)) % MOD);
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main：1..10 打表
    for (int i = 1; i <= 10; i++) {
        cout << "长度为" << i << ", 答案:" << Code04_RedPalindromeGoodStrings::num1(i) << '\n';
    }
    return 0;
}
#endif