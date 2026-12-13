// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 断罪者，删除任意编号节点
// 给定t，w，k，表示一共有t个人，死亡方式都为w，地狱阈值都为k，w和k含义稍后解释
// 每个人都给定n和m，表示这人一生有n件错事，有m次领悟
// 这个人的n件错事，给定对应的n个罪恶值，然后给定m次领悟，领悟类型如下
// 2 a   : 第a件错事的罪恶值变成0
// 3 a b : 第a件错事所在的集合中，最大罪恶值的错事，罪恶值减少b
//         如果减少后罪恶值变成负数，认为这件错事的罪恶值变为0
//         如果集合中，两件错事都是最大的罪恶值，取编号较小的错事
// 4 a b : 第a件错事所在的集合与第b件错事所在的集合合并
// 一个错事集合的罪恶值 = 这个集合中的最大罪恶值，只取一个
// 一个人的罪恶值 = 这个人所有错事集合的罪恶值累加起来
// 然后根据死亡方式w，对每个人的罪恶值做最后调整，然后打印这个人的下场
// 如果w==1，不调整
// 如果w==2，人的罪恶值 -= 错事集合的罪恶值中的最大值
// 如果w==3，人的罪恶值 += 错事集合的罪恶值中的最大值
// 如果一个人的罪恶值 == 0，打印"Gensokyo 0"
// 如果一个人的罪恶值  > k，打印"Hell "，然后打印罪恶值
// 如果一个人的罪恶值 <= k，打印"Heaven "，然后打印罪恶值
// 一共有t个人，所以最终会有t次打印
// 1 <= t <= 30
// 1 <= n <= 2 * 10^6
// 错事罪恶值可能很大，输入保证每个人的罪恶值用long类型不溢出
// 测试链接 : https://www.luogu.com.cn/problem/P4971
// 原文件  ：src/class154/Code02_Convict1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Convict1.cpp -o Code02_Convict1
// 提交洛谷时请把结构体名 Code02_Convict1 改成 Main
// 说明    ：init 角色由原 Java 的 prepare() 承担（每个人单独调用一次）。
//           Java 的 long 全部换成 long long；原 Java 的 FastReader/FastWriter
//           在 C++ 里保留为嵌套 struct，底层换 fread/fwrite。
// ============================================================
#include <algorithm>
#include <climits>
#include <cstdio>
#include <string>

struct Code02_Convict1 {

    static const int MAXN = 2000001;

    static inline int t = 0;
    static inline int w = 0;
    static inline int n = 0;
    static inline int m = 0;

    static inline long long k = 0;

    static inline long long num[MAXN];

    // up[i]表示节点i在左偏树结构上的父亲节点
    static inline int up[MAXN];

    static inline int left[MAXN];

    static inline int right[MAXN];

    static inline int dist[MAXN];

    // father[i]表示并查集里节点i的路径信息
    static inline int father[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            up[i] = left[i] = right[i] = dist[i] = 0;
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
        // 维护大根堆，如果值一样，编号小的节点做头
        if (num[i] < num[j] || (num[i] == num[j] && i > j)) {
            tmp = i;
            i = j;
            j = tmp;
        }
        right[i] = merge(right[i], j);
        // 设置up信息
        up[right[i]] = i;
        if (dist[left[i]] < dist[right[i]]) {
            tmp = left[i];
            left[i] = right[i];
            right[i] = tmp;
        }
        dist[i] = dist[right[i]] + 1;
        father[left[i]] = father[right[i]] = i;
        return i;
    }

    // 节点i是所在左偏树的任意节点，删除节点i，返回整棵树的头节点编号
    static int remove(int i) {
        int h = find(i);
        father[left[i]] = left[i];
        father[right[i]] = right[i];
        int s = merge(left[i], right[i]);
        int f = up[i];
        father[i] = s;
        up[s] = f;
        if (h != i) {
            father[s] = h;
            if (left[f] == i) {
                left[f] = s;
            } else {
                right[f] = s;
            }
            for (int d = dist[s], tmp; dist[f] > d + 1; f = up[f], d++) {
                dist[f] = d + 1;
                if (dist[left[f]] < dist[right[f]]) {
                    tmp = left[f];
                    left[f] = right[f];
                    right[f] = tmp;
                }
            }
        }
        up[i] = left[i] = right[i] = dist[i] = 0;
        return father[s];
    }

    static void reduce(int i, long long v) {
        int h = remove(i);
        num[i] = std::max(num[i] - v, 0LL);
        father[h] = father[i] = merge(h, i);
    }

    static long long compute() {
        long long ans = 0;
        // 原 Java 的局部变量名是 max，这里改成 mx：C++ 里 max 与 std::max 同名，
        // 变量会遮蔽函数，所以必须换名（仅改局部变量名，逻辑不变）
        long long mx = 0;
        for (int i = 1; i <= n; i++) {
            if (father[i] == i) {
                ans += num[i];
                mx = std::max(mx, num[i]);
            }
        }
        if (w == 2) {
            ans -= mx;
        } else if (w == 3) {
            ans += mx;
        }
        return ans;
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
        t = in.readInt();
        w = in.readInt();
        k = in.readLong();
        for (int i = 1; i <= t; i++) {
            n = in.readInt();
            m = in.readInt();
            prepare();
            for (int j = 1; j <= n; j++) {
                num[j] = in.readLong();
            }
            for (int j = 1; j <= m; j++) {
                int op = in.readInt();
                int a = in.readInt();
                if (op == 2) {
                    reduce(a, num[a]);
                } else if (op == 3) {
                    int b = in.readInt();
                    reduce(find(a), b);
                } else {
                    int b = in.readInt();
                    int l = find(a);
                    int r = find(b);
                    if (l != r) {
                        merge(l, r);
                    }
                }
            }
            long long ans = compute();
            if (ans == 0) {
                out.write("Gensokyo ");
            } else if (ans > k) {
                out.write("Hell ");
            } else {
                out.write("Heaven ");
            }
            out.writeln(ans);
        }
        out.flush();
        out.close();
    }
};

#ifndef NO_MAIN
int main() {
    Code02_Convict1::solve();
    return 0;
}
#endif