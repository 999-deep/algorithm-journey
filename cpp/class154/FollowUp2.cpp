// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 可并堆2（C++版）
// 这道题课上没有讲，一个值得实现的左偏树模版题
// 完全是课上讲过的代码，看懂课就能看懂如下实现
// 给定n个元素，编号为1到n，给定每个元素的值num[i]
// 初始时每个元素单独组成一个集合，接下来有m次操作，类型有四种，格式如下
// 操作 0 x y   : 集合x中删除元素y，题目保证y一定在集合x中
// 操作 1 x     : 查询集合x中的最小值，这是唯一需要打印的操作
// 操作 2 x y   : 集合y合并到集合x，题目保证以后不会再有以y做集合编号的操作
// 操作 3 x y z : 集合x中元素y的权值修改为z，题目保证修改操作值只可能变小
// 测试链接 : https://www.luogu.com.cn/problem/P11266
// 原文件  ：src/class154/FollowUp2.java
//            （原文件是这道题的 C++ 版，整段 C++ 代码以注释形式写在 Java 文件里）
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp2.cpp -o FollowUp2
// 提交洛谷时请把结构体名 FollowUp2 改成 Main
// 说明    ：C++版本和java版本逻辑完全一样；原文件注释里的代码恢复成可编译实现，
//           只把 C 风格全局数组收进 struct。
// ============================================================
#include <algorithm>
#include <iostream>

// 保留原 Java 类名
struct FollowUp2 {

    static const int MAXN = 1000001;

    static inline int n = 0;
    static inline int m = 0;

    static inline int num[MAXN];
    static inline int up[MAXN];
    static inline int ls[MAXN];
    static inline int rs[MAXN];
    static inline int dist[MAXN];
    static inline int father[MAXN];

    static inline int root[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            up[i] = ls[i] = rs[i] = dist[i] = 0;
            father[i] = i;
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
        if (num[i] > num[j] || (num[i] == num[j] && i > j)) {
            std::swap(i, j);
        }
        rs[i] = merge(rs[i], j);
        up[rs[i]] = i;
        if (dist[ls[i]] < dist[rs[i]]) {
            std::swap(ls[i], rs[i]);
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
            for (int d = dist[s]; dist[f] > d + 1; f = up[f], d++) {
                dist[f] = d + 1;
                if (dist[ls[f]] < dist[rs[f]]) {
                    std::swap(ls[f], rs[f]);
                }
            }
        }
        up[i] = ls[i] = rs[i] = dist[i] = 0;
        return father[s];
    }

    // 原 Java main 的逻辑
    static void solve() {
        std::cin >> n >> m;
        prepare();
        for (int i = 1; i <= n; i++) {
            std::cin >> num[i];
        }
        for (int i = 1; i <= m; i++) {
            int op;
            std::cin >> op;
            if (op == 0) {
                int x, y;
                std::cin >> x >> y;
                root[x] = remove(y);
                if (root[x] != 0) {
                    father[root[x]] = root[x];
                    up[root[x]] = 0;
                }
            } else if (op == 1) {
                int x;
                std::cin >> x;
                std::cout << num[root[x]] << "\n";
            } else if (op == 2) {
                int x, y;
                std::cin >> x >> y;
                root[x] = merge(root[x], root[y]);
                if (root[x] != 0) {
                    father[root[x]] = root[x];
                    up[root[x]] = 0;
                }
            } else {
                int x, y, z;
                std::cin >> x >> y >> z;
                int h = remove(y);
                num[y] = z;
                father[y] = y;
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
    std::cin.tie(nullptr);
    FollowUp2::solve();
    return 0;
}
#endif