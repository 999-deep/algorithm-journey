// ============================================================
// 第 140 集【扩展】扩展欧几里得和二元一次不定方程  ·  Code01_DiophantineEquation1
// 题目：二元一次不定方程（洛谷 P5656）
//   给定 a、b、c，解 ax + by = c（1 <= a、b、c <= 10^9）。
//   无整数解输出 -1；有整数解但无正整数解，输出 x、y 各自的最小正整数值；
//   有正整数解，输出正整数解个数，以及 x 最小 / y 最小 / x 最大 / y 最大。
// 题目链接：https://www.luogu.com.cn/problem/P5656
// 原文件  ：src/class140/Code01_DiophantineEquation1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DiophantineEquation1.cpp -o Code01
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 二元一次不定方程模版
// 给定a、b、c，求解方程ax + by = c
// 如果方程无解打印-1
// 如果方程无正整数解，但是有整数解
// 打印这些整数解中，x的最小正数值，y的最小正数值
// 如果方程有正整数解，打印正整数解的数量，同时打印所有正整数解中，
// x的最小正数值，y的最小正数值，x的最大正数值，y的最大正数值
// 1 <= a、b、c <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P5656
// 如下实现是正确的，但是洛谷平台对空间卡的很严，只有使用C++能全部通过
// java的版本就是无法完全通过的，空间会超过限制，主要是IO空间占用大
// 这是洛谷平台没有照顾各种语言的实现所导致的
// 在真正笔试、比赛时，一定是兼顾各种语言的，该实现是一定正确的
// C++版本就是Code01_DiophantineEquation2文件
// C++版本和java版本逻辑完全一样，但只有C++版本可以通过所有测试用例

// 保留原 Java 类名
struct Code01_DiophantineEquation1 {

    // 扩展欧几里得算法
    inline static long long d, x, y, px, py;

    static void exgcd(long long a, long long b) {
        if (b == 0) {
            d = a;
            x = 1;
            y = 0;
        } else {
            exgcd(b, a % b);
            px = x;
            py = y;
            x = py;
            y = px - py * (a / b);
        }
    }

    inline static long long a, b, c, xd, yd, times;

    // 把原 java main 里 for 循环的循环体抽成 solve，方便 tests.cpp 直接对拍。
    // 逻辑、顺序、变量名与原文完全一致，只是把 out.print 换成拼接字符串。
    static string solve(long long A, long long B, long long C) {
        a = A;
        b = B;
        c = C;
        exgcd(a, b);
        string out;
        if (c % d != 0) { // 无整数解
            out += "-1\n";
        } else { // 有整数解
            x *= c / d;
            y *= c / d;
            xd = b / d;
            yd = a / d;
            if (x < 0) {
                // x要想增长到>=1且最小的值，差几个xd，算出来就是k的值
                // 那应该是(1-x)/xd，结果向上取整
                times = (1 - x + xd - 1) / xd;
                x += xd * times;
                y -= yd * times;
            } else {
                // x要想减少到>=1且最小的值，差几个xd，算出来就是k的值，向下取整
                times = (x - 1) / xd;
                x -= xd * times;
                y += yd * times;
            }
            // 此时得到的(x, y)，是x为最小正整数时的一组解
            // 然后继续讨论
            if (y <= 0) { // 无正整数解
                // x能取得的最小正数
                out += to_string(x);
                out += " ";
                // y能取得的最小正数
                out += to_string(y + yd * ((1 - y + yd - 1) / yd));
                out += "\n";
            } else { // 有正整数解
                // y减少到1以下，能减几次，就是正整数解的个数
                out += to_string((y - 1) / yd + 1);
                out += " ";
                // x能取得的最小正数
                out += to_string(x);
                out += " ";
                // y能取得的最小正数
                out += to_string(y - (y - 1) / yd * yd);
                out += " ";
                // x能取得的最大正数
                out += to_string(x + (y - 1) / yd * xd);
                out += " ";
                // y能取得的最大正数
                out += to_string(y);
                out += "\n";
            }
        }
        return out;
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
        long long A, B, C;
        cin >> A >> B >> C;
        cout << Code01_DiophantineEquation1::solve(A, B, C);
    }
    cout.flush();
    return 0;
}
#endif