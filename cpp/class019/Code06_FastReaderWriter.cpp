// ============================================================
// 第 019 集【必备】算法笔试中处理输入和输出  ·  Code06_FastReaderWriter
// 题目：快读 FastReader / 快写 FastWriter（课上没讲）
//   演示按字节读、自己解析整数，以及带缓冲的整数输出。
// 题目链接：(无，本文件是输入输出工具演示)
// 原文件  ：src/class019/Code06_FastReaderWriter.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_FastReaderWriter.cpp -o Code06
//
// 说明：原版 FastReader 包 InputStream、FastWriter 有 Writer/OutputStream/文件
//       三种构造。C++ 里统一用 std::istream / std::ostream，语义一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_FastReaderWriter {

    // 原 Java main 的逻辑
    static void solve() {
        FastReader reader(cin);
        FastWriter writer(cout);
        cout << "输入一个字符：\n";
        int cha = reader.readByte(); // reader会读到字符的ASCII码
        cout << "输入一个int类型的数字：\n";
        int num1 = reader.readInt(); // reader会读到该数字
        cout << "输入一个long类型的数字：\n";
        long long num2 = reader.readLong(); // reader会读到该数字
        cout << "打印结果:\n";
        writer.println(cha);
        writer.println(num1);
        writer.println(num2);
        writer.close(); // close方法包含flush，会把结果刷出去
    }

    // 快读
    // 和 Java 版一样：一次读一块字节进缓冲区，readByte 从缓冲区里取；
    // 数字的解析不跳过空白以外的任何字符，只认 '0'~'9' 和 '-'。
    class FastReader {
        istream* is;
        // 原版是 byte[] inbuf = new byte[1024]
        char inbuf[1024];
    public:
        int lenbuf = 0;
        int ptrbuf = 0;

        FastReader(istream& in) : is(&in) {}

        int readByte() {
            if (lenbuf == -1) {
                return -1; // 原版抛 InputMismatchException，这里统一用 -1 表示文件结束
            }
            if (ptrbuf >= lenbuf) {
                ptrbuf = 0;
                is->read(inbuf, 1024);
                lenbuf = (int)is->gcount();
                if (lenbuf <= 0) {
                    lenbuf = -1;
                    return -1;
                }
            }
            return (unsigned char)inbuf[ptrbuf++];
        }

        int readInt() {
            return (int)readLong();
        }

        long long readLong() {
            long long num = 0;
            int b;
            bool minus = false;
            while ((b = readByte()) != -1 && !((b >= '0' && b <= '9') || b == '-'))
                ;
            if (b == -1) {
                return 0; // 文件结束
            }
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
    class FastWriter {
        static const int BUF_SIZE = 1 << 13;
        char buf[BUF_SIZE];
        ostream* out;
        int ptr = 0;

        static int countDigits(long long l) {
            if (l >= 1000000000000000000LL) {
                return 19;
            }
            if (l >= 100000000000000000LL) {
                return 18;
            }
            if (l >= 10000000000000000LL) {
                return 17;
            }
            if (l >= 1000000000000000LL) {
                return 16;
            }
            if (l >= 100000000000000LL) {
                return 15;
            }
            if (l >= 10000000000000LL) {
                return 14;
            }
            if (l >= 1000000000000LL) {
                return 13;
            }
            if (l >= 100000000000LL) {
                return 12;
            }
            if (l >= 10000000000LL) {
                return 11;
            }
            if (l >= 1000000000LL) {
                return 10;
            }
            if (l >= 100000000LL) {
                return 9;
            }
            if (l >= 10000000LL) {
                return 8;
            }
            if (l >= 1000000LL) {
                return 7;
            }
            if (l >= 100000LL) {
                return 6;
            }
            if (l >= 10000LL) {
                return 5;
            }
            if (l >= 1000LL) {
                return 4;
            }
            if (l >= 100LL) {
                return 3;
            }
            if (l >= 10LL) {
                return 2;
            }
            return 1;
        }

    public:
        FastWriter(ostream& os = cout) : out(&os) {}

        FastWriter& write(char b) {
            buf[ptr++] = b;
            if (ptr == BUF_SIZE) {
                innerflush();
            }
            return *this;
        }

        FastWriter& write(const string& s) {
            for (char c : s) {
                buf[ptr++] = c;
                if (ptr == BUF_SIZE) {
                    innerflush();
                }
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
                write((char)'-');
                x = -x;
            }
            int d = countDigits(x);
            for (int i = ptr + d - 1; i >= ptr; i--) {
                buf[i] = (char)('0' + x % 10);
                x /= 10;
            }
            ptr += d;
            return *this;
        }

        FastWriter& writeln(long long x) {
            write(x);
            writeln();
            return *this;
        }

        FastWriter& writeln() {
            return write((char)'\n');
        }

        void innerflush() {
            out->write(buf, ptr);
            ptr = 0;
        }

        void flush() {
            innerflush();
            out->flush();
        }

        FastWriter& println(long long x) {
            return writeln(x);
        }

        void close() {
            flush();
        }
    };

};

#ifndef NO_MAIN
int main() {
    Code06_FastReaderWriter::solve();
    return 0;
}
#endif