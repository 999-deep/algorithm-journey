// ============================================================
// 第 142 集【扩展】负环和差分约束  ·  Code04_Measurer2
// 题目：倍杀测量者（洛谷 P4926）—— 另一种二分写法
//   与 Code04_Measurer1 同一道题、同一套建图与 spfa，只换二分：
//   固定迭代 60 次，结束后 l 就是答案（打注释处就是更简单的二分逻辑）。
//   注意：本版类型 2 的边权没有减 sml，与 Measurer1 有一处细微差异，
//   二者在 1e-6 精度内一致（详见 md「多版本对比」）。
// 题目链接：https://www.luogu.com.cn/problem/P4926
// 原文件  ：src/class142/Code04_Measurer2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Measurer2.cpp -o Code04b
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 题目4，倍杀测量者，另一种二分的写法
// 思路是不变的，二分的写法多种多样
// 代码中打注释的位置，就是更简单的二分逻辑，其他代码没有变化
// 测试链接 : https://www.luogu.com.cn/problem/P4926
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code04_Measurer2 {

    static const int MAXN = 1002;

    // 同 Code04_Measurer1：原版 3001 会在一组 check 连 4000 条边时越界，放大到 4005。
    static const int MAXM = 4005;

    static constexpr double INF = 1e10;

    inline static int n, m1, m2;

    inline static int vow[MAXN][4];

    inline static int score[MAXN][2];

    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static double weight[MAXM];

    inline static int cnt;

    inline static double dist[MAXN];

    inline static int update[MAXN];

    static const int MAXQ = 1000001;

    inline static int queue[MAXQ];

    inline static int h, t;

    inline static bool enter[MAXN];

    static void prepare() {
        cnt = 1;
        h = t = 0;
        fill(head, head + n + 2, 0);
        fill(dist, dist + n + 2, INF);
        fill(update, update + n + 2, 0);
        fill(enter, enter + n + 2, false);
    }

    static void addEdge(int u, int v, double w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    // 另一种二分的写法
    static double compute() {
        double l = 0, r = INF, m;
        // 二分进行60次，足够达到题目要求的精度
        // 二分完成后，l就是答案
        for (int i = 1; i <= 60; i++) {
            m = (l + r) / 2;
            if (check(m)) {
                l = m;
            } else {
                r = m;
            }
        }
        return l;
    }

    static bool check(double limit) {
        prepare();
        for (int i = 1; i <= n; i++) {
            addEdge(0, i, 0);
        }
        for (int i = 1; i <= m1; i++) {
            if (vow[i][0] == 1) {
                // 课上的代码没有这个判断，加上才是正确的，防止log里出现负数
                if (-limit + vow[i][3] >= 0) {
                    addEdge(vow[i][1], vow[i][2], -log(-limit + vow[i][3]));
                }
            } else {
                addEdge(vow[i][1], vow[i][2], log(limit + vow[i][3]));
            }
        }
        for (int i = 1; i <= m2; i++) {
            addEdge(n + 1, score[i][0], log((double) score[i][1]));
            addEdge(score[i][0], n + 1, -log((double) score[i][1]));
        }
        return spfa(0);
    }

    static bool spfa(int s) {
        dist[s] = 0;
        update[s] = 1;
        queue[t++] = s;
        enter[s] = true;
        while (h < t) {
            int u = queue[h++];
            enter[u] = false;
            for (int ei = head[u]; ei > 0; ei = next[ei]) {
                int v = to[ei];
                double w = weight[ei];
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    if (!enter[v]) {
                        if (++update[v] > n + 1) {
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

    using T = Code04_Measurer2;
    cin >> T::n >> T::m1 >> T::m2;
    for (int i = 1; i <= T::m1; i++) {
        cin >> T::vow[i][0] >> T::vow[i][1] >> T::vow[i][2] >> T::vow[i][3];
    }
    for (int i = 1; i <= T::m2; i++) {
        cin >> T::score[i][0] >> T::score[i][1];
    }
    double ans = T::compute();
    if (ans == 0) {
        cout << "-1\n";
    } else {
        cout << fixed << setprecision(4) << ans << "\n";
    }
    cout.flush();
    return 0;
}
#endif