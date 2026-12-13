// ============================================================
// 第 091 集【必备】贪心经典题目专题3  ·  Code03_GroupBuyTickets2
// 题目：组团买票（洛谷 P12331 版，ACM 模式）
//   和 Code03_GroupBuyTickets1 是同一道题的另一个版本：
//   逻辑和课上讲的一样，但是测试中设定的 ki 为负数，
//   所以门票单价写成 ki * p + bi（p 是人数），并做 max(..., 0) 兜底。
// 测试链接：https://www.luogu.com.cn/problem/P12331
// 提交时请把类名改成 "Main"，可以通过所有测试用例
// 原文件  ：src/class091/Code03_GroupBuyTickets2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_GroupBuyTickets2.cpp -o Code03b
// ============================================================
// 【两个版本的关系】
//   Code03_GroupBuyTickets1：课上版，Ki、Bi 为正，单价 Bi - Ki * x，
//                            带暴力对数器，用来验证贪心正确。
//   Code03_GroupBuyTickets2：在线测试版，Ki 可为负，单价 Ki * x + Bi，
//                            增费写成 cost(p+1)-cost(p) 的差分，开 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_GroupBuyTickets2 {

    struct Game {
        long long ki;
        long long bi;
        int people;

        Game(long long k = 0, long long b = 0) {
            ki = k;
            bi = b;
            people = 0; // 原 Java 里 int 字段默认就是 0，C++ 必须显式初始化
        }

        // 再来一个人，这个项目多花多少钱 = cost(p+1) - cost(p)
        long long earn() const {
            return cost(people + 1) - cost(people);
        }

        // p 个人游玩的总花费：p * max(ki * p + bi, 0)
        long long cost(long long p) const {
            long long price = ki * p + bi;
            if (price < 0) {
                price = 0;
            }
            return p * price;
        }
    };

    // 大根堆比较器：earn() 大的在堆顶
    // 对应 Java 的 (a, b) -> Long.compare(b.earn(), a.earn())
    struct GameCmp {
        bool operator()(const Game& a, const Game& b) const {
            return a.earn() < b.earn();
        }
    };

    // 读写工具类（原 Java 的 FastReader 用 byte 缓冲手写解析，这里等价移植）
    struct FastReader {
        static const int SZ = 1 << 16;
        int ptr, len;
        char buffer[SZ];

        FastReader() : ptr(0), len(0) {}

        int readByte() {
            if (ptr >= len) {
                len = (int)fread(buffer, 1, SZ, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return (unsigned char)buffer[ptr++];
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

        long long nextLong() {
            int c;
            do {
                c = readByte();
            } while (c <= ' ' && c != -1);
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            long long val = 0LL;
            while (c > ' ' && c != -1) {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }
    };

    // 原 Java main 的输入输出逻辑：n 个人、m 个项目
    static void solve() {
        FastReader in;
        int n = in.nextInt();
        int m = in.nextInt();
        priority_queue<Game, vector<Game>, GameCmp> heap;
        for (int i = 0; i < m; i++) {
            Game cur(in.nextLong(), in.nextLong());
            // 初始增费<=0的项目直接忽略
            if (cur.earn() > 0) {
                heap.push(cur);
            }
        }
        long long ans = 0;
        for (int i = 0; i < n && !heap.empty(); i++) {
            Game cur = heap.top();
            heap.pop();
            long long money = cur.earn();
            if (money <= 0) {
                // 没有正向增费，那么可以结束了
                break;
            }
            ans += money;
            cur.people++;
            // 这个项目还能继续挣钱，就放回堆里
            if (cur.earn() > 0) {
                heap.push(cur);
            }
        }
        printf("%lld\n", ans);
    }
};

#ifndef NO_MAIN
int main() {
    Code03_GroupBuyTickets2::solve();
    return 0;
}
#endif