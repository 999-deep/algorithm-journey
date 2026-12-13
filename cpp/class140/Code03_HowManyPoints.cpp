// ============================================================
// 第 140 集【扩展】扩展欧几里得和二元一次不定方程  ·  Code03_HowManyPoints
// 题目：How Many Points（格点连线上的格点数）
//   二维格点 A(x1,y1)、B(x2,y2)，问线段 AB 上（含端点）一共有几个格点。
// 题目链接：https://lightoj.com/problem/how-many-points
// 原文件  ：src/class140/Code03_HowManyPoints.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_HowManyPoints.cpp -o Code03
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 格点连线上有几个格点
// 二维网格中只有x和y的值都为整数的坐标，才叫格点
// 给定两个格点，A在(x1, y1)，B在(x2, y2)
// 返回A和B的连线上，包括A和B在内，一共有几个格点
// -10^9 <= x1、y1、x2、y2 <= 10^9
// 测试链接 : https://lightoj.com/problem/how-many-points
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code03_HowManyPoints {

    static long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    // 结论：线段上的格点数 = gcd(|dx|, |dy|) + 1
    static long long solve(long long x1, long long y1, long long x2, long long y2) {
        long long ans = gcd(std::llabs(x1 - x2), std::llabs(y1 - y2)) + 1;
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 等价于原 java 的 StreamTokenizer 读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int cases;
    cin >> cases;
    for (int t = 1; t <= cases; t++) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        cout << "Case " << t << ": " << Code03_HowManyPoints::solve(x1, y1, x2, y2) << "\n";
    }
    cout.flush();
    return 0;
}
#endif