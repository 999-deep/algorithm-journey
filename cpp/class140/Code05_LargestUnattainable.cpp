// ============================================================
// 第 140 集【扩展】扩展欧几里得和二元一次不定方程  ·  Code05_LargestUnattainable
// 题目：无法组成的最大值（洛谷 P3951 小凯的疑惑）
//   a、b 两种面值互质、各无限个，求不能组成的钱数中的最大值。
// 题目链接：https://www.luogu.com.cn/problem/P3951
// 原文件  ：src/class140/Code05_LargestUnattainable.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_LargestUnattainable.cpp -o Code05
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 无法组成的最大值
// 一共有a、b两种面值的硬币，a和b一定互质，每种硬币都有无限个
// 返回a和b无法组成的钱数中，最大值是多少
// 题目的输入保证存在最大的无法组成的钱数
// 1 <= a、b <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3951
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code05_LargestUnattainable {

    // 赛瓦维斯特定理：a、b 互质时，最大不能组成的数是 a*b - a - b
    static long long solve(long long a, long long b) {
        return a * b - a - b;
    }

};

#ifndef NO_MAIN
int main() {
    // 等价于原 java 的 StreamTokenizer 读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;
    cin >> a >> b;
    cout << Code05_LargestUnattainable::solve(a, b) << "\n";
    cout.flush();
    return 0;
}
#endif