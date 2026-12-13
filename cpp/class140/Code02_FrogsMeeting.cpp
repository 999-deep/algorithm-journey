// ============================================================
// 第 140 集【扩展】扩展欧几里得和二元一次不定方程  ·  Code02_FrogsMeeting
// 题目：青蛙的约会（洛谷 P1516）
//   周长 l 的环，A 从 x1 出发每秒跳 m，B 从 x2 出发每秒跳 n，同向顺时针。
//   求两只青蛙第一次在同一位置的时间；永远遇不到输出 "Impossible"。
// 题目链接：https://www.luogu.com.cn/problem/P1516
// 原文件  ：src/class140/Code02_FrogsMeeting.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FrogsMeeting.cpp -o Code02
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 青蛙的约会
// 有一个周长为l的环，从环的0位置开始，规定只能沿着顺时针方向不停转圈
// 青蛙A在环的x1位置，每秒跳m个单位，青蛙B在x2位置，每秒跳n个单位
// 只有在某时刻，青蛙A和青蛙B来到环的同一个位置，才算相遇
// 如果两只青蛙相遇不了，打印"Impossible"
// 如果可以相遇，打印两只青蛙至少多久才能相遇
// 1 <= l <= 3 * 10^9
// 1 <= x1、x2、m、n <= 2 * 10^9
// x1 != x2
// 测试链接 : https://www.luogu.com.cn/problem/P1516
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code02_FrogsMeeting {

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

    // 抽出原 main 的求解部分，便于对拍；输入输出顺序不变
    // 方程：(m - n) * t ≡ x2 - x1 (mod l)
    static string solve(long long x1, long long x2, long long m, long long n, long long l) {
        long long a, c;
        if (x1 < x2) {
            a = m - n;
            c = x2 - x1;
        } else {
            a = n - m;
            c = x1 - x2;
        }
        if (a < 0) {
            a = -a;
            c = l - c;
        }
        exgcd(a, l);
        if (c % d != 0) {
            return "Impossible\n";
        } else {
            // 解出的特解
            long long x0 = x * c / d;
            // 单次幅度
            long long xd = l / d;
            // x0调整成>=1的最小正整数，处理办法和上一题一样
            if (x0 < 0) {
                x0 += (1 - x0 + xd - 1) / xd * xd;
            } else {
                x0 -= (x0 - 1) / xd * xd;
            }
            return to_string(x0) + "\n";
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 等价于原 java 的 StreamTokenizer 读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long x1, x2, m, n, l;
    cin >> x1 >> x2 >> m >> n >> l;
    cout << Code02_FrogsMeeting::solve(x1, x2, m, n, l);
    cout.flush();
    return 0;
}
#endif