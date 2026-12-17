// ============================================================
// 第 140 集【扩展】扩展欧几里得和二元一次不定方程  ·  Code01_DiophantineEquation2
// 题目：二元一次不定方程（洛谷 P5656）
//   同 Code01_DiophantineEquation1：ax + by = c，输出正整数解的个数与
//   x / y 的最小、最大正整数值，无解输出 -1，无正整数解输出两个最小正值。
// 题目链接：https://www.luogu.com.cn/problem/P5656
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DiophantineEquation2.cpp -o Code01
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 二元一次不定方程模版
// 给定a、b、c，求解方程ax + by = c
// 如果方程无解打印-1
// 如果方程无正整数解，但是有整数解
// 打印这些整数解中，x的最小正数值，y的最小正数值
// 如果方程有正整数解，打印正整数解的数量，同时打印所有正整数解中，
// x的最小正数值，y的最小正数值，x的最大正数值，y的最大正数值
// 1 <= a、b、c <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P5656
// 提交如下代码，可以通过所有测试用例
//
// “只有 C++ 能过洛谷的空间限制”），本文件把它还原成可编译的 struct + main，
// 逻辑、变量名、输出格式逐行保持不变；原注释里的两处向上取整写法
// 是同一个表达式，保留下来以对照。

struct Code01_DiophantineEquation2 {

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

    // 抽出原 main 的循环体，便于对拍；逻辑与注释里的 C++ 版本逐行一致
    static string solve(long long A, long long B, long long C) {
        a = A;
        b = B;
        c = C;
        exgcd(a, b);
        string out;
        if (c % d != 0) {
            out += "-1\n";
        } else {
            x *= c / d;
            y *= c / d;
            xd = b / d;
            yd = a / d;
            if (x < 0) {
                times = (xd - x) / xd;
                x += xd * times;
                y -= yd * times;
            } else {
                times = (x - 1) / xd;
                x -= xd * times;
                y += yd * times;
            }
            if (y <= 0) {
                out += to_string(x);
                out += " ";
                out += to_string(y + yd * ((yd - y) / yd));
                out += "\n";
            } else {
                out += to_string((y - 1) / yd + 1);
                out += " ";
                out += to_string(x);
                out += " ";
                out += to_string(y - (y - 1) / yd * yd);
                out += " ";
                out += to_string(x + (y - 1) / yd * xd);
                out += " ";
                out += to_string(y);
                out += "\n";
            }
        }
        return out;
    }

};

#ifndef NO_MAIN
int main() {
    int cases;
    scanf("%d", &cases);
    for (int t = 1; t <= cases; t++) {
        long long A, B, C;
        scanf("%lld %lld %lld", &A, &B, &C);
        printf("%s", Code01_DiophantineEquation2::solve(A, B, C).c_str());
    }
    return 0;
}
#endif