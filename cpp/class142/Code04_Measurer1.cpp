// ============================================================
// 第 142 集【扩展】负环和差分约束  ·  Code04_Measurer1
// 题目：倍杀测量者（洛谷 P4926）
//   m1 条誓言、m2 条已知得分；把誓言比例从 k 调整为 k-ans / k+ans 后，
//   求「仍然有人穿女装」的最大 ans（保留 4 位小数），不改也无人穿女装输出 -1。
//   1 <= n, m1, m2 <= 1000，1 <= k <= 10，1 <= w <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P4926
// 原文件  ：src/class142/Code04_Measurer1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Measurer1.cpp -o Code04
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 倍杀测量者
// 如果 A的分数 >= B的分数 * k，k是正实数，就称 A k倍杀 B，或称 B被A k倍杀了
// 一场比赛中，一共有n个选手，有m1条誓言记录，有m2条选手得分记录，得分只可能是正实数
// 类型1的誓言 u v k : 选手u 没有k倍杀 选手v，那么选手u就穿女装
// 类型2的誓言 u v k : 选手u 被选手v k倍杀了，那么选手u就穿女装
// 选手的得分    u w : 选手u得了w分，如果某选手没有得分记录，按照尽量不穿女装的情况推测
// 你希望看到比赛后有人穿女装，但不想看到很多人穿女装，于是想制定正实数ans，效果如下
// 类型1的誓言，比例调整成(k-ans)，类型2的誓言，比例调整成(k+ans)，即提高了穿女装的条件
// 计算ans最大多少，依然有人穿女装，保留小数点后4位，如果不干预也没人穿女装，返回-1
// 1 <= n, m1, m2 <= 1000
// 1 <= k <= 10
// 1 <= w <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4926
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code04_Measurer1 {

    static const int MAXN = 1002;

    // 原版 MAXM = 3001，但一次 check 最多连 n + m1 + 2*m2 = 1000 + 1000 + 2000 = 4000 条边，
    // 边下标从 1 开始，需要 MAXM >= 4001，否则 n = m1 = m2 = 1000 时会越界。
    // 这里放大到 4005，逻辑不变。
    static const int MAXM = 4005;

    static constexpr double INF = 1e10;

    static constexpr double sml = 1e-6;

    inline static int n, m1, m2;

    // 誓言记录(誓言类型, u, v, k)
    inline static int vow[MAXN][4];

    // 得分记录(u, w)
    inline static int score[MAXN][2];

    // 链式前向星需要
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static double weight[MAXM];

    inline static int cnt;

    // spfa需要
    inline static double dist[MAXN];

    inline static int update[MAXN];

    static const int MAXQ = 1000001;

    inline static int queue[MAXQ];

    inline static int h, t;

    inline static bool enter[MAXN];

    static void prepare() {
        cnt = 1;
        h = t = 0;
        // Arrays.fill(head, 0, n + 2, 0)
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

    static double compute() {
        double l = 0, r = INF, m, ans = 0;
        while (r - l >= sml) {
            m = (l + r) / 2;
            if (check(m)) {
                ans = m;
                l = m + sml;
            } else {
                r = m - sml;
            }
        }
        return ans;
    }

    // 是否有人穿女装
    static bool check(double limit) {
        prepare();
        // 0号点是连通超级源点，保证图的连通
        for (int i = 1; i <= n; i++) {
            addEdge(0, i, 0);
        }
        // 倍杀关系的建边
        for (int i = 1; i <= m1; i++) {
            if (vow[i][0] == 1) {
                // 课上的代码没有这个判断，加上才是正确的，防止log里出现负数
                if (-limit + vow[i][3] >= 0) {
                    addEdge(vow[i][1], vow[i][2], -log(-limit + vow[i][3]));
                }
            } else {
                // 因为类型2的誓言是<关系，所以减去最小精度后，就可以认为是<=关系
                addEdge(vow[i][1], vow[i][2], log(limit + vow[i][3] - sml));
            }
        }
        // n+1号点是限制超级源点，保证确定得分的选手之间的关系
        // 本题测试数据有限，两个超级源点合并居然也能通过
        // 原理上两个超级源点一定要分开，课上进行了重点讲解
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
                        // 0...n+1号点，一共n+2个点，所以这里判断 > n + 1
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

    using T = Code04_Measurer1;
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
        // 原 java 用 println(ans) 输出 Double.toString 的最短表示；
        // 题面要求保留 4 位小数（本题为 SPJ），这里显式按 4 位输出。
        cout << fixed << setprecision(4) << ans << "\n";
    }
    cout.flush();
    return 0;
}
#endif