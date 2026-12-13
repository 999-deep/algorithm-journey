// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 左偏树模版题2，数据量增强
// 依次给定n个非负数字，表示有n个小根堆，每个堆只有一个数
// 实现如下两种操作，操作一共调用m次
// M x y : 第x个数字所在的堆和第y个数字所在的堆合并
//         如果两个数字已经在一个堆或者某个数字已经删除，不进行合并
// K x   : 打印第x个数字所在堆的最小值，并且在堆里删掉这个最小值
//         如果第x个数字已经被删除，也就是找不到所在的堆，打印0
//         若有多个最小值，优先删除编号小的
// 1 <= n <= 10^6
// 1 <= m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P2713
// 原文件  ：src/class154/Code01_LeftistTree3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LeftistTree3.cpp -o Code01_LeftistTree3
// 提交洛谷时请把结构体名 Code01_LeftistTree3 改成 Main
// 说明    ：init 角色由原 Java 的 prepare() 承担。
//           原 Java 用 FastReader/FastWriter 做快读快写，C++ 里同样是这两个
//           嵌套 struct，只是底层换成 fread/fwrite（Java 的 InputStream/OutputStream
//           在 C++ 里没有对应抽象，用 FILE* 代替，方法名和方法语义保持一致）。
//           原 Java 的 readString() 在读到文件尾（readByte 返回 -1）时没有判断，
//           -1 被强转成 char 会变成 65535，循环永不结束——这是原版的一个坑，
//           这里加上 cur == -1 的终止判断（修正原版 bug）。
// ============================================================
#include <algorithm>
#include <climits>
#include <cstdio>
#include <string>

struct Code01_LeftistTree3 {

    static const int MAXN = 1000001;

    static inline int n = 0;
    static inline int m = 0;

    static inline int num[MAXN];

    static inline int left[MAXN];

    static inline int right[MAXN];

    static inline int dist[MAXN];

    static inline int father[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            left[i] = right[i] = dist[i] = 0;
            father[i] = i;
        }
    }

    static int find(int i) {
        father[i] = father[i] == i ? i : find(father[i]);
        return father[i];
    }

    static int merge(int i, int j) {
        if (i == 0 || j == 0) {
            return i + j;
        }
        int tmp;
        if (num[i] > num[j] || (num[i] == num[j] && i > j)) {
            tmp = i;
            i = j;
            j = tmp;
        }
        right[i] = merge(right[i], j);
        if (dist[left[i]] < dist[right[i]]) {
            tmp = left[i];
            left[i] = right[i];
            right[i] = tmp;
        }
        dist[i] = dist[right[i]] + 1;
        father[left[i]] = father[right[i]] = i;
        return i;
    }

    static int pop(int i) {
        father[left[i]] = left[i];
        father[right[i]] = right[i];
        father[i] = merge(left[i], right[i]);
        left[i] = right[i] = dist[i] = 0;
        return father[i];
    }

    // 快读
    struct FastReader {
        static const int INBUF_SIZE = 1 << 16;
        char inbuf[INBUF_SIZE];
        int lenbuf = 0;
        int ptrbuf = 0;

        std::string readString() {
            int cur;
            do {
                cur = readByte();
            } while (cur == ' ' || cur == '\n' || cur == '\r' || cur == '\t');
            std::string builder;
            // 修正原版 bug：原 Java 版没有 cur == -1 的判断，读到文件尾会死循环
            while (cur != -1 && cur != ' ' && cur != '\n' && cur != '\r' && cur != '\t') {
                builder.push_back((char)cur);
                cur = readByte();
            }
            return builder;
        }

        int readByte() {
            if (ptrbuf >= lenbuf) {
                ptrbuf = 0;
                lenbuf = (int)fread(inbuf, 1, INBUF_SIZE, stdin);
                if (lenbuf <= 0) {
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
            while ((b = readByte()) != -1 && !((b >= '0' && b <= '9') || b == '-')) {
                ;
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
    struct FastWriter {
        static const int BUF_SIZE = 1 << 13;
        char buf[BUF_SIZE];
        FILE* out;
        int ptr = 0;

        explicit FastWriter(FILE* os = stdout) : out(os) {
        }

        FastWriter& write(char b) {
            buf[ptr++] = b;
            if (ptr == BUF_SIZE) {
                innerflush();
            }
            return *this;
        }

        FastWriter& write(const char* s) {
            for (; *s; ++s) {
                write(*s);
            }
            return *this;
        }

        FastWriter& write(const std::string& s) {
            return write(s.c_str());
        }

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

        FastWriter& write(long long x) {
            if (x == LLONG_MIN) {
                return write("-9223372036854775808");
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
            return write(x).writeln();
        }

        FastWriter& writeln() {
            return write((char)'\n');
        }

        void innerflush() {
            if (ptr > 0) {
                fwrite(buf, 1, ptr, out);
                ptr = 0;
            }
        }

        void flush() {
            innerflush();
            fflush(out);
        }

        void close() {
            flush();
        }
    };

    // 原 Java main 的逻辑
    static void solve() {
        FastReader in;
        FastWriter out(stdout);
        n = in.readInt();
        prepare();
        for (int i = 1; i <= n; i++) {
            num[i] = in.readInt();
        }
        m = in.readInt();
        std::string op;
        for (int i = 1; i <= m; i++) {
            op = in.readString();
            if (op == "M") {
                int x = in.readInt();
                int y = in.readInt();
                if (num[x] != -1 && num[y] != -1) {
                    int l = find(x);
                    int r = find(y);
                    if (l != r) {
                        merge(l, r);
                    }
                }
            } else {
                int x = in.readInt();
                if (num[x] == -1) {
                    out.writeln(0);
                } else {
                    int ans = find(x);
                    out.writeln(num[ans]);
                    pop(ans);
                    num[ans] = -1;
                }
            }
        }
        out.flush();
        out.close();
    }
};

#ifndef NO_MAIN
int main() {
    Code01_LeftistTree3::solve();
    return 0;
}
#endif