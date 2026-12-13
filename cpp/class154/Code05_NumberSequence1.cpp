// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 数字序列
// 给定一个长度为n的数组A，要求构造出一个长度为n的递增数组B
// 希望 |A[1] - B[1]| + |A[2] - B[2]| + ... + |A[n] - B[n]| 最小
// 打印这个最小值，然后打印数组B，如果有多个方案，只打印其中的一个
// 1 <= n <= 10^6
// 0 <= A[i] <= 2^32 - 1
// 测试链接 : https://www.luogu.com.cn/problem/P4331
// 原文件  ：src/class154/Code05_NumberSequence1.java
//            （原 Java 注释说明：洛谷上 Java 的空间不够，同样的逻辑 C++ 能过）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_NumberSequence1.cpp -o Code05_NumberSequence1
// 提交洛谷时请把结构体名 Code05_NumberSequence1 改成 Main
// 说明    ：init 角色由原 Java 的 prepare() 承担。
//           Java 的 long 换成 long long（A[i] 最大 2^32-1，A[i]-i 必须用 64 位）；
//           FastReader/FastWriter 保留为嵌套 struct，底层换 fread/fwrite。
// ============================================================
#include <algorithm>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <string>

struct Code05_NumberSequence1 {

    static const int MAXN = 1000001;

    static inline int n = 0;

    static inline long long arr[MAXN];

    // 左偏树需要
    static inline int left[MAXN];

    static inline int right[MAXN];

    static inline int dist[MAXN];

    // 并查集向上的路径
    static inline int father[MAXN];

    // 集合表达区域的左下标
    static inline int from[MAXN];

    // 集合表达区域的右下标
    static inline int to[MAXN];

    // 集合里有几个数字
    static inline int size[MAXN];

    // 单调栈
    static inline int stack[MAXN];

    // 构造的数组
    static inline long long ans[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            left[i] = right[i] = dist[i] = 0;
            father[i] = from[i] = to[i] = i;
            size[i] = 1;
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
        // 维护大根堆
        if (arr[i] < arr[j]) {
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

    static long long compute() {
        int stackSize = 0;
        for (int i = 1, pre, cur, s; i <= n; i++) {
            while (stackSize > 0) {
                pre = find(stack[stackSize]);
                cur = find(i);
                if (arr[pre] <= arr[cur]) {
                    break;
                }
                s = size[pre] + size[cur];
                cur = merge(pre, cur);
                // 大根堆只保留到上中位数
                while (s > (i - from[pre] + 1 + 1) / 2) {
                    cur = pop(cur);
                    s--;
                }
                from[cur] = from[pre];
                to[cur] = i;
                size[cur] = s;
                stackSize--;
            }
            stack[++stackSize] = i;
        }
        long long sum = 0;
        for (int i = 1, cur; i <= stackSize; i++) {
            cur = find(stack[i]);
            for (int j = from[cur]; j <= to[cur]; j++) {
                ans[j] = arr[cur];
                sum += llabs(ans[j] - arr[j]);
            }
        }
        return sum;
    }

    // 快读
    struct FastReader {
        static const int INBUF_SIZE = 1 << 16;
        char inbuf[INBUF_SIZE];
        int lenbuf = 0;
        int ptrbuf = 0;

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
            arr[i] = in.readLong() - i;
        }
        out.writeln(compute());
        for (int i = 1; i <= n; i++) {
            out.write(ans[i] + i);
            out.write(" ");
        }
        out.writeln();
        out.flush();
        out.close();
    }
};

#ifndef NO_MAIN
int main() {
    Code05_NumberSequence1::solve();
    return 0;
}
#endif