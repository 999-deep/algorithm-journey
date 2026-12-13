// ============================================================
// 第 142 集【扩展】负环和差分约束  ·  Code01_DifferenceConstraints1
// 题目：负环和差分约束模版题（形式 1 → 判断负环）
//   n 个变量，m 个不等式 Xi - Xj <= Ci；无解输出 "NO"，有解输出一组解。
//   1 <= n、m <= 5*10^3，-10^4 <= Ci <= 10^4
// 题目链接：https://www.luogu.com.cn/problem/P5960
// 原文件  ：src/class142/Code01_DifferenceConstraints1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DifferenceConstraints1.cpp -o Code01
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 负环和差分约束模版题(转化成形式1进而转化成判断负环)
// 一共有n个变量，编号1~n，给定m个不等式，每个不等式的形式为
// Xi - Xj <= Ci，其中Xi和Xj为变量，Ci为常量
// 如果不等式存在矛盾导致无解，打印"NO"
// 如果有解，打印满足所有不等式的其中一组解(X1, X2...)
// 1 <= n、m <= 5 * 10^3
// -10^4 <= Ci <= +10^4
// 测试链接 : https://www.luogu.com.cn/problem/P5960
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code01_DifferenceConstraints1 {

    static const int MAXN = 5001;

    static const int MAXM = 10001;

    // 链式前向星需要
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int weight[MAXM];

    inline static int cnt;

    // spfa需要
    inline static int dist[MAXN];

    inline static int update[MAXN];

    static const int MAXQ = 5000001;

    inline static int queue[MAXQ];

    inline static int h, t;

    inline static bool enter[MAXN];

    inline static int n, m;

    static void prepare() {
        cnt = 1;
        h = t = 0;
        // Arrays.fill(head, 0, n + 1, 0) 的 C++ 写法
        fill(head, head + n + 1, 0);
        // 所有距离先设置成最大值
        fill(dist, dist + n + 1, INT_MAX);
        fill(update, update + n + 1, 0);
        fill(enter, enter + n + 1, false);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    // 来自讲解065，spfa判断负环，s是超级源点
    static bool spfa(int s) {
        dist[s] = 0;
        update[s] = 1;
        queue[t++] = s;
        enter[s] = true;
        while (h < t) {
            int u = queue[h++];
            enter[u] = false;
            for (int ei = head[u], v, w; ei > 0; ei = next[ei]) {
                v = to[ei];
                w = weight[ei];
                if (dist[v] > dist[u] + w) { // 变小才更新
                    dist[v] = dist[u] + w;
                    if (!enter[v]) {
                        // 注意判断逻辑和讲解065的代码不一样
                        // 因为节点0是额外增加的超级源点
                        // 所以节点数量增加了1个，所以这么判断
                        if (++update[v] > n) {
                            return true;
                        }
                        queue[t++] = v;
                        enter[v] = true;
                    }
                }
            }
        }
        return false;
    }

};

#ifndef NO_MAIN
int main() {
    // 等价于原 java 的 StreamTokenizer 读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using T = Code01_DifferenceConstraints1;
    cin >> T::n >> T::m;
    T::prepare();
    // 0号点是连通超级源点，保证图的连通性
    for (int i = 1; i <= T::n; i++) {
        T::addEdge(0, i, 0);
    }
    for (int i = 1, u, v, w; i <= T::m; i++) {
        cin >> u >> v >> w;
        // 形式1的连边方式
        T::addEdge(v, u, w);
    }
    if (T::spfa(0)) {
        cout << "NO\n";
    } else {
        for (int i = 1; i <= T::n; i++) {
            cout << T::dist[i];
            cout << (i == T::n ? '\n' : ' ');
        }
    }
    cout.flush();
    return 0;
}
#endif