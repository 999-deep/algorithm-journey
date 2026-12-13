// ============================================================
// 第 138 集【扩展】01分数规划  ·  Other1
// 题目：Dropping tests（01分数规划模版题）——固定 60 次二分版本
// 题目链接：https://www.luogu.com.cn/problem/P10505
//           http://poj.org/problem?id=2976
// 原文件  ：src/class138/Other1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Other1.cpp -o Other1
// ============================================================
// 题目1，01分数规划模版题，另一种二分的写法
// 思路是不变的，二分的写法多种多样
// 代码中打注释的位置，就是更简单的二分逻辑，其他代码没有变化
// 测试链接 : https://www.luogu.com.cn/problem/P10505
// 测试链接 : http://poj.org/problem?id=2976
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Other1 {

    static const int MAXN = 1001;

    inline static array<double, 3> arr[MAXN];   // 原 Java 的 double[MAXN][3]

    inline static int n, k;

    struct MyComparator {
        bool operator()(const array<double, 3>& o1, const array<double, 3>& o2) const {
            return o1[2] > o2[2];
        }
    };

    static bool check(double x) {
        for (int i = 1; i <= n; i++) {
            arr[i][2] = arr[i][0] - x * arr[i][1];
        }
        sort(arr + 1, arr + n + 1, MyComparator());
        double sum = 0;
        for (int i = 1; i <= k; i++) {
            sum += arr[i][2];
        }
        return sum >= 0;
    }
};

#ifndef NO_MAIN
int main() {
    using S = Other1;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double d;
    cin >> d;
    S::n = (int)d;
    cin >> d;
    S::k = (int)d;
    while (S::n != 0 || S::k != 0) {
        S::k = S::n - S::k;
        for (int i = 1; i <= S::n; i++) {
            cin >> S::arr[i][0];
        }
        for (int i = 1; i <= S::n; i++) {
            cin >> S::arr[i][1];
        }
        double l = 0, r = 0, x;
        for (int i = 1; i <= S::n; i++) {
            r += S::arr[i][0];
        }
        // 二分进行60次，足够达到题目要求的精度
        // 二分完成后，l就是答案
        for (int i = 1; i <= 60; i++) {
            x = (l + r) / 2;
            if (S::check(x)) {
                l = x;
            } else {
                r = x;
            }
        }
        cout << (int)(100 * (l + 0.005)) << "\n";
        cin >> d;
        S::n = (int)d;
        cin >> d;
        S::k = (int)d;
    }
    cout.flush();
    return 0;
}
#endif