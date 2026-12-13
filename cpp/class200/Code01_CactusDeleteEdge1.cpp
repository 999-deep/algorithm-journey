// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code01_CactusDeleteEdge1
// 题目：仙人掌删边方案数 · 洛谷 P4129
//   给定 n 个点、m 条「路径」（每条路径上相邻两点之间都有边）表示的无向图。
//   图不是仙人掌输出 0；是仙人掌则统计「删掉若干条边后剩下的图仍然连通」
//   的方案数，允许一条边也不删。答案很大，需要高精度。
//   1 <= n <= 2*10^4，边总数 <= 10^6。
// 题目链接：https://www.luogu.com.cn/problem/P4129
// 原文件  ：src/class200/Code01_CactusDeleteEdge1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CactusDeleteEdge1.cpp -o Code01_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           本文件是迭代版 tarjan2（原 java 的主调用也是 tarjan2）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名，方法名照抄
struct Code01_CactusDeleteEdge1 {

    static const int MAXN = 20001;
    static const int MAXM = 1000001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;

    // 统计每个环的边数
    inline static int edgeCnt[MAXN];
    inline static int cntc;

    // 不作为环顶节点的情况下，参与了几个环
    inline static int cycleCnt[MAXN];

    // 原 java 用 BigInteger，这里用十进制字符串 + 乘小整数（大数组不放栈上）
    inline static string ans;

    // 递归改迭代需要的栈
    inline static int stau[MAXN];
    inline static int stap[MAXN];
    inline static int stas[MAXN];
    inline static int stae[MAXN];
    inline static int u, preEdge, status, e;
    inline static int stacksiz;

    static void push(int u, int preEdge, int status, int e) {
        stau[stacksiz] = u;
        stap[stacksiz] = preEdge;
        stas[stacksiz] = status;
        stae[stacksiz] = e;
        stacksiz++;
    }

    static void pop() {
        stacksiz--;
        u = stau[stacksiz];
        preEdge = stap[stacksiz];
        status = stas[stacksiz];
        e = stae[stacksiz];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 高精度乘小整数：ans *= x
    // 下标从后往前扫，进位往高位补，等价于 BigInteger.multiply
    static void multiply(int x) {
        int carry = 0;
        for (int i = (int) ans.size() - 1; i >= 0; i--) {
            int cur = (ans[i] - '0') * x + carry;
            ans[i] = (char) (cur % 10 + '0');
            carry = cur / 10;
        }
        string pre = "";
        while (carry > 0) {
            pre += (char) (carry % 10 + '0');
            carry /= 10;
        }
        reverse(pre.begin(), pre.end());
        ans = pre + ans;
    }

    // 递归版（原 java 里留着做对照，C++ 里也保留，递归深度 O(n) 会爆栈）
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v, e);
                if (low[v] < dfn[u]) {
                    low[u] = min(low[u], low[v]);
                    cycleCnt[u]++;
                } else if (low[v] > dfn[u]) {
                    top--;
                } else {
                    cntc++;
                    edgeCnt[cntc] = 1;
                    int pop;
                    do {
                        pop = sta[top--];
                        edgeCnt[cntc]++;
                    } while (pop != v);
                }
            } else if (dfn[v] < dfn[u]) {
                low[u] = min(low[u], dfn[v]);
                cycleCnt[u]++;
            }
        }
    }

    // 迭代版：手写栈保存 (u, preEdge, status, e)
    // status = -1 表示刚进这个点；0 表示从儿子回来收尾；1 表示处理回边
    static void tarjan2(int node, int pree) {
        stacksiz = 0;
        push(node, pree, -1, -1);
        int v;
        while (stacksiz > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    if (low[v] < dfn[u]) {
                        low[u] = min(low[u], low[v]);
                        cycleCnt[u]++;
                    } else if (low[v] > dfn[u]) {
                        top--;
                    } else {
                        cntc++;
                        edgeCnt[cntc] = 1;
                        int pop;
                        do {
                            pop = sta[top--];
                            edgeCnt[cntc]++;
                        } while (pop != v);
                    }
                } else {
                    if (dfn[v] < dfn[u]) {
                        low[u] = min(low[u], dfn[v]);
                        cycleCnt[u]++;
                    }
                }
                e = nxt[e];
            }
            // 跳过 u 进来的那条反向边；边编号从 2 开始，0 是「没有边」的哨兵
            if ((e ^ 1) == preEdge) {
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, preEdge, 0, e);
                    push(v, e, -1, -1);
                } else {
                    push(u, preEdge, 1, e);
                }
            }
        }
    }

    static void solve() {
        cin >> n >> m;
        cntg = 1;
        for (int i = 1, k, x, y; i <= m; i++) {
            cin >> k >> x;
            for (int j = 2; j <= k; j++) {
                cin >> y;
                addEdge(x, y);
                addEdge(y, x);
                x = y;
            }
        }
        tarjan2(1, 0);
        bool check = true;
        for (int i = 1; i <= n; i++) {
            if (dfn[i] == 0 || cycleCnt[i] >= 2) {
                check = false;
                break;
            }
        }
        if (check) {
            ans = "1";
            for (int i = 1; i <= cntc; i++) {
                multiply(edgeCnt[i] + 1);
            }
            cout << ans << '\n';
        } else {
            cout << 0 << '\n';
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code01_CactusDeleteEdge1::solve();
    return 0;
}