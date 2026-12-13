// ============================================================
// 第 090 集【必备】贪心经典题目专题2  ·  Code03_MeetingMonopoly2
// 题目：会议必须独占时间段的最大会议数量（洛谷 P1803 版本）
//   会议数量 10^6、时间范围也是 10^6，按结束时间排序会超时；
//   利用时间范围很小，直接按时间扫描。
// 题目链接：https://www.luogu.com.cn/problem/P1803
// 原文件  ：src/class090/Code03_MeetingMonopoly2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MeetingMonopoly2.cpp -o Code03b
// ============================================================
// 【提交格式】洛谷提交时把类名 Code03_MeetingMonopoly2 改成 Main。
// 同学找到了洛谷的在线测试，看似是题目3，其实不是
// 区别在于数据量，如下测试链接中的题目
// 会议的数量10^6，会议的开始、结束时间也是10^6
// 排序会超时，C++的同学可能不会，但是java的同学会
// 而且根据这个数据量，最优解一定不是排序！
// 会议开始、结束时间也是10^6规模，所以不排序也可以做，具体看如下代码和注释
// 并不是课上讲错了，而是这个数据状况太特殊
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MeetingMonopoly2 {

    // 既是会议的规模，也是开始、结束时间的规模
    static const int MAXN = 1000001;

    // latest[60] == 40
    // 表示 : 结束时间是60的所有会议中，最晚开始的会议是40的时候开始
    // 比如会议[1, 60]、[30, 60]、[40, 60]
    // 这些会议都在60结束，但是最晚开始的会议是40开始
    // 如果latest[60] == -1
    // 表示没有任何会议在60结束
    inline static int latest[MAXN];

    inline static int n;

    // 极简快速读入（10^6 规模，比 cin 稳）
    struct FastIn {
        static const int SZ = 1 << 16;
        static inline char buf[SZ];
        static inline int len = 0, pos = 0;
        static int gc() {
            if (pos == len) {
                len = (int)fread(buf, 1, SZ, stdin);
                pos = 0;
                if (len <= 0) return -1;
            }
            return buf[pos++];
        }
        static bool readInt(int& out) {
            int c = gc();
            while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
            if (c == -1) return false;
            bool neg = false;
            if (c == '-') { neg = true; c = gc(); }
            long long v = 0;
            while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
            out = neg ? -(int)v : (int)v;
            return true;
        }
    };

    static int compute() {
        int ans = 0;
        // 不排序
        // 根据时间遍历
        for (int cur = 0, end = 0; end < MAXN; end++) {
            // cur : cur之前不能再安排会议，因为安排会议的人来到了cur时刻
            // end是当前的结束时间
            // 所有以end结束的会议，最晚的开始时间是latest[end]
            // 如果cur <= latest[end]，那么说明可以安排当前以end结束的会议
            if (cur <= latest[end]) {
                ans++;
                cur = end; // 安排之后，目前安排会议的人来到end时刻
            }
        }
        return ans;
    }

    static void run() {
        int read;
        while (FastIn::readInt(read)) {
            n = read;
            // 注意：只清空前 n 个会议会涉及到的范围不保险，
            // 这里和原版一样全量清空
            for (int i = 0; i < MAXN; i++) {
                latest[i] = -1;
            }
            for (int i = 0, start = 0, end = 0; i < n; i++) {
                FastIn::readInt(start);
                FastIn::readInt(end);
                if (latest[end] == -1) {
                    // 如果结束时间在end的会议之前没发现过
                    // 现在发现了
                    latest[end] = start;
                } else {
                    // 如果结束时间在end的会议之前发现过
                    // 记录最晚的开始时间
                    latest[end] = max(latest[end], start);
                }
            }
            cout << compute() << "\n";
        }
        cout.flush();
    }
};

#ifndef NO_MAIN
int main() {
    Code03_MeetingMonopoly2::run();
    return 0;
}
#endif