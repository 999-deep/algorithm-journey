// ============================================================
// 第 147 集【卡特兰数】  ·  Code08_TreehouseLadder
// 题目：树屋阶梯（洛谷 P2532）
//   地面高度是 0，想搭建一个阶梯，要求每一个台阶上升 1 的高度，
//   最终到达高度 n；有无穷多任意规格的矩形材料，但是必须选择 n 个矩形，
//   希望能搭建出阶梯的样子，返回搭建阶梯的不同方法数。
//   答案可能很大，不取模！就打印真实答案。1 <= n <= 500
// 题目链接：https://www.luogu.com.cn/problem/P2532
// 原文件  ：src/class147/Code08_TreehouseLadder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_TreehouseLadder.cpp -o Code08
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code08_TreehouseLadder {

    // 原 java 用 BigInteger 直接算 (2n)! / (n! * n!) / (n+1)
    // C++ 没有内置大整数，这里手写一个够用的：
    // 十进制压 9 位的无符号大整数，只支持「乘小整数」「除小整数」。
    // 因为原式的除法是一步步整除的，可以改成边乘边除，不需要大数除大数：
    //   C(2n, n) = ∏_{i=1..n} (n+i) / i   （每一步都能整除）
    //   卡特兰数 = C(2n, n) / (n+1)        （整体一定整除）
    struct BigUInt {
        static const int BASE = 1000000000;

        // 低位在前，每个 int 存 9 位十进制
        vector<int> d;

        BigUInt(long long x = 0) {
            if (x == 0) {
                d.push_back(0);
            }
            while (x > 0) {
                d.push_back((int) (x % BASE));
                x /= BASE;
            }
        }

        void trim() {
            while (d.size() > 1 && d.back() == 0) {
                d.pop_back();
            }
        }

        void mulSmall(long long m) {
            long long carry = 0;
            for (size_t i = 0; i < d.size(); i++) {
                long long cur = (long long) d[i] * m + carry;
                d[i] = (int) (cur % BASE);
                carry = cur / BASE;
            }
            while (carry > 0) {
                d.push_back((int) (carry % BASE));
                carry /= BASE;
            }
            trim();
        }

        void divSmall(long long m) {
            long long rem = 0;
            for (int i = (int) d.size() - 1; i >= 0; i--) {
                long long cur = rem * BASE + d[i];
                d[i] = (int) (cur / m);
                rem = cur % m;
            }
            trim();
        }

        string str() const {
            string s = to_string(d.back());
            for (int i = (int) d.size() - 2; i >= 0; i--) {
                string t = to_string(d[i]);
                s += string(9 - t.size(), '0') + t;
            }
            return s;
        }
    };

    // 这里用公式2
    // java同学使用BigInteger即可
    // C++同学需要自己实现高精度乘法
    static string compute(int n) {
        BigUInt ans(1);
        for (int i = 1; i <= n; i++) {
            ans.mulSmall(n + i);
            ans.divSmall(i);
        }
        ans.divSmall(n + 1);
        return ans.str();
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    printf("%s\n", Code08_TreehouseLadder::compute(n).c_str());
    return 0;
}
#endif