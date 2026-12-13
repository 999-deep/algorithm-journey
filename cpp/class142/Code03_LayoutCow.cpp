// ============================================================
// 第 142 集【扩展】负环和差分约束  ·  Code03_LayoutCow
// 题目：布局奶牛（洛谷 P4878，同 POJ 3169 Layout）
//   n 头奶牛按编号从左往右站成一排，m1 条好友 u v w（距离 <= w），
//   m2 条情敌 u v w（距离 >= w）；无解输出 -1，距离可无穷远输出 -2，
//   否则输出 1 号与 n 号奶牛的最大距离。
// 题目链接：https://www.luogu.com.cn/problem/P4878
// 原文件  ：src/class142/Code03_LayoutCow.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LayoutCow.cpp -o Code03
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 布局奶牛
// 编号1到编号n的奶牛从左往右站成一排，你可以决定任意相邻奶牛之间的距离
// 有m1条好友信息，有m2条情敌信息，好友间希望距离更近，情敌间希望距离更远
// 每条好友信息为 : u v w，表示希望u和v之间的距离 <= w，输入保证u < v
// 每条情敌信息为 : u v w，表示希望u和v之间的距离 >= w，输入保证u < v
// 你需要安排奶牛的布局，满足所有的好友信息和情敌信息
// 如果不存在合法方案，返回-1
// 如果存在合法方案，返回1号奶牛和n号奶牛之间的最大距离
// 如果存在合法方案，并且1号奶牛和n号奶牛之间的距离可以无穷远，返回-2
// 测试链接 : https://www.luogu.com.cn/problem/P4878
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code03_LayoutCow {

    static const int MAXN = 1001;

    static const int MAXM = 20001;

    // 链式前向星需要
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int weight[MAXM];

    inline static int cnt;

    // spfa需要
    inline static int dist[MAXN];

    inline static int update[MAXN];

    static const int MAXQ = 1000001;

    inline static int queue[MAXQ];

    inline static int h, t;

    inline static bool enter[MAXN];

    inline static int n, m1, m2;

    static void prepare() {
        cnt = 1;
        fill(head, head + n + 1, 0);
    }

    static void addEdge(int u, int v, int w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static int spfa(int s) {
        h = t = 0;
        fill(dist, dist + n + 1, INT_MAX);
        fill(update, update + n + 1, 0);
        fill(enter, enter + n + 1, false);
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
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    if (!enter[v]) {
                        if (++update[v] > n) {
                            return -1;
                        }
                        queue[t++] = v;
                        enter[v] = true;
                    }
                }
            }
        }
        if (dist[n] == INT_MAX) {
            return -2;
        }
        return dist[n];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using T = Code03_LayoutCow;
    cin >> T::n >> T::m1 >> T::m2;
    T::prepare();
    // 0号点是连通超级源点，保证图的连通性
    for (int i = 1; i <= T::n; i++) {
        T::addEdge(0, i, 0);
    }
    // 好友关系连边
    for (int i = 1, u, v, w; i <= T::m1; i++) {
        cin >> u >> v >> w;
        T::addEdge(u, v, w);
    }
    // 情敌关系连边
    for (int i = 1, u, v, w; i <= T::m2; i++) {
        cin >> u >> v >> w;
        T::addEdge(v, u, -w);
    }
    // 根据本题的模型，一定要增加如下的边，不然会出错
    for (int i = 1; i < T::n; i++) {
        T::addEdge(i + 1, i, 0);
    }
    int ans = T::spfa(0);
    if (ans == -1) {
        cout << ans << "\n";
    } else {
        ans = T::spfa(1);
        cout << ans << "\n";
    }
    cout.flush();
    return 0;
}
#endif