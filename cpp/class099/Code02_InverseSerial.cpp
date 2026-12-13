// ============================================================
// 第 099 集【扩展】逆元和除法同余、容斥原理  ·  Code02_InverseSerial
// 题目：连续数字逆元的线性递推（洛谷 P3811）
//   给定 n、p（p 为质数，n < p），求 1~n 每个整数在模 p 意义下的乘法逆元。
// 题目链接：https://www.luogu.com.cn/problem/P3811
// 原文件  ：src/class099/Code02_InverseSerial.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_InverseSerial.cpp -o Code02
//   提交时把类名改成 Main（本题卡常数，必须用快读快写）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_InverseSerial {

    static const int MAXN = 3000001;

    inline static int inv[MAXN];

    inline static int n, p;

    // 连续数字逆元的线性递推
    // inv[1] = 1
    // inv[i] = p - (p / i) * inv[p % i] % p
    static void build(int n) {
        inv[1] = 1;
        for (int i = 2; i <= n; i++) {
            inv[i] = (int) (p - (long long) inv[p % i] * (p / i) % p);
        }
    }

    // 快读
    // 原 Java 用一个 1024 字节的缓冲区 + readByte/readLong 自己解析
    struct FastReader {
        static const int SZ = 1 << 16;
        FILE* is;
        char inbuf[SZ];
        int lenbuf = 0;
        int ptrbuf = 0;

        explicit FastReader(FILE* is = stdin) : is(is) {}

        int readByte() {
            if (ptrbuf >= lenbuf) {
                ptrbuf = 0;
                lenbuf = (int) fread(inbuf, 1, SZ, is);
                if (lenbuf <= 0) {
                    lenbuf = 0;
                    return -1;
                }
            }
            return (unsigned char) inbuf[ptrbuf++];
        }

        int readInt() {
            return (int) readLong();
        }

        long long readLong() {
            long long num = 0;
            int b;
            bool minus = false;
            while ((b = readByte()) != -1 && !((b >= '0' && b <= '9') || b == '-'))
                ;
            if (b == '-') {
                minus = true;
                b = readByte();
            }
            while (true) {
                if (b >= '0' && b <= '9') {
                    num = num * 10 + (b - '0');
                } else {
                    return minus ? -num : num;
                }
                b = readByte();
            }
        }
    };

    // 快写
    // 原 Java 把数字倒着填进缓冲区再统一输出，这里保持同样的思路
    struct FastWriter {
        static const int BUF_SIZE = 1 << 13;
        char buf[BUF_SIZE];
        int ptr = 0;
        FILE* out;

        explicit FastWriter(FILE* out = stdout) : out(out) {}

        void innerflush() {
            if (ptr > 0) {
                fwrite(buf, 1, ptr, out);
                ptr = 0;
            }
        }

        FastWriter& write(char c) {
            if (ptr == BUF_SIZE) {
                innerflush();
            }
            buf[ptr++] = c;
            return *this;
        }

        FastWriter& write(const string& s) {
            for (char c : s) {
                write(c);
            }
            return *this;
        }

        FastWriter& write(long long x) {
            if (x == LLONG_MIN) {
                return write(to_string(x));
            }
            if (ptr + 21 >= BUF_SIZE) {
                innerflush();
            }
            if (x < 0) {
                write('-');
                x = -x;
            }
            char tmp[24];
            int d = 0;
            do {
                tmp[d++] = (char) ('0' + (int) (x % 10));
                x /= 10;
            } while (x > 0);
            while (d > 0) {
                buf[ptr++] = tmp[--d];
            }
            return *this;
        }

        FastWriter& writeln(long long x) {
            return write(x).writeln();
        }

        FastWriter& writeln() {
            return write('\n');
        }

        void println(long long x) {
            writeln(x);
        }

        void flush() {
            innerflush();
            fflush(out);
        }

        void close() {
            flush();
        }
    };

};

#ifndef NO_MAIN
int main() {
    Code02_InverseSerial::FastReader in(stdin);
    Code02_InverseSerial::FastWriter out(stdout);
    Code02_InverseSerial::n = in.readInt();
    Code02_InverseSerial::p = in.readInt();
    Code02_InverseSerial::build(Code02_InverseSerial::n);
    for (int i = 1; i <= Code02_InverseSerial::n; i++) {
        out.println(Code02_InverseSerial::inv[i]);
    }
    out.close();
    return 0;
}
#endif