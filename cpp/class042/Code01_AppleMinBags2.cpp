// ============================================================
// 第 042 集【必备】对数器打表找规律的技巧  ·  Code01_AppleMinBags2
// 题目：买苹果使用最少袋子（竞赛输入输出 · 规律版提交）
//   打表看出规律后，O(1) 直接算答案；本题为 ACM 模式，读一个 n 输出答案。
// 题目链接：https://www.nowcoder.com/practice/73e0552b78474a9086781e47f4e01d73
// 原文件  ：src/class042/Code01_AppleMinBags2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_AppleMinBags2.cpp -o Code01
// 提交时把类名 Code01_AppleMinBags2 改成 Main（原 Java 注释也是这么说的）。
// ============================================================
// 感谢热心的同学，找到了题目1的在线测试
// 测试链接 : https://www.nowcoder.com/practice/73e0552b78474a9086781e47f4e01d73
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（提交牛客时改名 Main）
struct Code01_AppleMinBags2 {

    // 最优解
    static int bags2(int apple) {
        if ((apple & 1) != 0) {
            return -1;
        }
        if (apple < 18) {
            if (apple == 0) {
                return 0;
            }
            if (apple == 6 || apple == 8) {
                return 1;
            }
            if (apple == 12 || apple == 14 || apple == 16) {
                return 2;
            }
            return -1;
        }
        return (apple - 18) / 8 + 3;
    }

    // 读写工具类：C++ 里用 fread 一次读一大块，语义和原 Java 的
    // byte[] + ptr/len 完全一致；变量名、结构都保留
    struct FastReader {
        static const int SZ = 1 << 16;
        vector<unsigned char> buffer;
        int ptr = 0, len = 0;

        FastReader() : buffer(SZ) {}

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer.data(), 1, SZ, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c <= ' ' && c != -1);
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c > ' ' && c != -1) {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }
    };
};

#ifndef NO_MAIN
int main() {
    Code01_AppleMinBags2::FastReader in;
    int n = in.nextInt();
    cout << Code01_AppleMinBags2::bags2(n) << '\n';
    return 0;
}
#endif