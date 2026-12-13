// ============================================================
// 第 061 集【必备】最小生成树  ·  Code03_Water_Luogu
// 题目：水井（洛谷 P1550）
//   n 块田，cost[i] 表示 i 号田打井花费，mat[i][j] 表示 i、j 连边花费，
//   求让所有田地都有水的最小花费
// 题目链接：https://www.luogu.com.cn/problem/P1550
// 原文件  ：src/class061/Code03_Water_Luogu.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Water_Luogu.cpp -o Code03_Water_Luogu
// 提交时把结构体名 Code03_Water_Luogu 改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 水井
// 本题就是题目3，题意是一样的，来自洛谷的测试
// 一共n个田地，给定长度为n的数组cost，cost[i]表示在i号田地打井的花费
// 给定n * n的矩阵mat，mat[i][j]表示i号田地和j号田地连通的花费
// 题目保证 mat[i][j] == mat[j][i]
// 如果某个田地打了井，那么认为该田地有水可用
// 或者某个田地和有水可用的田地连通，也认为该田地有水可用
// 打印让所有田地都有水可用，最小的花费
// 1 <= n <= 300
// 0 <= 花费 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P1550
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
struct Code03_Water_Luogu {

    static const int MAXN = 301;
    static const int MAXM = 100001;

    // 题目输入
    inline static int n;
    inline static int cost[MAXN];
    inline static int mat[MAXN][MAXN];

    // 端点u、端点v、边权w
    inline static array<int, 3> edges[MAXM];

    // 并查集
    inline static int father[MAXN];

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 注：原方法名 union 是 C++ 关键字，改名 merge
    static bool merge(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            return true;
        } else {
            return false;
        }
    }

    static bool cmp(const array<int, 3>& a, const array<int, 3>& b) {
        return a[2] < b[2];
    }

    static int compute() {
        for (int i = 0; i <= n; i++) {
            father[i] = i;
        }
        int cnt = 0;
        // 节点0是虚拟水源，连接0和i的边表示在i号田地打井，边权为cost[i]
        for (int i = 1; i <= n; i++) {
            edges[++cnt][0] = 0;
            edges[cnt][1] = i;
            edges[cnt][2] = cost[i];
        }
        // 根据给定的连通代价，去生成其他的边
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                edges[++cnt][0] = i;
                edges[cnt][1] = j;
                edges[cnt][2] = mat[i][j];
            }
        }
        // 边按照权值排序
        sort(edges + 1, edges + cnt + 1, cmp);
        int ans = 0;
        for (int i = 1; i <= cnt; i++) {
            if (merge(edges[i][0], edges[i][1])) {
                ans += edges[i][2];
            }
        }
        return ans;
    }

    // 读写工具类
    struct FastReader {

        static const int BUF = 1 << 16;
        // 必须是 char 缓冲：Java 的 DataInputStream.read() 一次读 1 字节，
        // 用 int 数组会让 buffer[ptr] 一次取走 4 字节，整数全部解析错乱
        char buffer[BUF];
        int ptr, len;
        FILE* in;

        explicit FastReader(FILE* f) : ptr(0), len(0), in(f) {}

        int readByte() {
            if (ptr >= len) {
                len = (int)fread(buffer, 1, BUF, in);
                ptr = 0;
                if (len <= 0)
                    return -1;
            }
            return (int)(unsigned char)buffer[ptr++];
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
    Code03_Water_Luogu::FastReader in(stdin);
    Code03_Water_Luogu::n = in.nextInt();
    for (int i = 1; i <= Code03_Water_Luogu::n; i++) {
        Code03_Water_Luogu::cost[i] = in.nextInt();
    }
    for (int i = 1; i <= Code03_Water_Luogu::n; i++) {
        for (int j = 1; j <= Code03_Water_Luogu::n; j++) {
            Code03_Water_Luogu::mat[i][j] = in.nextInt();
        }
    }
    printf("%d\n", Code03_Water_Luogu::compute());
    return 0;
}
#endif