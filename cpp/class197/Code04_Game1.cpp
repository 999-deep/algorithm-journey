// ============================================================
// 第 197 集【挺难】2-SAT与优化建图的更多题目  ·  Code04_Game1
// 题目：游戏（洛谷 P3825 [NOI2017] 游戏）
//    地面类型 x/a/b/c，赛车 A/B/C：
//      a 不能跑 A，b 不能跑 B，c 不能跑 C，x 三种都行（x 类型的地面只有 d 个，d<=8）。
//    m 条限制：若 pos1 用 car1，则 pos2 必须用 car2。
//    输出每个地点用的车（任意方案），无解输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P3825
// 原文件  ：src/class197/Code04_Game1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Game1.cpp -o Code04
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//          d 只有 8，2^d 枚举每个 x 位置当成 a 还是 b（当成 a 时 A 不能用、
//          当成 b 时 B 不能用，覆盖了「三选一」的全部情况），每种情况建 2-SAT 判可行。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_Game1 {

    static const int MAXN = 200001;

    inline static int n, d, m;

    // ban[c] = 这种地面不能用的车；first/second = 这种地面能用的两辆车
    inline static char ban[128];
    inline static char first[128];
    inline static char second[128];

    inline static char groundType[MAXN];
    inline static int pos1[MAXN];
    inline static char car1[MAXN];
    inline static int pos2[MAXN];
    inline static char car2[MAXN];

    inline static int posx[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccCnt;

    inline static char ans[MAXN];

    // 迭代版需要的栈
    inline static int stau[MAXN];
    inline static int stas[MAXN];
    inline static int stae[MAXN];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int u, int status, int e) {
        stau[stacksize] = u;
        stas[stacksize] = status;
        stae[stacksize] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stau[stacksize];
        status = stas[stacksize];
        e = stae[stacksize];
    }

    static void prepare() {
        ban['a'] = 'A';
        ban['b'] = 'B';
        ban['c'] = 'C';
        first['a'] = 'B';
        first['b'] = 'A';
        first['c'] = 'A';
        second['a'] = 'C';
        second['b'] = 'C';
        second['c'] = 'B';
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
            } while (pop != u);
        }
    }

    // 迭代版（2n = 1e5 个点，链可能很长，main 用这个）
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                }
                if (status == 1 && belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    int pop;
                    do {
                        pop = sta[top--];
                        belong[pop] = sccCnt;
                    } while (pop != u);
                }
            }
        }
    }

    static int other(int i) {
        return i <= n ? i + n : i - n;
    }

    // 把 x 位置确定为 'a' 或 'b'，然后按限制建 2-SAT 图
    static void buildGraph(int stax) {
        for (int bit = 0, idx = 1; bit < d; bit++, idx++) {
            if ((stax >> bit & 1) == 1) {
                groundType[posx[idx]] = 'a';
            } else {
                groundType[posx[idx]] = 'b';
            }
        }
        for (int i = 1; i <= m; i++) {
            int p1 = pos1[i];
            char g1 = groundType[p1];
            char c1 = car1[i];
            // 前提本身就不可能成立，这条限制自动满足
            if (ban[(int)g1] == c1) {
                continue;
            }
            // 变量 p1 表示「p1 用这种地面的第一辆车」，p1+n 表示「第二辆车」
            int id1 = c1 == first[(int)g1] ? p1 : p1 + n;
            int p2 = pos2[i];
            char g2 = groundType[p2];
            char c2 = car2[i];
            if (ban[(int)g2] == c2) {
                // 结论不可能成立 => 前提也不能成立
                addEdge(id1, other(id1));
            } else {
                int id2 = c2 == first[(int)g2] ? p2 : p2 + n;
                // 蕴含边 + 逆否边
                addEdge(id1, id2);
                addEdge(other(id2), other(id1));
            }
        }
    }

    static void clear() {
        for (int i = 1; i <= n << 1; i++) {
            head[i] = dfn[i] = belong[i] = 0;
        }
        cntg = cntd = top = sccCnt = 0;
    }

    static bool compute() {
        for (int i = 1, sizx = 0; i <= n; i++) {
            if (groundType[i] == 'x') {
                posx[++sizx] = i;
            }
        }
        for (int stax = 0; stax < 1 << d; stax++) {
            buildGraph(stax);
            for (int i = 1; i <= n << 1; i++) {
                if (dfn[i] == 0) {
                    if (head[i] == 0) {
                        // 孤立点直接分配强联通分量
                        // 优化一下常数，java需要，c++不需要
                        dfn[i] = low[i] = ++cntd;
                        belong[i] = ++sccCnt;
                    } else {
                        // tarjan1(i);
                        tarjan2(i);
                    }
                }
            }
            bool check = true;
            for (int i = 1; i <= n; i++) {
                if (belong[i] == belong[i + n]) {
                    check = false;
                    break;
                }
            }
            if (check) {
                for (int i = 1; i <= n; i++) {
                    char ground = groundType[i];
                    if (belong[i] < belong[i + n]) {
                        ans[i] = first[(int)ground];
                    } else {
                        ans[i] = second[(int)ground];
                    }
                }
                return true;
            }
            clear();
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Game1;
    C::prepare();
    cin >> C::n >> C::d;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::groundType[i];
    }
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::pos1[i] >> C::car1[i] >> C::pos2[i] >> C::car2[i];
    }
    bool check = C::compute();
    if (check) {
        for (int i = 1; i <= C::n; i++) {
            cout << C::ans[i];
        }
        cout << "\n";
    } else {
        cout << -1 << "\n";
    }
    return 0;
}
#endif