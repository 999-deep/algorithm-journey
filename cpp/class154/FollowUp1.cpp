// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 可并堆2
// 这道题课上没有讲，一个值得实现的左偏树模版题
// 完全是课上讲过的代码，看懂课就能看懂如下实现
// 给定n个元素，编号为1到n，给定每个元素的值num[i]
// 初始时每个元素单独组成一个集合，接下来有m次操作，类型有四种，格式如下
// 操作 0 x y   : 集合x中删除元素y，题目保证y一定在集合x中
// 操作 1 x     : 查询集合x中的最小值，这是唯一需要打印的操作
// 操作 2 x y   : 集合y合并到集合x，题目保证以后不会再有以y做集合编号的操作
// 操作 3 x y z : 集合x中元素y的权值修改为z，题目保证修改操作值只可能变小
// 测试链接 : https://www.luogu.com.cn/problem/P11266
// 注意打注释位置的代码即可
// 原文件  ：src/class154/FollowUp1.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp1.cpp -o FollowUp1
// 提交洛谷时请把结构体名 FollowUp1 改成 Main
// 说明    ：init 角色由原 Java 的 prepare() 承担。
//           原 Java 的 FastReader 是 BufferedReader 手写版，C++ 里保留同名
//           nextInt()，底层换 fread。
// ============================================================
#include <cstdio>
#include <iostream>

struct FollowUp1 {

    static const int MAXN = 1000001;

    static inline int n = 0;
    static inline int m = 0;

    static inline int num[MAXN];
    static inline int up[MAXN];
    static inline int ls[MAXN];
    static inline int rs[MAXN];
    static inline int dist[MAXN];
    static inline int father[MAXN];

    // root[x]表示集合x的堆头节点编号
    static inline int root[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            up[i] = ls[i] = rs[i] = dist[i] = 0;
            father[i] = i;
            // 初始每个集合i只有元素i
            root[i] = i;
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
        // 小根堆
        // 值越小越优先
        // 值一样，按照编号越小越优先
        if (num[i] > num[j] || (num[i] == num[j] && i > j)) {
            tmp = i;
            i = j;
            j = tmp;
        }
        rs[i] = merge(rs[i], j);
        up[rs[i]] = i;
        if (dist[ls[i]] < dist[rs[i]]) {
            tmp = ls[i];
            ls[i] = rs[i];
            rs[i] = tmp;
        }
        dist[i] = dist[rs[i]] + 1;
        father[ls[i]] = father[rs[i]] = i;
        return i;
    }

    static int remove(int i) {
        int h = find(i);
        father[ls[i]] = ls[i];
        father[rs[i]] = rs[i];
        int s = merge(ls[i], rs[i]);
        int f = up[i];
        father[i] = s;
        up[s] = f;
        if (h != i) {
            father[s] = h;
            if (ls[f] == i) {
                ls[f] = s;
            } else {
                rs[f] = s;
            }
            for (int d = dist[s], tmp; dist[f] > d + 1; f = up[f], d++) {
                dist[f] = d + 1;
                if (dist[ls[f]] < dist[rs[f]]) {
                    tmp = ls[f];
                    ls[f] = rs[f];
                    rs[f] = tmp;
                }
            }
        }
        up[i] = ls[i] = rs[i] = dist[i] = 0;
        return father[s];
    }

    // 读写工具类
    struct FastReader {

        static const int BUF_SIZE = 1 << 16;
        char buffer[BUF_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int)fread(buffer, 1, BUF_SIZE, stdin);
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
    };

    // 原 Java main 的逻辑
    static void solve() {
        FastReader in;
        n = in.nextInt();
        m = in.nextInt();
        prepare();
        for (int i = 1; i <= n; i++) {
            num[i] = in.nextInt();
        }
        for (int i = 1; i <= m; i++) {
            int op = in.nextInt();
            if (op == 0) {
                int x = in.nextInt();
                int y = in.nextInt();
                // 删除后需要更新集合x的堆头
                root[x] = remove(y);
                if (root[x] != 0) {
                    father[root[x]] = root[x];
                    up[root[x]] = 0;
                }
            } else if (op == 1) {
                int x = in.nextInt();
                std::cout << num[root[x]] << "\n";
            } else if (op == 2) {
                int x = in.nextInt();
                int y = in.nextInt();
                // 合并集合x和集合y
                root[x] = merge(root[x], root[y]);
                if (root[x] != 0) {
                    father[root[x]] = root[x];
                    up[root[x]] = 0;
                }
            } else {
                int x = in.nextInt();
                int y = in.nextInt();
                int z = in.nextInt();
                int h = remove(y);
                num[y] = z;
                // y改值后重新作为单点堆
                father[y] = y;
                // 合并到集合x
                root[x] = merge(h, y);
                if (root[x] != 0) {
                    father[root[x]] = root[x];
                    up[root[x]] = 0;
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    FollowUp1::solve();
    return 0;
}
#endif