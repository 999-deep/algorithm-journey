// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code07_HideSeek3
// 题目：捉迷藏（洛谷 P2056）
//   n 个点的树，所有点一开始都是黑色。
//   m 次操作：C x 翻转 x 的颜色；G 问「最远的两个黑点」的距离。
//   如果黑点不足 2 个，输出「黑点数 - 1」。
// 题目链接：https://www.luogu.com.cn/problem/P2056
// 原文件  ：src/class185/Code07_HideSeek3.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_HideSeek3.cpp -o Code07_HideSeek3 -Wl,--stack,268435456
// 说明    ：ACM 模式。换做法：括号序列 + 线段树合并，不用 LCA、不用堆，
//           一次操作 O(log n)，是这题的最优解。
//           seg[] 里存「左括号 / 节点 / 右括号」，一个节点进记 (、出记 )，
//           两个黑点距离 = 括号序列里它们之间消不掉的括号数量的最大值。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int MAXT = MAXN * 12;
const int INF = 1000000001;
const int PAR = -1;
const int PAL = -2;
int n, m;
bool black[MAXN];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg;

int dfn[MAXN];
int seg[MAXN * 3];
int cntd;

// 以下概念都是括号序列消除到最简状态之后的情况
// pr : 右括号数量
// pl : 左括号数量
// ladd   : 左端点到任意黑点，max(右括号 + 左括号)
// lminus : 左端点到任意黑点，max(左括号 - 右括号)
// radd   : 任意黑点到右端点，max(右括号 + 左括号)
// rminus : 任意黑点到右端点，max(右括号 - 左括号)
// dist   : 选择两个黑点的最大距离
// 注意区分 lminus、rminus
int pr[MAXT];
int pl[MAXT];
int ladd[MAXT];
int lminus[MAXT];
int radd[MAXT];
int rminus[MAXT];
int dist[MAXT];

// 讲解118，递归函数改成迭代所需要的栈
int stack_[MAXN][3];
int u_, f_, e_;
int stacksize;

void push(int u, int f, int e) {
    stack_[stacksize][0] = u;
    stack_[stacksize][1] = f;
    stack_[stacksize][2] = e;
    stacksize++;
}

void pop() {
    --stacksize;
    u_ = stack_[stacksize][0];
    f_ = stack_[stacksize][1];
    e_ = stack_[stacksize][2];
}

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

// 收集括号序递归版，java 会爆栈，C++ 可以通过
void dfs1(int u, int fa) {
    seg[++cntd] = PAL;
    seg[++cntd] = u;
    dfn[u] = cntd;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa) {
            dfs1(v, u);
        }
    }
    seg[++cntd] = PAR;
}

// dfs1 的迭代版
void dfs2(int cur, int fa) {
    stacksize = 0;
    push(cur, fa, -1);
    while (stacksize > 0) {
        pop();
        if (e_ == -1) {
            seg[++cntd] = PAL;
            seg[++cntd] = u_;
            dfn[u_] = cntd;
            e_ = head[u_];
        } else {
            e_ = nxt[e_];
        }
        if (e_ != 0) {
            push(u_, f_, e_);
            int v = to[e_];
            if (v != f_) {
                push(v, u_, -1);
            }
        } else {
            seg[++cntd] = PAR;
        }
    }
}

void up(int i) {
    int pre = i << 1;
    int post = i << 1 | 1;
    if (pl[pre] > pr[post]) {
        pr[i] = pr[pre];
        pl[i] = pl[pre] - pr[post] + pl[post];
    } else {
        pr[i] = pr[pre] + pr[post] - pl[pre];
        pl[i] = pl[post];
    }
    ladd[i] = max(ladd[pre], max(pr[pre] + ladd[post] - pl[pre], pr[pre] + pl[pre] + lminus[post]));
    lminus[i] = max(lminus[pre], pl[pre] - pr[pre] + lminus[post]);
    radd[i] = max(radd[post], max(radd[pre] - pr[post] + pl[post], rminus[pre] + pr[post] + pl[post]));
    rminus[i] = max(rminus[post], rminus[pre] + pr[post] - pl[post]);
    dist[i] = max(max(dist[pre], dist[post]), max(radd[pre] + lminus[post], rminus[pre] + ladd[post]));
}

void point(int i, int v) {
    pr[i] = pl[i] = 0;
    ladd[i] = lminus[i] = radd[i] = rminus[i] = dist[i] = -INF;
    if (v == PAR) {
        pr[i] = 1;
    } else if (v == PAL) {
        pl[i] = 1;
    } else if (black[v]) {
        ladd[i] = lminus[i] = radd[i] = rminus[i] = dist[i] = 0;
    }
}

void build(int l, int r, int i) {
    if (l == r) {
        point(i, seg[l]);
    } else {
        int mid = (l + r) >> 1;
        build(l, mid, i << 1);
        build(mid + 1, r, i << 1 | 1);
        up(i);
    }
}

void update(int jobi, int l, int r, int i) {
    if (l == r) {
        point(i, seg[l]);
    } else {
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            update(jobi, l, mid, i << 1);
        } else {
            update(jobi, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }
}

int main() {
    // 读写工具类（内联成函数）
    static char buf[1 << 16];
    static int bptr = 0, blen = 0;
    auto readByte = []() -> int {
        if (bptr >= blen) {
            blen = (int) fread(buf, 1, 1 << 16, stdin);
            bptr = 0;
            if (blen <= 0) {
                return -1;
            }
        }
        return (unsigned char) buf[bptr++];
    };
    auto nextInt = [&]() -> int {
        int c;
        do {
            c = readByte();
        } while (c != -1 && c <= ' ');
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        int val = 0;
        while (c != -1 && c > ' ') {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    };
    auto nextChar = [&]() -> char {
        int c;
        do {
            c = readByte();
            if (c == -1) {
                return 0;
            }
        } while (c <= ' ');
        char ans = 0;
        while (c != -1 && c > ' ') {
            ans = (char) c;
            c = readByte();
        }
        return ans;
    };

    n = nextInt();
    for (int i = 1; i <= n; i++) {
        black[i] = true;
    }
    for (int i = 1, u, v; i < n; i++) {
        u = nextInt();
        v = nextInt();
        addEdge(u, v);
        addEdge(v, u);
    }
    // dfs1(1, 0);
    dfs2(1, 0);
    build(1, cntd, 1);
    m = nextInt();
    int blackCnt = n;
    for (int i = 1, x; i <= m; i++) {
        char op = nextChar();
        if (op == 'C') {
            x = nextInt();
            black[x] = !black[x];
            if (black[x]) {
                blackCnt++;
            } else {
                blackCnt--;
            }
            update(dfn[x], 1, cntd, 1);
        } else {
            if (blackCnt <= 1) {
                printf("%d\n", blackCnt - 1);
            } else {
                printf("%d\n", dist[1]);
            }
        }
    }
    return 0;
}

