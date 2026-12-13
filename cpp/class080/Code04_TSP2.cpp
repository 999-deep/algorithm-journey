// ============================================================
// 第 080 集【必备】状压dp-上  ·  Code04_TSP2
// 题目：售货员的难题 - TSP问题（洛谷 P1171）· 省空间版本
//   和 Code04_TSP1 同一道题：把起始村从状态里摘出去，状态数降一个 2 的因子。
// 题目链接：https://www.luogu.com.cn/problem/P1171
// 原文件  ：src/class080/Code04_TSP2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_TSP2.cpp -o Code04b
// 说明    ：ACM 模式，提交时把 struct 名改成 Main 即可。
//           与 Code04_TSP1 是同一题的两个版本，TSP2 是最终能过大数据的写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 售货员的难题 - TSP问题
// 某乡有n个村庄(1<=n<=20)，有一个售货员，他要到各个村庄去售货
// 各村庄之间的路程s(1<=s<=1000)是已知的
// 且A村到B村的路程，与B到A的路大多不同(有向带权图)
// 为了提高效率，他从商店出发到每个村庄一次，然后返回商店所在的村，
// 假设商店所在的村庄为1
// 他不知道选择什么样的路线才能使所走的路程最短
// 请你帮他选择一条最短的路
// 测试链接 : https://www.luogu.com.cn/problem/P1171
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 卡空间是吧？绕一下！
// 保留原 Java 类名
struct Code04_TSP2 {

    static const int MAXN = 19;

    inline static int start[MAXN];

    inline static int back[MAXN];

    // 这个图中，其实是不算起始村的，其他村庄彼此到达的路径长度
    inline static int graph[MAXN][MAXN];

    // 不算起始村庄的
    inline static int dp[1 << MAXN][MAXN];

    inline static int n;

    static void build() {
        for (int s = 0; s < (1 << n); s++) {
            for (int i = 0; i < n; i++) {
                dp[s][i] = -1;
            }
        }
    }

    // --------------------------------------------------------
    // 快读：替代 Java 的 BufferedReader + StreamTokenizer
    // --------------------------------------------------------
    inline static char buf[1 << 16];
    inline static int blen = 0, bpos = 0;

    static int gc() {
        if (bpos == blen) {
            blen = (int)fread(buf, 1, sizeof(buf), stdin);
            bpos = 0;
            if (blen <= 0) {
                return EOF;
            }
        }
        return buf[bpos++];
    }

    // 读到数返回 true，正常文件结束返回 false
    static bool readInt(int& x) {
        int c = gc();
        while (c != EOF && (c < '0' || c > '9') && c != '-') {
            c = gc();
        }
        if (c == EOF) {
            return false;
        }
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = gc();
        }
        x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = gc();
        }
        if (neg) {
            x = -x;
        }
        return true;
    }

#ifndef NO_MAIN
    static void main() {
        int first;
        while (readInt(first)) {
            n = first - 1;
            build();
            readInt(first);           // 读掉矩阵左上角那个 0（起始村到自己的距离）
            for (int i = 0; i < n; i++) {
                readInt(start[i]);
            }
            for (int i = 0; i < n; i++) {
                readInt(back[i]);
                for (int j = 0; j < n; j++) {
                    readInt(graph[i][j]);
                }
            }
            printf("%d\n", compute());
        }
    }
#endif

    static int compute() {
        int ans = INT_MAX;
        // 起始村无编号
        for (int i = 0; i < n; i++) {
            // 起始村 -> i号村  +  i号村出发所有村子都走最终回到起始村
            ans = min(ans, start[i] + f(1 << i, i));
        }
        return ans;
    }

    // s : 不包含起始村的
    static int f(int s, int i) {
        if (s == (1 << n) - 1) {
            return back[i];
        }
        if (dp[s][i] != -1) {
            return dp[s][i];
        }
        int ans = INT_MAX;
        for (int j = 0; j < n; j++) {
            if ((s & (1 << j)) == 0) {
                ans = min(ans, graph[i][j] + f(s | (1 << j), j));
            }
        }
        dp[s][i] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    Code04_TSP2::main();
    return 0;
}
#endif