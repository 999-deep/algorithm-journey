// ============================================================
// 第 061 集【必备】最小生成树  ·  Code05_BusyCities
// 题目：繁忙的都市（洛谷 P2330）
//   n 个路口 m 条双向路，要求选最少的边连通全图，且最大边权尽量小，
//   输出选出的边数与最大边权
// 题目链接：https://www.luogu.com.cn/problem/P2330
// 原文件  ：src/class061/Code05_BusyCities.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_BusyCities.cpp -o Code05_BusyCities
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 繁忙的都市
// 一个非常繁忙的大都市，城市中的道路十分的拥挤，于是市长决定对其中的道路进行改造
// 城市的道路是这样分布的：城市中有n个交叉路口，有些交叉路口之间有道路相连
// 两个交叉路口之间最多有一条道路相连接，这些道路是双向的
// 且把所有的交叉路口直接或间接的连接起来了
// 每条道路都有一个分值，分值越小表示这个道路越繁忙，越需要进行改造
// 但是市政府的资金有限，市长希望进行改造的道路越少越好，于是他提出下面的要求：
// 1. 改造的那些道路能够把所有的交叉路口直接或间接的连通起来
// 2. 在满足要求1的情况下，改造的道路尽量少
// 3. 在满足要求1、2的情况下，改造的那些道路中分值最大的道路分值尽量小
// 作为市规划局的你，应当作出最佳的决策，选择哪些道路应当被修建
// 返回选出了几条道路 以及 分值最大的那条道路的分值是多少
// 测试链接 : https://www.luogu.com.cn/problem/P2330
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过
struct Code05_BusyCities {

    static const int MAXN = 301;

    static const int MAXM = 8001;

    inline static int father[MAXN];

    inline static array<int, 3> edges[MAXM];

    inline static int n, m;

    static void build() {
        for (int i = 1; i <= n; i++) {
            father[i] = i;
        }
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 如果x和y本来就是一个集合，返回false
    // 如果x和y不是一个集合，合并之后返回true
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

    // 与 main 原来那段核心过程相同，抽出便于 tests.cpp 调用
    static string compute() {
        build();
        sort(edges, edges + m, cmp);
        int ans = 0;
        int edgeCnt = 0;
        // 原 Java 遍历整个 edges 数组，这里只扫有效 m 条，并在集齐 n-1 条边后提前退出
        for (int i = 0; i < m; i++) {
            if (merge(edges[i][0], edges[i][1])) {
                edgeCnt++;
                ans = max(ans, edges[i][2]);
            }
            if (edgeCnt == n - 1) {
                break;
            }
        }
        return to_string(n - 1) + " " + to_string(ans);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code05_BusyCities::n >> Code05_BusyCities::m) {
        for (int i = 0; i < Code05_BusyCities::m; i++) {
            cin >> Code05_BusyCities::edges[i][0]
                >> Code05_BusyCities::edges[i][1]
                >> Code05_BusyCities::edges[i][2];
        }
        cout << Code05_BusyCities::compute() << '\n';
    }
    return 0;
}
#endif