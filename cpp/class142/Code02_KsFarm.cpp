// ============================================================
// 第 142 集【扩展】负环和差分约束  ·  Code02_KsFarm
// 题目：小k的农场（洛谷 P1993）
//   n 个农场，m 条关系：a 比 b 至少多 c / 至多 多 c / 一样多；
//   推出矛盾输出 "No"，否则 "Yes"。1 <= n、m <= 5*10^3，1 <= c <= 5*10^3
// 题目链接：https://www.luogu.com.cn/problem/P1993
// 原文件  ：src/class142/Code02_KsFarm.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_KsFarm.cpp -o Code02
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 小k的农场
// 一共有n个农场，编号1~n，给定m条关系，每条关系是如下三种形式中的一种
// 关系1 a b c : 表示农场a比农场b至少多种植了c个作物
// 关系2 a b c : 表示农场a比农场b至多多种植了c个作物
// 关系3 a b   : 表示农场a和农场b种植了一样多的作物
// 如果关系之间能推出矛盾，打印"No"，不存在矛盾，打印"Yes"
// 1 <= n、m <= 5 * 10^3
// 1 <= c <= 5 * 10^3
// 测试链接 : https://www.luogu.com.cn/problem/P1993
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code02_KsFarm {

    static const int MAXN = 5001;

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

    static const int MAXQ = 20000001;

    inline static int queue[MAXQ];

    inline static int h, t;

    inline static bool enter[MAXN];

    inline static int n, m;

    static void prepare() {
        cnt = 1;
        h = t = 0;
        fill(head, head + n + 1, 0);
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
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    if (!enter[v]) {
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using T = Code02_KsFarm;
    cin >> T::n >> T::m;
    T::prepare();
    for (int i = 1; i <= T::n; i++) {
        T::addEdge(0, i, 0);
    }
    for (int i = 1, type, u, v, w; i <= T::m; i++) {
        cin >> type >> u >> v;
        if (type == 1) {
            cin >> w;
            T::addEdge(u, v, -w);
        } else if (type == 2) {
            cin >> w;
            T::addEdge(v, u, w);
        } else {
            T::addEdge(u, v, 0);
            T::addEdge(v, u, 0);
        }
    }
    if (T::spfa(0)) {
        cout << "No\n";
    } else {
        cout << "Yes\n";
    }
    cout.flush();
    return 0;
}
#endif